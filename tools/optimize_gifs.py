# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
"""
GIF post-processor for the README.

Source GIFs in assets/captures/ come straight off the running app. They
include the Qt toolbar at the top and aren't sized for GitHub mobile
rendering. This script crops the toolbar away, applies a per-file
preset (side crop, fps, scale), and re-encodes through ffmpeg's
palette pipeline. Output lands in assets/gifs/.

Usage:
    py tools/optimize_gifs.py             # process all presets
    py tools/optimize_gifs.py skyline     # just the matching one
    py tools/optimize_gifs.py --dry-run   # print ffmpeg commands, don't run

Requires ffmpeg and ffprobe on PATH:
    winget install Gyan.FFmpeg
"""

import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).parent.parent
SRC_DIR = REPO_ROOT / "assets" / "captures"
OUT_DIR = REPO_ROOT / "assets" / "gifs"

TARGET_BYTES = 4 * 1024 * 1024  # 4 MB. GitHub renders larger files awkwardly.

# Per-file presets. top_crop is pixels off the top (Qt toolbar).
# side_crop is the fraction off EACH side (0.2 keeps 60% of the width).
# scale is (w, h) for an explicit downscale, or None to keep source size.
# fps is the output frame rate, or None to keep source fps.
# duration trims the clip from t=0 to that many seconds, or None to keep
# the source's full length. Useful when bumping fps would otherwise blow
# past the size threshold.
# dither is the paletteuse dither argument. Options worth knowing:
#   "bayer:bayer_scale=5" - regular ordered pattern, compresses small
#   "sierra2_4a"          - error diffusion, smoother but bigger
#   "floyd_steinberg"     - error diffusion, classic, similar size
# stats_mode is the palettegen argument. "diff" only counts pixels that
# change frame-to-frame (compact); "full" uses every pixel for a richer
# global palette at the cost of size. Ignored when per_frame_palette=True.
# per_frame_palette=True switches from a shared 256-color palette to a
# fresh palette per frame. Single-pass pipeline (split + palettegen=single
# + paletteuse=new=1). Significantly higher fidelity on color-rich content
# at significantly higher file size; usually worth it when the budget has
# room.
PRESETS = {
    "citycenter.gif":     {"top_crop": 30, "scale": None, "fps": None, "side_crop": None, "duration": None,
                           "dither": "sierra2_4a",          "stats_mode": "full", "per_frame_palette": True},
    "sears_textured.gif": {"top_crop": 30, "scale": None, "fps": None, "side_crop": 0.20, "duration": None,
                           "dither": "sierra2_4a",          "stats_mode": "full", "per_frame_palette": True},
    "skyline.gif":        {"top_crop": 30, "scale": None, "fps": 20,   "side_crop": None, "duration": 5.5,
                           "dither": "bayer:bayer_scale=5", "stats_mode": "diff", "per_frame_palette": False},
}


def require_tool(name):
    if shutil.which(name) is None:
        raise SystemExit(
            f"{name} not found on PATH. Install with: winget install Gyan.FFmpeg"
        )


def probe_dims(path):
    out = subprocess.run(
        [
            "ffprobe", "-v", "error", "-select_streams", "v:0",
            "-show_entries", "stream=width,height",
            "-of", "csv=p=0:s=x", str(path),
        ],
        check=True, capture_output=True, text=True,
    ).stdout.strip()
    w, h = out.split("x")
    return int(w), int(h)


def build_filter(src_w, src_h, preset):
    # Crop math: ffmpeg crop=W:H:X:Y
    top = preset["top_crop"]
    side = preset["side_crop"] or 0.0
    keep_w = int(src_w * (1 - 2 * side))
    keep_w -= keep_w % 2  # ffmpeg wants even dims.
    keep_h = src_h - top
    keep_h -= keep_h % 2
    x = (src_w - keep_w) // 2
    chain = [f"crop={keep_w}:{keep_h}:{x}:{top}"]

    if preset["fps"] is not None:
        chain.append(f"fps={preset['fps']}")

    if preset["scale"] is not None:
        sw, sh = preset["scale"]
        chain.append(f"scale={sw}:{sh}:flags=lanczos")

    return ",".join(chain)


def encode(src, dst, vf, dry_run, duration=None,
           dither="bayer:bayer_scale=5", stats_mode="diff",
           per_frame_palette=False):
    """Palette encode: two-pass with shared palette, or single-pass with
    per-frame palette when per_frame_palette=True."""
    # `-t` must come BEFORE `-i src` so ffmpeg treats it as an input option
    # that limits how much is read from src. Placed after `-i src` it becomes
    # an output / next-input option and the trim is silently ignored.
    trim = ["-t", str(duration)] if duration is not None else []

    if per_frame_palette:
        # Single-pass pipeline. split duplicates the stream; one branch
        # generates a palette per frame (stats_mode=single), the other
        # consumes it via paletteuse new=1 to swap palettes each frame.
        cmd = [
            "ffmpeg", "-y", *trim, "-i", str(src),
            "-lavfi",
            f"{vf},split[a][b];[a]palettegen=stats_mode=single[p];"
            f"[b][p]paletteuse=new=1:dither={dither}",
            str(dst),
        ]
        if dry_run:
            print("  cmd:", " ".join(cmd))
            return
        subprocess.run(cmd, check=True, capture_output=True, text=True)
        return

    with tempfile.TemporaryDirectory() as td:
        palette = Path(td) / "palette.png"

        pass1 = [
            "ffmpeg", "-y", *trim, "-i", str(src),
            "-vf", f"{vf},palettegen=stats_mode={stats_mode}",
            str(palette),
        ]
        pass2 = [
            "ffmpeg", "-y", *trim, "-i", str(src), "-i", str(palette),
            "-lavfi", f"{vf} [x]; [x][1:v] paletteuse=dither={dither}",
            str(dst),
        ]

        if dry_run:
            print("  pass1:", " ".join(pass1))
            print("  pass2:", " ".join(pass2))
            return

        subprocess.run(pass1, check=True, capture_output=True, text=True)
        subprocess.run(pass2, check=True, capture_output=True, text=True)


def process(name, dry_run):
    preset = PRESETS[name]
    src = SRC_DIR / name
    dst = OUT_DIR / name
    if not src.exists():
        print(f"[skip] {name}: not found at {src}")
        return

    src_w, src_h = probe_dims(src)
    vf = build_filter(src_w, src_h, preset)
    src_bytes = src.stat().st_size

    print(f"[{name}] {src_w}x{src_h}, {src_bytes/1e6:.2f} MB")
    print(f"  filter: {vf}")

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    encode(src, dst, vf, dry_run,
           duration=preset.get("duration"),
           dither=preset.get("dither", "bayer:bayer_scale=5"),
           stats_mode=preset.get("stats_mode", "diff"),
           per_frame_palette=preset.get("per_frame_palette", False))
    if dry_run:
        return

    dst_bytes = dst.stat().st_size
    arrow = "->"
    flag = "" if dst_bytes <= TARGET_BYTES else f"  WARN: still over {TARGET_BYTES/1e6:.0f} MB"
    print(f"  {src_bytes/1e6:.2f} MB {arrow} {dst_bytes/1e6:.2f} MB{flag}")


def main(argv):
    require_tool("ffmpeg")
    require_tool("ffprobe")

    args = argv[1:]
    dry_run = "--dry-run" in args
    args = [a for a in args if a != "--dry-run"]

    if not args:
        targets = list(PRESETS.keys())
    else:
        # Match by substring so you can type "skyline" instead of the full name.
        targets = []
        for needle in args:
            matches = [k for k in PRESETS if needle in k]
            if not matches:
                raise SystemExit(f"no preset matches '{needle}'. options: {list(PRESETS)}")
            targets.extend(matches)

    for name in targets:
        process(name, dry_run)


if __name__ == "__main__":
    main(sys.argv)
