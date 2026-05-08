// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

smooth in vec3 fragNorm0;	// Interpolated model-space normal

out vec3 outCol0;	// Final pixel color

void main() {
	// Visualize normals as colors
	outCol0 = normalize(fragNorm0) * 0.5f + vec3(0.5f);
}

