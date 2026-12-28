#!/usr/bin/env python3
"""Draw the simple placeholder art. Needs Pillow. OVERWRITES asset/platformer/*.png."""
import math
import random
from pathlib import Path

from PIL import Image, ImageDraw

out = Path(__file__).resolve().parent.parent / "asset" / "platformer"
INK = (27, 30, 52, 255)


def sheet(columns, rows, width, height):
    image = Image.new("RGBA", (columns * width, rows * height))
    return image, ImageDraw.Draw(image)


def hero():
    image, draw = sheet(6, 4, 64, 64)

    def pose(column, row, bob, legs, arms):
        x, y = column * 64, row * 64
        box = lambda a, b, c, d, color: draw.rectangle((x + a, y + b, x + c, y + d), fill=color, outline=INK)
        for leg, color in zip(legs, ((196, 60, 60, 255), (228, 80, 72, 255))):
            offset, lift = leg
            box(28 + offset, 44, 34 + offset, 59 - lift, color)
        draw.polygon([(x + 26, y + 27 + bob), (x + 14, y + 44 + bob + arms), (x + 26, y + 46 + bob)],
                     fill=(196, 60, 60, 255), outline=INK)
        box(25, 28 + bob, 38, 46 + bob, (62, 104, 200, 255))
        box(23, 14 + bob, 41, 29 + bob, (246, 214, 180, 255))
        box(22, 11 + bob, 40, 18 + bob, (226, 226, 236, 255))
        draw.rectangle((x + 36, y + 21 + bob, x + 37, y + 24 + bob), fill=INK)

    for i, bob in enumerate((0, 1, 2, 1)):
        pose(i, 0, bob, ((-3, 0), (3, 0)), 0)
    for i in range(6):
        swing = math.sin(i / 6 * 2 * math.pi)
        legs = ((round(-9 * swing), max(0, round(6 * swing))), (round(9 * swing), max(0, round(-6 * swing))))
        # One foot always touches the ground.
        pose(i, 1, i % 3 // 2, legs, -6)
    pose(0, 2, -2, ((-4, 6), (5, 10)), 6)
    pose(0, 3, 0, ((-7, 4), (7, 6)), -16)
    image.save(out / "hero.png")


def enemy():
    image, draw = sheet(4, 1, 32, 32)
    for i, step in enumerate((0, 2, 0, -2)):
        x = i * 32
        draw.rectangle((x + 8 + step, 26, x + 13 + step, 31), fill=INK)
        draw.rectangle((x + 18 - step, 26, x + 23 - step, 31), fill=INK)
        draw.ellipse((x + 4, 8, x + 27, 28), fill=(140, 80, 170, 255), outline=INK)
        draw.rectangle((x + 19, 14, x + 23, 18), fill=(255, 255, 255, 255))
        draw.rectangle((x + 22, 15, x + 23, 17), fill=INK)
    image.save(out / "enemy.png")


def coin():
    image, draw = sheet(6, 1, 32, 32)
    for i, half in enumerate((8, 6, 3, 1, 3, 6)):
        box = (i * 32 + 16 - half, 8, i * 32 + 15 + half, 23)
        draw.ellipse(box, fill=(255, 208, 64, 255), outline=(170, 110, 20, 255))
    image.save(out / "coin.png")


def checkpoint():
    image, draw = sheet(2, 2, 32, 64)
    for column, row, color, wave in ((0, 0, (130, 134, 150, 255), 0),
                                     (0, 1, (80, 200, 120, 255), 0), (1, 1, (80, 200, 120, 255), 3)):
        x, y = column * 32, row * 64
        draw.rectangle((x + 8, y + 6, x + 11, y + 63), fill=(200, 204, 214, 255), outline=INK)
        draw.polygon([(x + 12, y + 8), (x + 29, y + 15 + wave), (x + 12, y + 24)], fill=color, outline=INK)
    image.save(out / "checkpoint.png")


def exit_door():
    image, draw = sheet(1, 1, 64, 64)
    draw.rectangle((12, 4, 51, 63), fill=(92, 98, 120, 255), outline=INK)
    draw.rectangle((18, 12, 45, 63), fill=(240, 196, 84, 255), outline=INK)
    draw.rectangle((39, 36, 41, 40), fill=INK)
    image.save(out / "exit.png")


def tiles():
    image, draw = sheet(4, 1, 32, 32)
    for x, top in ((0, True), (32, False)):
        draw.rectangle((x, 0, x + 31, 31), fill=(74, 84, 112, 255))
        for y in range(0, 32, 8):
            draw.line((x, y + 7, x + 31, y + 7), fill=(58, 66, 92, 255))
            for brick in range(8 * (y // 8 % 2), 32, 16):
                draw.line((x + brick, y, x + brick, y + 7), fill=(58, 66, 92, 255))
        if top:
            draw.rectangle((x, 0, x + 31, 6), fill=(176, 184, 200, 255))
            draw.line((x, 7, x + 31, 7), fill=INK)
    draw.rectangle((64, 0, 95, 7), fill=(196, 142, 84, 255))
    draw.line((64, 7, 95, 7), fill=INK)
    draw.line((64, 0, 95, 0), fill=(232, 184, 122, 255))
    for spike in range(96, 128, 8):
        draw.polygon([(spike, 31), (spike + 3, 10), (spike + 4, 10), (spike + 7, 31)],
                     fill=(214, 220, 230, 255), outline=INK)
    image.save(out / "tiles.png")


def backgrounds():
    sky = Image.new("RGBA", (640, 480))
    draw = ImageDraw.Draw(sky)
    for y in range(480):
        t = y // 24 / 19
        draw.line((0, y, 639, y), fill=(int(46 + 150 * t), int(62 + 88 * t), int(120 + 30 * t), 255))
    sky.save(out / "sky.png")

    skyline = Image.new("RGBA", (640, 480))
    draw = ImageDraw.Draw(skyline)
    chance = random.Random(31)
    x = 0
    while x < 640:
        width = min(chance.choice((48, 64, 80, 96)), 640 - x)
        top = chance.randrange(200, 340, 8)
        draw.rectangle((x, top, x + width - 1, 479), fill=(52, 58, 96, 255))
        for wx in range(x + 8, x + width - 12, 16):
            for wy in range(top + 12, 470, 20):
                if chance.random() < 0.4:
                    draw.rectangle((wx, wy, wx + 5, wy + 8), fill=(120, 112, 120, 255))
        x += width
    skyline.save(out / "skyline.png")


def panel():
    image = Image.new("RGBA", (48, 48), (34, 38, 66, 255))
    draw = ImageDraw.Draw(image)
    draw.rectangle((0, 0, 47, 47), outline=INK, width=2)
    draw.rectangle((2, 2, 45, 45), outline=(150, 164, 214, 255), width=2)
    image.save(out / "panel.png")


if __name__ == "__main__":
    out.mkdir(parents=True, exist_ok=True)
    for draw_part in (hero, enemy, coin, checkpoint, exit_door, tiles, backgrounds, panel):
        draw_part()
    print("Placeholders written to", out)
