// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

layout(location = 0) in vec3 cowPos;		// Model-space position
layout(location = 1) in vec3 cowNorm;		// Model-space normal

smooth out vec3 fragNorm0;	// Model-space interpolated normal

uniform mat4 xform0;			// Model-to-clip space transform

void main() {
	// Transform vertex position
	gl_Position = xform0 * vec4(cowPos, 1.0);

	// Interpolate normals
	fragNorm0 = cowNorm;
}