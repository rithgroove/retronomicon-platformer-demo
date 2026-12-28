#!/usr/bin/env python3
"""Check that the art in asset/platformer fits sprites.json. Needs Pillow."""
import json
import sys
from pathlib import Path

from PIL import Image

folder = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent.parent / "asset" / "platformer"
data = json.loads((folder / "sprites.json").read_text())
problems = []


def check(ok, message):
    if not ok:
        problems.append(message)


def load(name, size=None):
    try:
        image = Image.open(folder / name)
        image.load()
    except OSError as error:
        problems.append(f"{name}: {error}")
        return None
    check(image.format == "PNG", f"{name}: must be a PNG")
    if size:
        check(image.size == size, f"{name}: is {image.size[0]} x {image.size[1]}, must be {size[0]} x {size[1]}")
    return image.convert("RGBA") if not size or image.size == size else None


def hard_edges(image, name):
    values = {value for _, value in image.getchannel("A").getcolors(256)}
    check(values <= {0, 255}, f"{name}: has half-transparent pixels, use only fully clear or fully solid ones")


for name in ("hero", "enemy", "coin", "checkpoint", "exit"):
    entry = data[name]
    width, height = entry["frameWidth"], entry["frameHeight"]
    clips = entry["clips"]
    columns = max(clip["frames"] for clip in clips.values())
    rows = max(clip["row"] for clip in clips.values()) + 1
    file = entry["image"]
    image = load(file, (columns * width, rows * height))
    if not image:
        continue
    hard_edges(image, file)
    for clip_name, clip in clips.items():
        for i in range(clip["frames"]):
            where = f"{file}: {clip_name} frame {i + 1}"
            left, top = i * width, clip["row"] * height
            box = image.crop((left, top, left + width, top + height)).getchannel("A").getbbox()
            if not box:
                problems.append(f"{where}: is empty")
                continue
            if clip_name in ("jump", "fall"):
                check(box[3] <= entry["footY"], f"{where}: reaches below the foot line, row {entry['footY']}")
            elif name != "coin":
                check(box[3] == entry["footY"],
                      f"{where}: lowest pixel ends at row {box[3]}, must end at row {entry['footY']}")
            if name in ("hero", "coin"):
                check(box[0] > 0 and box[1] > 0 and box[2] < width and box[3] < height,
                      f"{where}: touches the edge of its frame and may be cut off")
        for i in range(clip["frames"], columns):
            spare = image.crop((i * width, clip["row"] * height, (i + 1) * width, (clip["row"] + 1) * height))
            check(not spare.getchannel("A").getbbox(), f"{file}: {clip_name} has more than {clip['frames']} frames drawn")

tiles = data["tiles"]
image = load(tiles["image"], (128, 32))
if image:
    hard_edges(image, tiles["image"])
    for name in ("solidTop", "solid"):
        part = image.crop((tiles[name] * 32, 0, tiles[name] * 32 + 32, 32))
        check(part.getchannel("A").getextrema() == (255, 255), f"{tiles['image']}: {name} must not have clear pixels")
    for name in ("oneWay", "hazard"):
        part = image.crop((tiles[name] * 32, 0, tiles[name] * 32 + 32, 32)).getchannel("A")
        check(part.getbbox() is not None, f"{tiles['image']}: {name} is empty")
    one_way = image.crop((tiles["oneWay"] * 32, 0, tiles["oneWay"] * 32 + 32, 1)).getchannel("A")
    check(one_way.getextrema() == (255, 255), f"{tiles['image']}: oneWay must fill its whole top row")

for i, entry in enumerate(data["backgrounds"]):
    image = load(entry["image"], (640, 480))
    if image and i == 0:
        check(image.getchannel("A").getextrema() == (255, 255), f"{entry['image']}: must not have clear pixels")

image = load(data["panel"]["image"], (48, 48))

for problem in problems:
    print("PROBLEM", problem)
print(f"{len(problems)} problems" if problems else "All sprites fit.")
sys.exit(bool(problems))
