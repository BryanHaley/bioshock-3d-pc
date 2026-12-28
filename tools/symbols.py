"""Which name belongs to which address: names.csv for the game, library.csv for the compiler's library.

The compiler adds a function's class and parameters to its name: Turret::Update(int) becomes Update__6TurretFi. Those
are in the "symbol" column. A few small routines have more than one, because several classes share them."""
import csv
import os
import re

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMELESS = re.compile(r"(?:sub|DAT)_([0-9a-f]{8})$")


class Symbols:
    def __init__(self):
        self.address, self.functions, self.library, self.size, self.originals, self.tables = {}, {}, {}, {}, set(), {}
        for row in csv.DictReader(open(os.path.join(HERE, "names.csv"), encoding="utf-8")):
            if row["kind"] not in ("function", "original", "global"):
                continue
            symbols = row["symbol"].split() or [row["name"]]
            for symbol in symbols:
                self.address[symbol] = int(row["address"], 16)
            if row["kind"] == "global" and row["symbol"]:       # a class's method table, which the compiler makes itself
                self.address[row["name"]] = int(row["address"], 16)
                self.tables.update(dict.fromkeys(symbols, row["name"]))
            if row["kind"] == "original":                       # it has no source yet
                self.originals.add(int(row["address"], 16))
            if row["kind"] == "function":
                self.functions[int(row["address"], 16)] = row["name"]
                self.size[int(row["address"], 16)] = int(row["size"])
        for row in csv.DictReader(open(os.path.join(HERE, "tools", "library.csv"), encoding="utf-8")):
            # Thumb code is marked by an odd address.
            self.library.setdefault(row["name"], int(row["address"], 16) + int(row["thumb"]))

    def find(self, name):
        """A game function's or variable's address, or None."""
        if name in self.address:
            return self.address[name]
        nameless = NAMELESS.match(name)
        return int(nameless[1], 16) if nameless else None
