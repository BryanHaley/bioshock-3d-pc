"""replay.py <replay tool> <recording> <our module>: play a recorded game on the original and on our module,
and compare every picture, how the game was saved and whether anything went wrong."""
import json
import os
import subprocess
import sys


def play(tool, recording, result, module=None):
    ours = ["--module", module] if module else []
    subprocess.run([tool, "replay", recording, result, *ours], check=True, stdout=subprocess.DEVNULL)
    return json.load(open(result, encoding="utf-8"))


def main(tool, recording, module):
    for path in (tool, recording, module):
        if not os.path.exists(path):
            raise SystemExit(f"{path} isn't there: see README.md, Replaying a recorded game")
    folder = os.path.join(os.path.dirname(module), "replay")
    os.makedirs(folder, exist_ok=True)
    original = play(tool, recording, os.path.join(folder, "original.json"))
    ours = play(tool, recording, os.path.join(folder, "ours.json"), module)
    pictures = original["pictures"], ours["pictures"]
    same = next((i for i, (a, b) in enumerate(zip(*pictures)) if a != b), min(map(len, pictures)))
    print(f"{same} of {len(pictures[0])} pictures are the same")
    different = [part for part in ("steps", "pictures", "saved", "trouble") if original[part] != ours[part]]
    if different:
        print("Different:", ", ".join(different))
        print("Trouble:", ours["trouble"])
        return 1
    print(f"The same game: {ours['steps']} steps")
    return 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:4]))
