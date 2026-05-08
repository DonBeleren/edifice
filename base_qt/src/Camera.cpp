// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "Camera.h"
#include <cmath>

namespace {
    constexpr float DEG_PER_PIXEL = 0.3f;     // mouse rotation sensitivity
    constexpr float ZOOM_PER_PIXEL = 1.0f;    // mouse zoom sensitivity
    constexpr float PITCH_LIMIT = 89.0f;
    constexpr float MIN_DISTANCE = 5.0f;
    constexpr float DEFAULT_YAW = 30.0f;      // 3/4 view: 30° around Y
    constexpr float DEFAULT_PITCH = 20.0f;    // ...with 20° downward tilt
}

Camera::Camera()
    : w(1), h(1), cx(0), cy(0),
      yaw_deg(DEFAULT_YAW), pitch_deg(DEFAULT_PITCH),
      distance(200.0f),
      target_x(0.0f), target_y(0.0f), target_z(0.0f)
{
}

void Camera::setWindowSize(int w_, int h_)
{
    w = w_;
    h = h_;
}

void Camera::mouseDown(int x, int y)
{
    cx = x;
    cy = y;
}

void Camera::mouseUp()
{
    // No-op: rotate() updates orientation incrementally during drag, so there
    // is nothing to commit on release.
}

void Camera::rotate(int x, int y)
{
    // Incremental delta in pixels. Updating cx/cy each call (instead of from
    // mouseDown anchor) makes rotation linear in mouse movement, regardless
    // of how far you drag.
    float dx = static_cast<float>(x - cx);
    float dy = static_cast<float>(y - cy);
    cx = x;
    cy = y;

    // "Natural" direction: drag right turns the building right, drag down
    // tilts the top of the building toward the camera.
    yaw_deg   += dx * DEG_PER_PIXEL;
    pitch_deg += dy * DEG_PER_PIXEL;

    if (pitch_deg >  PITCH_LIMIT) pitch_deg =  PITCH_LIMIT;
    if (pitch_deg < -PITCH_LIMIT) pitch_deg = -PITCH_LIMIT;
}

void Camera::zoom(int x, int y)
{
    float dy = static_cast<float>(y - cy);
    cy = y;
    distance += dy * ZOOM_PER_PIXEL;
    if (distance < MIN_DISTANCE) distance = MIN_DISTANCE;
}

void Camera::frameToBox(float xmin, float xmax, float ymin, float ymax,
                        float zmin, float zmax)
{
    target_x = (xmin + xmax) * 0.5f;
    target_y = (ymin + ymax) * 0.5f;
    target_z = (zmin + zmax) * 0.5f;

    float ex = xmax - xmin;
    float ey = ymax - ymin;
    float ez = zmax - zmin;
    float radius = 0.5f * std::sqrt(ex * ex + ey * ey + ez * ez);

    // Vertical FOV in TextureMapping is 45°; tan(22.5°) ≈ 0.4142. 1.4× pad.
    distance = radius / 0.4142f * 1.4f;
    if (distance < MIN_DISTANCE) distance = MIN_DISTANCE;

    yaw_deg = DEFAULT_YAW;
    pitch_deg = DEFAULT_PITCH;
}

void Camera::panRight(float amount)
{
    // Pan the target rightward in screen space, i.e. along the camera's
    // local +X axis projected to world. The view matrix rotates the world
    // by yaw around +Y (glm::rotate, right-hand rule), so the camera's
    // local right axis in world space is (cos(yaw), 0, sin(yaw)). Pitch
    // doesn't affect it (pitch is around the camera's local X axis).
    // Previous formula had the Z sign flipped, which made A/D move along
    // a non-camera-aligned diagonal once you orbited away from yaw=0.
    float yaw_rad = yaw_deg * 3.14159265f / 180.0f;
    target_x += amount * std::cos(yaw_rad);
    target_z += amount * std::sin(yaw_rad);
}

void Camera::panUp(float amount)
{
    // Approximate "screen up" as world Y. With pitch this isn't perfectly
    // screen-aligned, but it's the intuitive behavior for buildings (W/S
    // shifts the view up/down along the gravity axis).
    target_y += amount;
}
