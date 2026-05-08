// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 420

out vec4 outCol;
uniform sampler2D tex_unit;	// Texture unit number.
smooth in vec2 vsout_tex_uv;	// texture


void main() {
	// Visualize normals as colors
	vec4 texture_color = texture(tex_unit, vsout_tex_uv);
	outCol = texture_color;
}