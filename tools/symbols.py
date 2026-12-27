"""Which name belongs to which address: names.csv for the game, library.csv for the compiler's library."""
import csv
import os
import re

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMELESS = re.compile(r"(?:sub|DAT)_([0-9a-f]{8})$")


class Symbols:
    def __init__(self):
        self.address, self.functions, self.library, self.size, self.originals = {}, {}, {}, {}, set()
        for row in csv.DictReader(open(os.path.join(HERE, "names.csv"), encoding="utf-8")):
            if row["kind"] in ("function", "original", "global"):
                self.address[row["name"]] = int(row["address"], 16)
            if row["kind"] == "original":                       # it has no C source yet
                self.originals.add(int(row["address"], 16))
            if row["kind"] == "function":
                self.functions[int(row["address"], 16)] = row["name"]
                self.size[row["name"]] = int(row["size"])
        for row in csv.DictReader(open(os.path.join(HERE, "tools", "library.csv"), encoding="utf-8")):
            # Thumb code is marked by an odd address.
            self.library.setdefault(row["name"], int(row["address"], 16) + int(row["thumb"]))

    def find(self, name):
        """A game function's or variable's address, or None."""
        if name in self.address:
            return self.address[name]
        nameless = NAMELESS.match(name)
        return int(nameless[1], 16) if nameless else None
