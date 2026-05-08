// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 420

layout(location = 0) in vec3 pos;		// Model-space position
layout(location = 1) in vec2 tex_uv;		// Model-space normal


uniform mat4 xform;			// Model-to-clip space transform

smooth out vec2 vsout_tex_uv;	// Model-space interpolated normal

uniform float scale_factor;// uniform scale variables come from the application.

uniform mat4 transf;// uniform translate matrix comes from the application

void main() {
	gl_Position =    xform * transf * vec4(pos*scale_factor, 1.0);// Transform vertex position

	vsout_tex_uv = tex_uv;
}