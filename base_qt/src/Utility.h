// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#ifndef UTILITY_H
#define UTILITY_H

#include <glm/glm.hpp>
#include <vector>
#include <string>

using namespace std;

struct boxStruct {
	glm::vec3 boxPos;		// Position
	glm::vec3 boxNorm;		// Color (legacy field name; reused as the per-vertex
							// color the fragment shader applies when boxMaterial < 0)
	float     boxMaterial = -1.0f;  // Texture-array layer index, or -1 for "use color"
};

#endif