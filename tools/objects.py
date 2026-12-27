"""Reads compiled object files: each function's code, what it refers to, and the constants it uses."""
import struct

ABSOLUTE, CALL, RELATIVE = 2, 1, 3      # the kinds of reference the compiler leaves for the linker


def word(data, at):
    return struct.unpack_from("<I", data, at)[0]


class Section:
    def __init__(self, data, is_code):
        self.data, self.is_code, self.refs = bytearray(data), is_code, []


class Ref:
    """One place in a section to be filled in with an address."""

    def __init__(self, at, kind, name, value, section):
        self.at, self.kind, self.name, self.value, self.section = at, kind, name, value, section


class Function:
    def __init__(self, name, offset, section, private):
        self.name, self.offset, self.section, self.private = name, offset, section, private


def read(path):
    """The functions in an object file."""
    return parse(open(path, "rb").read())


def parse(data):
    table, count = word(data, 32), struct.unpack_from("<H", data, 48)[0]
    heads = [struct.unpack_from("<10I", data, table + 40 * i) for i in range(count)]

    def text(section, offset):
        start = heads[section][4] + offset
        return data[start:data.index(b"\0", start)].decode("latin-1")

    sections = {}
    for i, h in enumerate(heads):
        if h[2] & 2 and h[5]:                                   # it takes up memory
            body = data[h[4]:h[4] + h[5]] if h[1] == 1 else bytes(h[5])
            sections[i] = Section(body, bool(h[2] & 4))
    names = next(i for i, h in enumerate(heads) if h[1] == 2)
    symbols = []
    for at in range(heads[names][4], heads[names][4] + heads[names][5], 16):
        name, value, _, info, _, section = struct.unpack_from("<IIIBBH", data, at)
        symbols.append((text(heads[names][6], name), value, info, section))
    for h in heads:
        if h[1] == 9 and h[7] in sections:
            for at in range(h[4], h[4] + h[5], 8):
                place, info = struct.unpack_from("<II", data, at)
                name, value, _, section = symbols[info >> 8]
                sections[h[7]].refs.append(Ref(place, info & 255, name, value, sections.get(section)))
    for s in sections.values():
        s.refs.sort(key=lambda r: r.at)
    return [Function(name, value, sections[section], info >> 4 == 0) for name, value, info, section in symbols
            if info & 15 == 2 and name[:1] != "$" and section in sections and sections[section].is_code]


def base_of(code, at):
    """How far an offset kept at a place in the code is from what it gets added to."""
    for i in range(0, len(code) - 3, 4):
        load = word(code, i)
        distance = load & 0xFFF if load >> 23 & 1 else -(load & 0xFFF)
        if load & 0x0F7F0000 == 0x051F0000 and i + 8 + distance == at:
            register = load >> 12 & 15
            for j in range(i + 4, min(i + 400, len(code) - 3), 4):
                use = word(code, j)
                if use & 0x0FEF0FFF == 0x008F0000 | register or use & 0x0FFF000F == 0x079F0000 | register:
                    return j + 8 - at
    return None


def parts(function, address_of):
    """The code with its references blanked out, the references, and the constants as (section data, offset)."""
    section = function.section
    code, refs, constants = bytearray(section.data), [], []
    for r in section.refs:
        address = address_of(r.name)
        if address is None and r.section is not None and r.section is not section:
            base = base_of(section.data, r.at)
            place = struct.unpack_from("<i", section.data, r.at)[0] + r.value + (base or 0)
            constants.append((r.section, place))
            code[r.at:r.at + 4] = bytes(4)
            refs.append((r.at, r.kind, "constant"))
        else:
            refs.append((r.at, r.kind, r.name if address is None else f"{address:08x}"))
    return bytes(code), refs, constants
