"""pack.py <original module> <image linked at 0> <the same image linked at 0x10000000> <out.mod>: turn the linker's
output into a module that the phone can load anywhere. A word that differs between the two images is an address, so it
goes in the list of places to correct. The header and the routine that corrects them come from the original."""
import struct
import sys

from link import Module
from objects import word

ELSEWHERE = 0x10000000


def image(path):
    """The code and constants, the variables' first values, and how much cleared memory follows."""
    data = open(path, "rb").read()
    at, count, names = word(data, 32), struct.unpack_from("<H", data, 48)[0], struct.unpack_from("<H", data, 50)[0]
    heads = [struct.unpack_from("<10I", data, at + 40 * i) for i in range(count)]
    texts = heads[names][4]
    parts = {}
    for h in heads:
        name = data[texts + h[0]:data.index(b"\0", texts + h[0])].decode()
        if name in ("ER_RO", "ER_RW", "ER_ZI"):
            parts[name] = (h[3], bytes(h[5]) if h[1] == 8 else data[h[4]:h[4] + h[5]])
    code = parts["ER_RO"][1]
    start, values = parts.get("ER_RW", (0, b""))
    zero, cleared = parts.get("ER_ZI", (0, b""))
    base = parts["ER_RO"][0]
    # Cleared memory is written out, as the values it starts with.
    body = bytearray(code) + bytes(-len(code) % 4)
    size = len(body)
    for at, part in ((start - base, values), (zero - base, cleared)):
        if part:
            body += bytes(at - len(body)) + part
    return body, size


def main(original, here, there, out):
    module = Module(original)
    (body, code), (moved, _) = image(here), image(there)
    if len(body) != len(moved):
        raise SystemExit("the two images differ in size")
    body += bytes(-len(body) % 4)
    moved += bytes(-len(moved) % 4)
    places = set()
    for at in range(0, len(body), 4):
        change = word(moved, at) - word(body, at) & 0xFFFFFFFF
        if change == ELSEWHERE:
            places.add(at)
        elif change == -ELSEWHERE & 0xFFFFFFFF:
            pass                                    # the library looks for a part that the game does without
        elif change:
            raise SystemExit(f"the word at {at:#x} changes by {change:#x} when the image moves")
    module.body, module.places, module.code = body, places, code
    struct.pack_into("<I", module.head, 0x1C, code)
    module.save(out)
    print(f"{out}: {len(body)} bytes, {len(places)} addresses to correct when it's loaded")


if __name__ == "__main__":
    main(*sys.argv[1:5])
