# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
"""
Facade.txt generator for Edifice.

Produces a script that builds:
  - 14 starting blocks (ground + 9 satellites + 4 antennas)
  - Each satellite's exposed vertical faces are subdivided into a windowed
    grid (rooms x window strips), so windows are visible from every angle.
  - Tower base, ground, and antenna coloring.

Naming convention (per block, per face):
  <X><F>fNN          - block X, face F, floor NN (NN = 01 (bottom) .. FLOORS_TOTAL)
  <X><F>fNNrM        - room M on that floor
  <X><F>fNNrMwK      - window strip K in room M

Face keys: F=front, B=back, L=left, R=right.
So `aFf01r2w3` is window strip 3, room 2, top floor of block a's FRONT face;
`aLf01r2w3` is the same on block a's LEFT face.

Currently configured for **36 combos**: windows on all 4 side faces of all
9 satellite blocks, including inner faces and the buried 'e' block. Inner
faces are hidden by adjacent blocks at runtime so they're wasted geometry,
but emitting them lets us reproduce the access-violation crash that 36-combo
configurations have triggered in the past so it can be debugged with the
diag.log instrumentation in Building.cpp. Drop back to outer-only by
restoring the original BLOCK_OUTER_FACES dict (corners=2, edges=1, e=0).

To regenerate after edits:
  py tools/gen_facade.py > base_qt/assets/scripts/Facade.txt
"""

# --- knobs ---
FLOORS_TOTAL = 20

# Floor split percentages (FLOORS_TOTAL - 1 splits → FLOORS_TOTAL slabs).
FLOOR_PCTS = [
    0.05, 0.052, 0.0555, 0.0588, 0.0625, 0.0666, 0.0714, 0.0769, 0.083, 0.091,
    0.1, 0.111, 0.125, 0.143, 0.1666, 0.2, 0.25, 0.333, 0.5,
]
assert len(FLOOR_PCTS) == FLOORS_TOTAL - 1

# Per-floor room split percentages. 11 splits → 12 roughly-equal-width rooms.
ROOM_PCTS = [0.0833, 0.0909, 0.1, 0.1111, 0.125, 0.1429, 0.1667, 0.2, 0.25, 0.333, 0.5]

# Alternate windowed/plain so dark wall pillars sit between window columns.
WINDOWED_ROOMS = [2, 4, 6, 8, 10, 12]

# Per-room window split percentages along y (5 splits → 6 strips; last makes 2)
WIN_PCTS = [0.1, 0.12, 0.22, 0.26, 0.40, 0.50]

# Which (block, face) combos to window.
#   F = front (-z), B = back (+z), L = left (-x), R = right (+x)
# The third element is the room-split axis: x for front/back faces (rooms run
# horizontally in X), z for left/right faces (rooms run horizontally in Z).
# BuildingBlock convention: "front"=-Z, "back"=+Z, "left"=-X, "right"=+X
#
# 36-combo: every satellite block gets all 4 side faces windowed.
ALL_4_SIDES = [
    ("front", "F", "x"),
    ("back",  "B", "x"),
    ("left",  "L", "z"),
    ("right", "R", "z"),
]
BLOCK_OUTER_FACES = {
    "a": ALL_4_SIDES,
    "b": ALL_4_SIDES,
    "c": ALL_4_SIDES,
    "d": ALL_4_SIDES,
    "e": ALL_4_SIDES,
    "f": ALL_4_SIDES,
    "g": ALL_4_SIDES,
    "h": ALL_4_SIDES,
    "i": ALL_4_SIDES,
}

# Colors
DARK = (0.15, 0.15, 0.15)
WINDOW = (0.68, 0.85, 0.92)


def fmt_float(v):
    s = repr(float(v))
    if "." not in s:
        s += ".0"
    return s


def fmt_color(c):
    return ", ".join(fmt_float(v) for v in c)


out = []
def emit(line=""):
    out.append(line)


# --- Header: blocks + group ---
emit("/* === Blocks === */")
emit("ground    = obj(box,  0.0,   0.0,  0.0, 120.0, 120.0,   1.0)")
emit("a         = obj(box, 50.0,   1.0, 50.0,   5.0,   5.0,  61.0)")
emit("b         = obj(box, 55.0,   1.0, 50.0,   5.0,   5.0,  83.0)")
emit("c         = obj(box, 60.0,   1.0, 50.0,   5.0,   5.0,  46.0)")
emit("d         = obj(box, 50.0,   1.0, 55.0,   5.0,   5.0,  83.0)")
emit("e         = obj(box, 55.0,   1.0, 55.0,   5.0,   5.0, 101.0)")
emit("f         = obj(box, 60.0,   1.0, 55.0,   5.0,   5.0,  83.0)")
emit("g         = obj(box, 50.0,   1.0, 60.0,   5.0,   5.0,  46.0)")
emit("h         = obj(box, 55.0,   1.0, 60.0,   5.0,   5.0, 101.0)")
emit("i         = obj(box, 60.0,   1.0, 60.0,   5.0,   5.0,  61.0)")
emit("antenna   = obj(box, 56.0, 102.0, 55.0,   3.0,   2.0,   4.0)")
emit("antennaa  = obj(box, 57.0, 106.0, 55.0,   1.0,   1.0,   6.0)")
emit("antennab  = obj(box, 56.0, 102.0, 63.0,   3.0,   2.0,   4.0)")
emit("antennabb = obj(box, 57.0, 106.0, 63.0,   1.0,   1.0,   6.0)")
emit()
emit("makeGroup(tower)")
for n in ["ground", "a", "b", "c", "d", "e", "f", "g", "h", "i",
          "antenna", "antennaa", "antennab", "antennabb"]:
    emit(f"tower.insert({n})")
emit()


WINDOWED_FLOORS = list(range(1, FLOORS_TOTAL + 1))
ROOMS_PER_FLOOR = len(ROOM_PCTS) + 1
PLAIN_ROOMS = [room for room in range(1, ROOMS_PER_FLOOR + 1) if room not in WINDOWED_ROOMS]


def face_name_funcs(block, face_key):
    """Return (f, r, w) prefix-aware namers for one (block, face) combo."""
    p = f"{block}{face_key}"  # e.g. aF, bL
    def f(n):       return f"{p}f{n:02d}"
    def r(n, m):    return f"{p}f{n:02d}r{m}"
    def w(n, m, k): return f"{p}f{n:02d}r{m}w{k}"
    return f, r, w


def emit_face_splits(block, face_name, face_key, room_axis):
    """Emit floor + room + window splits for one (block, face)."""
    f, r, w = face_name_funcs(block, face_key)

    emit(f"/* --- {block} {face_name} ({face_key}): floors --- */")
    for i, pct in enumerate(FLOOR_PCTS):
        floor_n = i + 1  # 1, 2, ..., 19. surfaceSplit lops the bottom slab
                          # off first, so this iteration order makes f01 the
                          # bottom floor and f20 the top.
        if i < len(FLOOR_PCTS) - 1:
            emit(f"({f(floor_n)}, {face_name}) = surfaceSplit(tower, {block}, {face_name}, Y, {fmt_float(pct)})")
        else:
            emit(f"({f(floor_n)}, {f(floor_n + 1)}) = surfaceSplit(tower, {block}, {face_name}, Y, {fmt_float(pct)})")

    for n in WINDOWED_FLOORS:
        for j, pct in enumerate(ROOM_PCTS):
            room_n = j + 1
            if j < len(ROOM_PCTS) - 1:
                emit(f"({r(n, room_n)}, {f(n)}) = surfaceSplit(tower, {block}, {f(n)}, {room_axis}, {fmt_float(pct)})")
            else:
                emit(f"({r(n, room_n)}, {r(n, room_n + 1)}) = surfaceSplit(tower, {block}, {f(n)}, {room_axis}, {fmt_float(pct)})")

        for room in WINDOWED_ROOMS:
            for k, pct in enumerate(WIN_PCTS):
                win_n = k + 1
                if k < len(WIN_PCTS) - 1:
                    emit(f"({w(n, room, win_n)}, {r(n, room)}) = surfaceSplit(tower, {block}, {r(n, room)}, y, {fmt_float(pct)})")
                else:
                    emit(f"({w(n, room, win_n)}, {w(n, room, win_n + 1)}) = surfaceSplit(tower, {block}, {r(n, room)}, y, {fmt_float(pct)})")
    emit()


def emit_face_colors(block, face_name, face_key):
    """Emit setColor calls for one (block, face). Must run after ALL splits."""
    f, r, w = face_name_funcs(block, face_key)

    emit(f"/* --- {block} {face_name} ({face_key}) colors --- */")
    for n in WINDOWED_FLOORS:
        for room in PLAIN_ROOMS:
            emit(f"setColor(tower, {block}, {r(n, room)}, {fmt_color(DARK)})")
        for room in WINDOWED_ROOMS:
            for k in range(1, len(WIN_PCTS) + 2):  # w1..w7
                c = WINDOW if k % 2 == 0 else DARK
                emit(f"setColor(tower, {block}, {w(n, room, k)}, {fmt_color(c)})")
    emit()


# --- Phase 1: ALL splits first. surfaceSplit rebuilds texCoords from a gray
# default colorMap, wiping any color set before it, so colors must come last.
emit("/* ###################### SPLITS ###################### */")
for block, faces in BLOCK_OUTER_FACES.items():
    for face_name, face_key, room_axis in faces:
        emit_face_splits(block, face_name, face_key, room_axis)


# --- Phase 2: ALL colors. Nothing rebuilds texCoords after this point.
emit("/* ###################### COLORS ###################### */")
for block, faces in BLOCK_OUTER_FACES.items():
    for face_name, face_key, _ in faces:
        emit_face_colors(block, face_name, face_key)


# --- Tower base coloring (faces NOT touched by the per-block splits) ---
emit("/* === Tower base color (unsplit faces) === */")
for face, c in [("front", (0.1, 0.1, 0.1)), ("back",  (0.1, 0.1, 0.1)),
                ("left",  (0.1, 0.1, 0.1)), ("right", (0.1, 0.1, 0.1)),
                ("top",   (0.4, 0.4, 0.4)), ("bottom", (0.1, 0.1, 0.1))]:
    emit(f"setColor(tower, null, {face}, {fmt_color(c)})")
emit()

# Ground
emit("/* === Ground === */")
for face in ["top", "bottom"]:
    emit(f"setColor(tower, ground, {face}, 0.8, 0.8, 0.8)")
for face in ["left", "right", "front", "back"]:
    emit(f"setColor(tower, ground, {face}, 1.0, 1.0, 1.0)")
emit()

# Antennas
emit("/* === Antennas === */")
for ant in ["antenna", "antennaa", "antennab", "antennabb"]:
    for face in ["top", "bottom", "left", "right", "front", "back"]:
        emit(f"setColor(tower, {ant}, {face}, 0.95, 0.95, 0.95)")
    emit()


print("\n".join(out))
