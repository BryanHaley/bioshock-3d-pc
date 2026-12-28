"""check.py <objects... or @list>: does every function still compile to the code it had when it was last compared
with the original game? If so, it matches the original exactly as well as tests/expected.csv says.

check.py --record <...> writes the code as it is now into tests/expected.csv, keeping the match figures."""
import csv
import hashlib
import os
import sys

import objects
from symbols import HERE, Symbols

EXPECTED = os.path.join(HERE, "tests", "expected.csv")


def digest(data):
    return hashlib.sha1(data).hexdigest()[:12]


def constant(section, at, size=None):
    """A constant's print: a piece of text up to its end, or that many bytes."""
    data = bytes(section.data[at:])
    if size is None:
        text = data.split(b"\0")[0]
        if text and all(31 < c < 127 or c in (9, 10, 13) for c in text):
            return "t" + digest(text)
        size = len(data)
    data = data[:size].rstrip(b"\0")
    return f"{size}:{digest(data)}"


def describe(f, symbols, wanted=()):
    """A function's prints: its code, what it refers to and its constants."""
    code, refs, constants = objects.parts(f, symbols.find)
    starts = sorted((id(s), at) for s, at in constants)
    shown = []
    for i, (section, at) in enumerate(constants):
        old = wanted[i] if i < len(wanted) else ""
        if ":" in old:                                          # as many bytes as were there before
            shown.append(constant(section, at, int(old.split(":")[0])))
        else:
            after = next((b for a, b in starts if a == id(section) and b > at), len(section.data))
            text = constant(section, at)
            shown.append(text if text[0] == "t" else constant(section, at, after - at))
    return digest(code), digest(repr(refs).encode()), " ".join(shown)


def main(paths, record):
    symbols = Symbols()
    rows = {int(r["address"], 16): r for r in csv.DictReader(open(EXPECTED, encoding="utf-8"))}
    found, changed = set(), []
    for path in paths:
        for f in objects.read(path):
            address = symbols.find(f.name)
            row = rows.get(address)
            if f.private or row is None:                        # one that's only ours
                continue
            found.add(address)
            now = describe(f, symbols, row["constants"].split())
            if now != (row["code"], row["references"], row["constants"]):
                changed.append((os.path.basename(path).split(".")[0], symbols.functions[address], row["match"]))
                if record:
                    row["code"], row["references"], row["constants"] = now
    missing = [symbols.functions[a] for a in rows if a not in found]
    if record:
        with open(EXPECTED, "w", encoding="utf-8", newline="\n") as out:
            table = csv.DictWriter(out, list(next(iter(rows.values()))), lineterminator="\n")
            table.writeheader()
            table.writerows(rows.values())
    exact = sum(r["match"] == "100.0" for r in rows.values())
    half = sum(float(r["match"]) >= 50 for r in rows.values())
    print(f"{len(found) - len(changed)} of {len(rows)} functions compile to the expected code")
    for file, name, match in changed:
        print(f"  changed: {name} in {file} (it matched the original {match}%)")
    for name in missing:
        print(f"  missing: {name}")
    if not changed and not missing:
        print(f"Match with the original game: {exact} functions exactly ({100 * exact / len(rows):.1f}%), "
              f"{half} by half or more ({100 * half / len(rows):.1f}%)")
    return 1 if changed or missing else 0


if __name__ == "__main__":
    arguments = [a for a in sys.argv[1:] if a != "--record"]
    if arguments[0][:1] == "@":
        arguments = open(arguments[0][1:]).read().split()
    sys.exit(main(arguments, "--record" in sys.argv))
