# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
"""
Texture generator for Edifice.

Produces a basic set of 256x256 PNG textures used by the DSL's setTexture /
texture builtins. Output goes to base_qt/assets/textures/. Run once after
checkout, then again only if you tweak the patterns.

Usage:
    py tools/gen_textures.py

Requires Pillow:
    pip install Pillow

The textures are intentionally simple: flat base colors with light noise,
grout lines, panel seams, and window grids. Real photographic textures are
out of scope. The goal is to give scripts something distinguishable and
neutral to apply to walls.
"""

import os
import random
from pathlib import Path

try:
    from PIL import Image, ImageDraw
except ImportError:
    raise SystemExit(
        "Pillow not installed. Run: pip install Pillow"
    )

OUT_DIR = Path(__file__).parent.parent / "base_qt" / "assets" / "textures"
SIZE = 256

# ---------- Helpers -----------------------------------------------------

def add_noise(img, intensity=8, seed=0):
    """Mix in per-pixel grayscale noise at +/- intensity. Deterministic via seed."""
    rng = random.Random(seed)
    px = img.load()
    for y in range(img.height):
        for x in range(img.width):
            r, g, b = px[x, y][:3]
            d = rng.randint(-intensity, intensity)
            px[x, y] = (
                max(0, min(255, r + d)),
                max(0, min(255, g + d)),
                max(0, min(255, b + d)),
            )

def solid(color, noise=4, seed=1):
    """Flat color fill with light noise."""
    img = Image.new("RGB", (SIZE, SIZE), color)
    add_noise(img, intensity=noise, seed=seed)
    return img

# ---------- Wall: brick (red, brown) ------------------------------------

def brick(base, grout=(50, 45, 40), seed=10):
    """Standard running-bond brick pattern. base is the brick body color."""
    img = solid(base, noise=10, seed=seed)
    draw = ImageDraw.Draw(img)
    bw, bh = 64, 32             # brick width / height
    grout_thickness = 2
    for row in range(0, SIZE, bh):
        offset = (bw // 2) if (row // bh) % 2 else 0
        # Horizontal grout line at the row top
        draw.rectangle([0, row, SIZE, row + grout_thickness], fill=grout)
        # Vertical grout lines, offset every other row
        x = -offset
        while x < SIZE:
            draw.rectangle([x, row, x + grout_thickness, row + bh], fill=grout)
            x += bw
    return img

# ---------- Wall: concrete / stucco / wood / metal / stone --------------

def concrete():
    img = solid((178, 178, 175), noise=12, seed=20)
    return img

def stucco():
    img = solid((232, 222, 205), noise=15, seed=21)
    return img

def wood():
    img = solid((130, 84, 52), noise=8, seed=22)
    draw = ImageDraw.Draw(img)
    # Vertical plank seams every 32px.
    for x in range(0, SIZE, 32):
        draw.line([(x, 0), (x, SIZE)], fill=(80, 50, 30), width=1)
    # Horizontal "grain": faint darker streaks.
    rng = random.Random(23)
    for _ in range(40):
        y = rng.randint(0, SIZE - 1)
        draw.line([(0, y), (SIZE, y)], fill=(110, 70, 42), width=1)
    return img

def metal():
    img = solid((175, 178, 182), noise=6, seed=24)
    draw = ImageDraw.Draw(img)
    # Brushed-metal vertical streaks.
    rng = random.Random(25)
    for _ in range(80):
        x = rng.randint(0, SIZE - 1)
        shade = rng.randint(150, 200)
        draw.line([(x, 0), (x, SIZE)], fill=(shade, shade, shade + 4), width=1)
    return img

def grass():
    """Densely speckled grass. Multiple shades of green over a darker base
    so it reads as a lawn rather than a flat color even when tiled small."""
    img = Image.new("RGB", (SIZE, SIZE), (62, 92, 50))
    px = img.load()
    rng = random.Random(28)
    blade_palette = [
        (78, 122, 60),
        (96, 138, 70),
        (60, 96, 50),
        (44, 80, 42),
        (102, 148, 78),
        (70, 110, 56),
    ]
    # Per-pixel scatter of blade-colored noise. Each pixel picks a palette
    # entry with small random offsets. Dense enough that adjacent pixels
    # rarely match, giving a natural-looking jitter.
    for y in range(SIZE):
        for x in range(SIZE):
            base = blade_palette[rng.randrange(len(blade_palette))]
            jr = rng.randint(-8, 8)
            jg = rng.randint(-10, 10)
            jb = rng.randint(-6, 6)
            px[x, y] = (
                max(0, min(255, base[0] + jr)),
                max(0, min(255, base[1] + jg)),
                max(0, min(255, base[2] + jb)),
            )
    # A handful of brighter blade strokes to break up uniformity.
    draw = ImageDraw.Draw(img)
    for _ in range(140):
        x = rng.randint(0, SIZE - 1)
        y = rng.randint(0, SIZE - 1)
        h = rng.randint(2, 5)
        shade = rng.choice([(120, 168, 88), (136, 178, 96), (108, 158, 80)])
        draw.line([(x, y), (x, y - h)], fill=shade, width=1)
    return img

def stone():
    """Irregular stone tiles, randomized polygons with grout."""
    img = Image.new("RGB", (SIZE, SIZE), (90, 86, 80))
    draw = ImageDraw.Draw(img)
    rng = random.Random(26)
    grid = 64
    for ty in range(0, SIZE, grid):
        for tx in range(0, SIZE, grid):
            jitter_x = rng.randint(-6, 6)
            jitter_y = rng.randint(-6, 6)
            shade = rng.randint(110, 160)
            color = (shade, shade - 4, shade - 12)
            draw.rectangle(
                [tx + 2 + jitter_x, ty + 2 + jitter_y,
                 tx + grid - 2 + jitter_x, ty + grid - 2 + jitter_y],
                fill=color,
            )
    add_noise(img, intensity=10, seed=27)
    return img

# ---------- Wall: solid panel colors ------------------------------------

def panel(color, seed):
    """Plain colored panel for clean modern look. Light noise only."""
    return solid(color, noise=6, seed=seed)

# ---------- Window variants ---------------------------------------------

def window_grid(rows, cols, frame_color=(40, 44, 52), pane_color=(160, 200, 220)):
    """Window with rows×cols panes separated by frame bars."""
    img = Image.new("RGB", (SIZE, SIZE), frame_color)
    draw = ImageDraw.Draw(img)
    margin = 6
    cw = (SIZE - margin * (cols + 1)) // cols
    ch = (SIZE - margin * (rows + 1)) // rows
    for r in range(rows):
        for c in range(cols):
            x = margin + c * (cw + margin)
            y = margin + r * (ch + margin)
            # Subtle vertical gradient on each pane to suggest sky reflection.
            for py in range(ch):
                t = py / max(1, ch - 1)
                shade = (
                    int(pane_color[0] * (1 - 0.15 * t)),
                    int(pane_color[1] * (1 - 0.10 * t)),
                    int(pane_color[2] * (1 - 0.05 * t)),
                )
                draw.line([(x, y + py), (x + cw - 1, y + py)], fill=shade)
    return img

def window_strip():
    """Single horizontal strip, modern curtain-wall look."""
    img = Image.new("RGB", (SIZE, SIZE), (40, 44, 52))
    draw = ImageDraw.Draw(img)
    pane_color = (140, 180, 210)
    cols = 4
    margin = 4
    cw = (SIZE - margin * (cols + 1)) // cols
    ch = SIZE // 2
    y0 = (SIZE - ch) // 2
    for c in range(cols):
        x = margin + c * (cw + margin)
        draw.rectangle([x, y0, x + cw, y0 + ch], fill=pane_color)
    return img

def window_arch():
    """Arched window, classical look."""
    img = Image.new("RGB", (SIZE, SIZE), (60, 50, 42))
    draw = ImageDraw.Draw(img)
    margin = 24
    pane_color = (170, 200, 220)
    # Body
    draw.rectangle([margin, SIZE // 3, SIZE - margin, SIZE - margin], fill=pane_color)
    # Arch top: a pieslice (semi-circle).
    draw.pieslice(
        [margin, margin, SIZE - margin, 2 * SIZE // 3],
        180, 360, fill=pane_color
    )
    # Vertical mullion in the middle of the body.
    draw.rectangle(
        [SIZE // 2 - 2, SIZE // 3, SIZE // 2 + 2, SIZE - margin],
        fill=(60, 50, 42),
    )
    return img

def window_circle():
    """Circular porthole window."""
    img = Image.new("RGB", (SIZE, SIZE), (50, 46, 40))
    draw = ImageDraw.Draw(img)
    pane_color = (155, 190, 215)
    margin = 32
    draw.ellipse([margin, margin, SIZE - margin, SIZE - margin], fill=pane_color)
    # Cross mullion.
    draw.rectangle([SIZE // 2 - 2, margin, SIZE // 2 + 2, SIZE - margin], fill=(50, 46, 40))
    draw.rectangle([margin, SIZE // 2 - 2, SIZE - margin, SIZE // 2 + 2], fill=(50, 46, 40))
    return img

# ---------- Catalog -----------------------------------------------------

CATALOG = [
    # Walls
    ("wall_brick_red.png",    lambda: brick((150, 70, 60), seed=10)),
    ("wall_brick_brown.png",  lambda: brick((125, 90, 65), seed=11)),
    ("wall_concrete.png",     concrete),
    ("wall_stucco.png",       stucco),
    ("wall_wood.png",          wood),
    ("wall_metal.png",         metal),
    ("wall_stone.png",         stone),
    ("wall_grass.png",         grass),
    ("wall_panel_white.png",   lambda: panel((232, 232, 230), seed=30)),
    ("wall_panel_gray.png",    lambda: panel((128, 132, 138), seed=31)),
    ("wall_panel_dark.png",    lambda: panel((48, 52, 60),    seed=32)),
    ("wall_panel_blue.png",    lambda: panel((78, 110, 150),  seed=33)),
    ("wall_panel_green.png",   lambda: panel((100, 130, 95),  seed=34)),

    # Windows
    ("window_grid_2x2.png",    lambda: window_grid(2, 2)),
    ("window_grid_3x3.png",    lambda: window_grid(3, 3)),
    ("window_grid_4x2.png",    lambda: window_grid(2, 4)),
    ("window_strip.png",       window_strip),
    ("window_arch.png",        window_arch),
    ("window_circle.png",      window_circle),
]

# ---------- Main --------------------------------------------------------

def main():
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    for filename, generator in CATALOG:
        path = OUT_DIR / filename
        img = generator()
        img.save(path, "PNG")
        print(f"  wrote {path.relative_to(OUT_DIR.parent.parent)}")
    print(f"\nGenerated {len(CATALOG)} textures in {OUT_DIR}")

if __name__ == "__main__":
    main()
