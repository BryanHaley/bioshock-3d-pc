"""leftovers.py <original module> <out.o> <objects... or @list>: an object file with everything in the original game that has no source:
the classes' method tables, the constants, the variables' first values and the small routines marked "original" in
names.csv. Every reference in them is left to the linker, so they can end up at any address."""
import bisect
import struct
import sys

from link import BASE, Module, library_ways
import objects
from objects import ABSOLUTE, CALL, RELATIVE, word
from symbols import Symbols

LIBRARY = ((0x30, 0x1D98), (0x115A6C, 0x117D60))     # these come from the compiler's own library
TABLES = (0x1DE8, 0x2C30)                            # each word leads from the start of its table to a function
CONSTANTS = 0x117D60
# How armcc says what its code needs. The linker picks the library that fits: here one that both ARM and Thumb can call.
ATTRIBUTES = "BuildAttributes$$THUMB_ISAv1$M$PE$A:L22$X:L11$S22$IW$USESV6$~STKCKD$USESV7$~SHL$OSPACE$ROPI$PRES8"


def signed(value, bits):
    return (value & (1 << bits) - 1 ^ 1 << bits - 1) - (1 << bits - 1)


def branch_target(at, instruction):
    return at + 8 + 4 * signed(instruction, 24)


class Leftovers:
    def __init__(self, module, symbols, compiled):
        self.module, self.body, self.symbols = module, module.original, symbols
        self.own = sorted((a - BASE, a - BASE + size) for a, size in symbols.size.items())
        self.names, self.also = {}, []
        for name, address in symbols.address.items():
            if name in symbols.tables:                          # the compiler makes these tables again
                continue
            if address - BASE in self.names:
                self.also.append((address - BASE, name))
            if address - BASE not in self.names or name in compiled:
                self.names[address - BASE] = name
        self.compiled = compiled
        self.library = {(a & ~1) - BASE: n for n, a in reversed(symbols.library.items())}
        self.library.update({at: self.library[target] for target, at in library_ways(module).items() if target in self.library})
        self.originals = sorted(a - BASE for a in symbols.originals)
        # Every stretch becomes a section of its own, and the linker leaves out the ones that nothing uses.
        self.sections, self.lost, self.instructions = list(self.gaps()), [], set()
        # Some constants lie inside the space of one of our functions.
        starts = {start for start, _ in self.own}
        for at in sorted(self.names):
            if at < CONSTANTS and at not in starts and self.section_of(at) is None:
                self.sections.append((at, max(end for start, end in self.own if start < at < end)))
                self.sections.sort()

    def gaps(self):
        """The stretches of code between our functions."""
        at = 0
        for start, end in sorted(self.own + list(LIBRARY)) + [(CONSTANTS, CONSTANTS)]:
            if start > at:
                yield at, start
            at = max(at, end)

    def section_of(self, at):
        i = bisect.bisect(self.sections, (at, 1 << 32)) - 1
        return i if i >= 0 and self.sections[i][0] <= at < self.sections[i][1] else None

    def follow(self, section, entries):
        """Go through the code from its entries. Yields (place, kind, target, what the linker adds)."""
        start, end = section
        todo, seen = list(entries), self.instructions
        while todo:
            at = todo.pop()
            while start <= at < end and at not in seen:
                seen.add(at)
                code = word(self.body, at)
                condition = code >> 28
                if code & 0x0E000000 == 0x0A000000:
                    target = branch_target(at, code)
                    if start <= target < end:
                        todo.append(target)
                    else:
                        yield at, CALL, target, -8
                    if condition == 14 and not code & 0x01000000:
                        break
                elif code & 0x0FFFFFF0 == 0x008FF100:             # a switch: a row of jumps follows
                    row = at + 8
                    while row < end and word(self.body, row) >> 24 == 0xEA:
                        todo.append(row)
                        row += 4
                elif code & 0x0F7F0000 == 0x051F0000:
                    pool = at + 8 + (code & 0xFFF if code >> 23 & 1 else -(code & 0xFFF))
                    register = code >> 12 & 15
                    for use in range(at + 4, min(at + 160, end), 4):
                        added = word(self.body, use)
                        if added & 0x0FEF0FFF == 0x008F0000 | register:
                            yield pool, RELATIVE, use + 8 + signed(word(self.body, pool), 32), pool - use - 8
                            break
                returns = code & 0x0FFFFFF0 == 0x012FFF10 or code & 0x0FFF8000 == 0x08BD8000
                if condition == 14 and returns and not self.comes_back(at):
                    break
                at += 4

    def comes_back(self, at):
        """Is the jump at this place a call? Then something before it has set the place to return to."""
        for back in range(4, 44, 4):
            code = word(self.body, at - back) if at >= back else 0
            if code & 0x0FFFFFFF == 0x01A0E00F:
                return back == 4
            if code & 0x0FFFF000 == 0x028FE000:
                return at - back + 8 + (code & 0xFFF) == at + 4
        return False

    def table_entries(self):
        """The words of the method tables, as {place: (function, start of its table)}. Not every table has a name, so
        for a word that leads nowhere from the last named one, look for a start from which it does lead somewhere."""
        named = sorted(a for a in self.names if TABLES[0] <= a < TABLES[1])
        entries, at, table = {}, TABLES[0], TABLES[0]
        while at < TABLES[1]:
            table = at if at in named else table
            distance = signed(word(self.body, at), 32)
            starts = [table, at] + list(range(at - 4, max(TABLES[0], at - 160), -4))
            start = next((b for b in starts if self.is_function(b + distance) or b in starts[:2] and self.is_routine(b + distance)), None)
            if distance and start is not None:
                table = start
                entries[at] = (start + distance & ~1, start)
            at += 4
        return entries

    def is_routine(self, at):
        """Does code without a name start here? Then what's before it is the end of something else."""
        before = word(self.body, at - 4) if at % 4 == 0 and self.section_of(at) is not None and at >= TABLES[1] else 0
        ends = before & 0xFFFFFFF0 == 0xE12FFF10 or before >> 24 == 0xEA or before >> 28 != 14
        return before and ends and word(self.body, at) >> 28 == 14

    def is_function(self, at):
        adjusts = TABLES[0] <= at < TABLES[1] and word(self.body, at) >> 16 == 0xE240 and word(self.body, at + 4) >> 24 == 0xEA
        return at & ~1 in self.names and at & ~1 >= 0x2E00 or at & ~1 in self.library or adjusts

    def follow_all(self):
        """Find every reference in the code, going on to routines that turn up on the way."""
        self.found = [{} for _ in self.sections]
        self.tables = self.table_entries()
        todo = list(self.originals) + [target for target, _ in self.tables.values()]
        while todo:
            entry = todo.pop()
            i = self.section_of(entry)
            if i is None or entry in self.instructions:
                continue
            for at, kind, target, extra in self.follow(self.sections[i], [entry]):
                self.found[i][at] = (kind, target, extra)
                nameless = target < CONSTANTS and target not in self.names and target not in self.library
                if kind == CALL or nameless and word(self.body, target) >> 28 == 14:
                    todo.append(target)

    def references(self, i):
        start, end = self.sections[i]
        found = self.found[i]
        for at in self.module.places:
            if start <= at < end:
                found[at] = (ABSOLUTE, word(self.body, at), 0)
        for at, (target, table) in self.tables.items():
            if start <= at < end:
                found[at] = (RELATIVE, target, at - table)
        return found

    def write(self, path):
        code, data = self.module.code, self.module.data
        parts = [(f"part_{s:06x}", self.body[s:e], 1, 6, s) for s, e in self.sections]
        parts += [("constants", self.body[CONSTANTS:code], 1, 2, CONSTANTS), ("values", self.body[code:code + data], 1, 3, code),
                  ("cleared", bytes(self.module.cleared), 8, 3, code + data)]
        self.sections += [(CONSTANTS, code), (code, code + data), (code + data, code + data + self.module.cleared)]
        texts, symbols, index = bytearray(b"\0"), [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)], {}

        def text(name):
            at = len(texts)
            texts.extend(name.encode() + b"\0")
            return at

        symbols.append(struct.pack("<IIIBBH", text(ATTRIBUTES), 0, 0, 0, 0, 0xFFF1))
        for i in range(len(parts)):
            symbols.append(struct.pack("<IIIBBH", 0, 0, 0, 3, 0, i + 1))
        mine = {start for start, _ in self.own}
        def mark(name, at, i):
            symbols.append(struct.pack("<IIIBBH", text(name), at - self.sections[i][0], 0, 2, 0, i + 1))

        self.follow_all()
        references = [self.references(i) if part[3] == 6 else {} for i, part in enumerate(parts)]
        for i, (start, end) in enumerate(self.sections):
            # The linker needs to know what is code and what is data.
            was = None
            for at in range(start, end, 4) if parts[i][3] == 6 else ():
                now = "$a" if at in self.instructions else "$d"
                if now != was:
                    mark(now, at, i)
                    was = now
        local = len(symbols)
        for at, name in sorted(set(self.names.items()) | set(self.also)):
            i = self.section_of(at)
            if i is not None and at not in mine and name not in self.compiled:
                index[name] = len(symbols)
                kind = 2 if at in self.originals else 1
                symbols.append(struct.pack("<IIIBBH", text(name), at - self.sections[i][0], 0, 16 | kind, 0, i + 1))

        def symbol(target):
            name = self.names.get(target) or self.library.get(target)
            i = self.section_of(target)
            if name is None and i is None:
                self.lost.append(target)
                return 0
            place = (0, 0)
            if name is None:
                name, place = f"at_{target:06x}", (target - self.sections[i][0], i + 1)
            if name not in index:
                index[name] = len(symbols)
                kind = 2 if target in self.instructions else 1 if place[1] else 0
                symbols.append(struct.pack("<IIIBBH", text(name), place[0], 0, 16 | kind, 0, place[1]))
            return index[name]

        bodies, tables = [], []
        for i, (name, body, kind, flags, start) in enumerate(parts):
            body, entries = bytearray(body), b""
            for at, (how, target, extra) in sorted(references[i].items()):
                number, value = symbol(target), extra
                old = word(body, at - start)
                struct.pack_into("<I", body, at - start, old & 0xFF000000 | value >> 2 & 0xFFFFFF if how == CALL else value & 0xFFFFFFFF)
                entries += struct.pack("<II", at - start, number << 8 | how)
            bodies.append((name, bytes(body), kind, flags, 0, 0, 0))
            if entries:
                tables.append((".rel" + name, entries, 9, 0, len(parts) + 1, i + 1, 8))
        bodies.append((".symtab", b"".join(symbols), 2, 0, len(parts) + 2, local, 16))
        bodies.append((".strtab", None, 3, 0, 0, 0, 0))
        names = [text(b[0]) for b in bodies + tables]
        out, heads = bytearray(52), [bytes(40)]
        for (name, body, kind, flags, link, info, entry), where in zip(bodies + tables, names):
            body = bytes(texts) if body is None else body
            heads.append(struct.pack("<10I", where, kind, flags, 0, len(out), len(body), link, info, 4, entry))
            if kind != 8:
                out += body + bytes(-len(body) % 4)
        struct.pack_into("<16sHHIIIIIHHHHHH", out, 0, b"\x7fELF\1\1\1", 1, 40, 1, 0, 0, len(out), 0x02000000, 52, 0, 0, 40, len(heads), len(bodies))
        open(path, "wb").write(out + b"".join(heads))


def main(original, out, paths):
    compiled = {f.name for path in paths for f in objects.read(path) if not f.private}
    leftovers = Leftovers(Module(original), Symbols(), compiled)
    leftovers.write(out)
    for target in sorted(set(leftovers.lost)):
        print(f"nothing is known about {BASE + target:#x}")
    return 1 if leftovers.lost else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2], sys.argv[3:] if sys.argv[3][:1] != "@" else open(sys.argv[3][1:]).read().split()))
