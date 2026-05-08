// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

smooth in vec4 fragNorm1;	// Interpolated model-space normal

uniform int texMode;
uniform sampler2D tex_unit0;
uniform sampler2D tex_unit1;
uniform sampler2D tex_unit2;

out vec4 outCol1;	// Final pixel color was 4 where textureizing. Also was vec2 originizally


void main() {
	//For color
	if (texMode == 0){
		// Visualize normals as colors
		outCol1 = normalize(fragNorm1);// * 0.5f + vec4(0.5f); 
	}

	//For textures
	else if (texMode == 1){
		vec4 texture_color = texture(tex_unit0, vec2(fragNorm1.x,fragNorm1.y)); //*0.5 +fragNorm1*0.5;
		outCol1 = texture_color;
	}
	else if (texMode == 2){
		vec4 texture_color = texture(tex_unit1, vec2(fragNorm1.x,fragNorm1.y));
		outCol1 = texture_color;
	}
	else if (texMode == 3){
		vec4 texture_color = texture(tex_unit2, vec2(fragNorm1.x,fragNorm1.y));
		outCol1 = texture_color;
	}

	

	// Visualize normals as colors
	//	outCol1 = normalize(fragNorm1) * 0.5f + vec4(0.5f);
	
}
