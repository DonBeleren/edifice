// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

layout(location = 0) in vec3  buildingPos;		// Model-space position
layout(location = 1) in vec3  buildingNorm;		// Per-vertex color (legacy slot name)
layout(location = 2) in float buildingMaterial; // Texture array layer index, -1 = use color

smooth out vec3  fragColor;		// Color from setColor pipeline
smooth out vec3  fragWorldPos;	// World-space position, for derivative-based normals
flat   out float fragMaterial;	// Forwarded layer index. Flat so face triangles agree.

uniform mat4 xform;				// Model-to-clip space transform

void main() {
	vec4 worldPos = vec4(buildingPos.x, buildingPos.y, buildingPos.z - 2, 1.0);
	gl_Position = xform * worldPos;

	fragColor    = buildingNorm;
	fragWorldPos = worldPos.xyz;
	fragMaterial = buildingMaterial;
}
