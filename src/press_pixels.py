"""Verify that the phone actually displays the picture from the 3D view."""
from PIL import Image


def frame(stem):
    im = Image.open(stem + ".ppm")
    assert im.size == (1280, 720)
    return im.load()


def mean_difference(a, b):
    return sum(abs(j - k) for j, k in zip(a, b)) / 3


wave, rest, phone = (frame(name) for name in ("wave", "framing", "pressGallery"))
# Exclude the viewfinder brackets and instructions from both checks.
changed = sum(
    mean_difference(wave[x, y], rest[x, y]) > 25
    for y in range(211, 466) for x in range(422, 573)
)
assert changed > 700, changed
print("PASS visible greeting movement inside portrait frame", changed)


def error(upside_down):
    # The gallery image occupies 640x360 on this test display. The screen
    # sample is a 2x2 average. The save goes through a 960x540 intermediate.
    differences = []
    for y in range(48, 304, 3):
        for x in range(30, 608, 3):
            sample = [
                sum(wave[2*x + dx, 2*y + dy][channel]
                    for dx in range(2) for dy in range(2)) / 4
                for channel in range(3)
            ]
            row = 359 - y if upside_down else y
            differences.append(mean_difference(sample, phone[320 + x, 186 + row]))
    return sum(differences) / len(differences)


direct, flipped = error(False), error(True)
assert direct < 7 and direct < 0.4 * flipped, (direct, flipped)
print("PASS upright photo matching game view, mean absolute error on 0-255 scale", round(direct, 3))


def warm_windows(stem):
    im = frame(stem)
    return sum(
        im[x, y][0] > 120 and im[x, y][0] > 1.3 * im[x, y][2]
        for x in range(220, 985) for y in range(56, 487)
    )


day, dusk = warm_windows("stoneDay"), warm_windows("stoneNight")
assert dusk > day + 3000, (day, dusk)
print("PASS change in warm facade lighting, daylight and dusk", day, dusk)
