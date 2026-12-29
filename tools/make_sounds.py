#!/usr/bin/env python3
"""Make the sound effects. Needs gst-launch-1.0. OVERWRITES the files listed at the end."""
import math
import random
import struct
import subprocess
import tempfile
import wave
from pathlib import Path

RATE = 44100
out = Path(__file__).resolve().parent.parent / "asset" / "sound" / "foley"


def tone(start, end, seconds, volume=0.3, duty=0.5, noise=0.0, seed=1):
    """A square wave that slides from one pitch to another and fades out."""
    chance = random.Random(seed)
    samples, phase, hiss = [], 0.0, 0.0
    count = int(seconds * RATE)
    for i in range(count):
        t = i / count
        phase += start * (end / start) ** t / RATE
        if i % 12 == 0:
            hiss = chance.uniform(-1, 1)
        value = (1 if phase % 1 < duty else -1) * (1 - noise) + hiss * noise
        samples.append(value * volume * min(1, i / 80) * (1 - t) ** 1.5)
    return samples


def notes(pitches, seconds, last=None, **options):
    result = []
    for i, pitch in enumerate(pitches):
        length = last if last and i == len(pitches) - 1 else seconds
        result += tone(pitch, pitch, length, **options)
    return result


def save(name, samples):
    # A soft low-pass takes the edge off the square waves.
    smooth, level = [], 0.0
    for sample in samples:
        level += (sample - level) * 0.45
        smooth.append(level)
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder) / "sound.wav"
        with wave.open(str(source), "wb") as file:
            file.setnchannels(1)
            file.setsampwidth(2)
            file.setframerate(RATE)
            file.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s)) * 32767)) for s in smooth))
        subprocess.run(["gst-launch-1.0", "-q", "filesrc", f"location={source}", "!", "wavparse", "!",
                        "audioconvert", "!", "vorbisenc", "quality=0.4", "!", "oggmux", "!",
                        "filesink", f"location={out / name}"], check=True)


C5, E5, G5, C6, E6, G6 = 523.3, 659.3, 784.0, 1046.5, 1318.5, 1568.0
save("jump.ogg", tone(260, 620, 0.16, volume=0.22))
save("boost.ogg", tone(380, 900, 0.18, volume=0.22, noise=0.25))
save("dash.ogg", tone(900, 260, 0.2, volume=0.24, noise=0.6, seed=2))
save("kick.ogg", tone(240, 680, 0.13, volume=0.28, noise=0.35, seed=5))
save("punch.ogg", tone(300, 110, 0.09, volume=0.34, noise=0.45, seed=3))
save("rocket.ogg", tone(180, 760, 0.3, volume=0.3, noise=0.4, seed=4))
save("catch.ogg", notes([660, 990], 0.04, last=0.1, volume=0.2))
save("coin.ogg", notes([988, 1319], 0.07, last=0.22, volume=0.2))
save("stomp.ogg", tone(420, 90, 0.18, volume=0.4, noise=0.5))
save("checkpoint.ogg", notes([G5, C6, E6], 0.09, last=0.3, volume=0.24))
save("hurt.ogg", tone(500, 70, 0.45, volume=0.34, noise=0.2))
save("complete.ogg", notes([C5, E5, G5, C6, G5, C6], 0.12, last=0.7, volume=0.26))
save("select.ogg", tone(700, 880, 0.07, volume=0.2, duty=0.25))
print("Sounds written to", out)
