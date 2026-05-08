// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

layout(location = 0) in vec2 wallPos;		// Model-space position
layout(location = 1) in vec2 wallNorm;		// Model-space normal

smooth out vec4 fragNorm1;	// Model-space interpolated normal

uniform mat4 xform1;			// Model-to-clip space transform
uniform int depth;
uniform vec3 colorWall;
uniform vec3 colorOutline;
uniform int colorMode;

void main() {
	//for colors
	if (colorMode == 0){ //no txt file
		gl_Position = xform1 * vec4(wallPos, depth, 1.0);
		fragNorm1 = vec4(0.1f, 0.4f, 0.1f, 0.1f); 
	}
	else if (colorMode == 1){ //colorWall preset
		gl_Position = xform1 * vec4(wallPos, depth + 0.1f, 1.0);
		fragNorm1 = vec4(colorWall, 0.1f)* 0.8 + vec4(.7, 0.5, 0.7, 1.0);
	}
	else if (colorMode == 2){ //colorOutline preset
		gl_Position = xform1 * vec4(wallPos, depth + 0.6f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(colorOutline, 0.1f); // * 0.1f + vec4(1.0, 0.9, 0.1, 1.0);
	}
	else if (colorMode == 3){ //start of split colors
		gl_Position = xform1 * vec4(wallPos, depth + 0.1f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(0.3f,0.2f,0.1f, 0.1f); // * 0.1f + vec4(1.0, 0.9, 0.1, 1.0);
	}
	else if (colorMode == 4){
		gl_Position = xform1 * vec4(wallPos, depth + 0.8f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(0.6f,0.1f,0.3f, 0.1f); // * 0.1f + vec4(1.0, 0.9, 0.1, 1.0);
	}
	else if (colorMode == 5){
		gl_Position = xform1 * vec4(wallPos, depth + 0.8f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(0.1f,0.8f,0.3f, 0.1f); // * 0.1f + vec4(1.0, 0.9, 0.1, 1.0);
	}
	else if (colorMode == 6){
		gl_Position = xform1 * vec4(wallPos, depth + 0.8f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(0.1f,0.3f,0.8f, 0.1f); // * 0.1f + vec4(1.0, 0.9, 0.1, 1.0);
	}

	//for textures
	else if (colorMode == 7){ //texture
		gl_Position = xform1 * vec4(wallPos, depth + 0.45f, 1.0); //gl_Position is 4d vector
		fragNorm1 = vec4(wallNorm,0.2f, 0.1f);
	}

}
