"""link.py <original module> <compiler library> <out.mod> <objects... or @list>: put the compiled functions into the game's module.

Every function keeps its address. One that fits goes where the original was. A longer one goes after the
game's data, and the original's place jumps there. So does a function that names.csv has no address for.
The game's data and the compiler's library stay as they were.
"""
import struct
import sys

import objects
from objects import ABSOLUTE, CALL, RELATIVE, word
from symbols import Symbols

BASE = 0x60100000
JUMP = 0xEA000000


def branch(instruction, distance):
    return instruction & 0xFF000000 | distance >> 2 & 0xFFFFFF


class Module:
    """The loader's header, then the code and data, then the list of places to correct when it's loaded."""

    def __init__(self, path):
        data = open(path, "rb").read()
        self.start, self.code, self.data, self.cleared = word(data, 0x18), word(data, 0x1C), word(data, 0x20), word(data, 0x24)
        self.head = bytearray(data[:self.start])
        table = self.start + self.code + self.data
        # Cleared memory is written out, so that code can follow it.
        self.body = bytearray(data[self.start:table]) + bytearray(self.cleared)
        self.original = bytes(self.body)
        self.places, at = set(), table
        while head := word(data, at):
            count, base = head >> 8, self.code if head & 0x80 else 0
            self.places |= {base + word(data, at + 4 + 4 * i) for i in range(count)}
            at += 4 + 4 * count
        routine = table + word(data, 0x28)
        self.routine = data[routine:routine + word(data, 0x2C)]

    def room_at_end(self, size):
        self.body.extend(bytes(-len(self.body) % 4))
        at = len(self.body)
        self.body.extend(bytes(size))
        return at

    def save(self, path):
        self.body.extend(bytes(-len(self.body) % 4))
        lists = b""
        for flag, base, some in ((0, 0, [p for p in self.places if p < self.code]),
                                 (0x80, self.code, [p for p in self.places if p >= self.code])):
            if some:
                lists += struct.pack("<I", len(some) << 8 | flag) + b"".join(struct.pack("<I", p - base) for p in sorted(some))
        lists += bytes(4)
        for at, value in ((0x20, len(self.body) - self.code), (0x24, 0), (0x28, len(lists)), (0x2C, len(self.routine))):
            struct.pack_into("<I", self.head, at, value)
        open(path, "wb").write(bytes(self.head) + bytes(self.body) + lists + self.routine)


def library_ways(module):
    """The game is ARM code and reaches the library's Thumb code through three instructions each."""
    ways = {}
    for at in range(0, module.code - 15, 4):
        if struct.unpack_from("<3I", module.body, at) == (0xE59FC004, 0xE08CC00F, 0xE12FFF1C):
            ways[at + 12 + word(module.body, at + 12) & 0xFFFFFFFE] = at
    return ways


def archive(path):
    """The object files inside a library."""
    data, at = open(path, "rb").read(), 8
    while at + 60 <= len(data):
        size = int(data[at + 48:at + 58])
        member = data[at + 60:at + 60 + size]
        if member[:4] == b"\x7fELF":
            yield member
        at += 60 + size + size % 2


class Linker:
    def __init__(self, module, symbols, library):
        self.module, self.symbols, self.library = module, symbols, library
        self.ways, self.added, self.spare = library_ways(module), {}, None
        self.homes, self.placed, self.moved, self.new = {}, 0, 0, 0       # homes: where each new function went

    def address_of(self, name):
        """Where something is, counted from the start of the code."""
        address = self.symbols.find(name)
        if address is not None:
            return address - BASE
        if name in self.symbols.library:
            address = self.symbols.library[name] - BASE
            return self.ways[address - 1] if address & 1 else address
        return self.added.get(name)

    def add_from_library(self, name):
        """The game didn't need everything our code asks of the compiler's library: add the rest at the end."""
        if self.spare is None:
            self.spare = []
            for member in archive(self.library):
                try:
                    self.spare += objects.parse(member)
                except (StopIteration, ValueError, struct.error, IndexError):
                    continue
        f = next((f for f in self.spare if f.name == name), None)
        if f is None:
            raise SystemExit(f"{name} is used but has no address: add it to names.csv")
        at = self.module.room_at_end(len(f.section.data))
        for other in self.spare:
            if other.section is f.section:
                self.added[other.name] = at + other.offset
        self.write(f.section, at, {})

    def write(self, section, at, constants, piece=None):
        """Fill in a section's references and put it in the module. A piece is (start, end) of the section."""
        start, end = piece or (0, len(section.data))
        code = bytearray(section.data)
        for r in section.refs:
            if not start <= r.at < end:
                continue
            here, value = at + r.at - start, word(code, r.at)
            if r.section is section:
                target = at - start + r.value
            elif id(r.section) in self.homes:
                target = self.homes[id(r.section)] + r.value
            elif (id(section), r.at) in constants:
                target = constants[id(section), r.at] + r.value
            else:
                if self.address_of(r.name) is None:
                    self.add_from_library(r.name)
                target = self.address_of(r.name)
            if r.kind == CALL:
                value = branch(value, (((value & 0xFFFFFF) ^ 0x800000) - 0x800000 << 2) + target - here)
            elif r.kind == ABSOLUTE:
                value = value + target & 0xFFFFFFFF
                self.module.places.add(here)
            elif r.kind == RELATIVE:
                value = value + target - here & 0xFFFFFFFF
            else:
                raise SystemExit(f"reference of kind {r.kind} to {r.name}")
            struct.pack_into("<I", code, r.at, value)
        self.module.body[at:at + end - start] = code[start:end]

    def is_new(self, f):
        return f.private or self.symbols.find(f.name) is None

    def read(self, path):
        """Look through a file and give its new functions a place, so that others can find them."""
        functions = objects.read(path)
        # The compiler makes some destructors by itself, in every file that needs them. One is enough.
        functions = [f for f in functions if f.private or f.name not in self.added
                     and self.symbols.find(f.name) not in self.symbols.originals]
        for f in functions:
            if f.offset:
                raise SystemExit(f"{f.name} shares a section: compile with -zo")
        # A file's constants lie in one heap. Each function takes along the ones it uses.
        starts, uses = {}, {}
        for f in functions:
            for r in f.section.refs:
                constant = r.section not in (None, f.section) and not r.section.is_code
                if constant and self.address_of(r.name) is None:
                    base = objects.base_of(f.section.data, r.at)
                    start = 0 if base is None else struct.unpack_from("<i", f.section.data, r.at)[0] + r.value + base
                    starts.setdefault(id(r.section), set()).add(start & ~3)
                    uses.setdefault(id(f), []).append((r, start & ~3, base is None))
        plans = []
        for f in functions:
            pieces, size = {}, -(-len(f.section.data) // 4) * 4
            for r, start, whole in uses.get(id(f), []):
                later = (s for s in starts[id(r.section)] if s > start)
                end = len(r.section.data) if whole else min(later, default=len(r.section.data))
                if (id(r.section), start) not in pieces:
                    pieces[id(r.section), start] = (r.section, start, end, size)
                    size += -(-(end - start) // 4) * 4
            if self.is_new(f):
                self.homes[id(f.section)] = self.module.room_at_end(size)
                if not f.private:
                    self.added[f.name] = self.homes[id(f.section)]
            plans.append((f, uses.get(id(f), []), pieces, size))
        return plans

    def place(self, f, uses, pieces, size):
        home = at = self.homes.get(id(f.section))
        if home is None:
            home = self.address_of(f.name)
            room = self.symbols.size[home + BASE]
            at = home if size <= room else self.module.room_at_end(size)
            self.module.places -= set(range(home, home + room))
        else:
            self.new += 1
        constants = {(id(f.section), r.at): at + pieces[id(r.section), start][3] - start for r, start, _ in uses}
        self.write(f.section, at, constants)
        for section, start, end, offset in pieces.values():
            self.write(section, at + offset, {}, (start, end))
        if at != home:
            struct.pack_into("<I", self.module.body, home, branch(JUMP, at - home - 8))
            self.moved += 1
        self.placed += 1


def main(original, library, out, paths):
    module = Module(original)
    linker = Linker(module, Symbols(), library)
    plans = [plan for path in paths for plan in linker.read(path)]
    for plan in plans:
        linker.place(*plan)
    module.save(out)
    print(f"{out}: {linker.placed} functions from source; {linker.moved} are longer than the original "
          f"and went to the end, with {linker.new} that the original has no place for")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:] if sys.argv[4][:1] != "@" else open(sys.argv[4][1:]).read().split())
