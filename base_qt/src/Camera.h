// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

// Orbit camera: rotates around a target point at a fixed distance.
//   - mouse drag: yaw (around world Y) + pitch (around camera X)
//   - wheel:      zooms (changes distance)
//   - WASD:       pans the target in screen-aligned XY
//   - frameToBox: sets target to box center, distance to fit, restores 3/4 view
//
// Sensitivity is constant (degrees per pixel), so rotation feels the same at
// every angle. Pitch is clamped to ±89° so the camera never flips upside down.
class Camera
{
public:
    Camera();

    void setWindowSize(int w, int h);
    void mouseDown(int cx, int cy);
    void rotate(int x, int y);
    void zoom(int x, int y);
    void mouseUp();

    void frameToBox(float xmin, float xmax, float ymin, float ymax, float zmin, float zmax);

    // Pan the target on the screen-aligned XY plane (used by WASD).
    void panRight(float amount);
    void panUp(float amount);

public:
    int w, h;
    int cx, cy;          // last mouse position, for incremental drag deltas

    float yaw_deg;       // around world Y
    float pitch_deg;     // around camera-local X
    float distance;      // camera-to-target

    float target_x;      // pivot point (building center after frameToBox)
    float target_y;
    float target_z;
};
