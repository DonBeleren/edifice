// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#version 410

smooth in vec3  fragColor;
smooth in vec3  fragWorldPos;
flat   in float fragMaterial;	// >= 0 → texture array layer; < 0 → use fragColor

uniform sampler2DArray buildingTextures;

// Explicit color attachment binding: don't rely on the driver's
// implicit binding for fragment outputs.
layout(location = 0) out vec4 outCol1;

void main() {
	// Flat per-triangle normal from screen-space derivatives of world position.
	vec3 N = normalize(cross(dFdx(fragWorldPos), dFdy(fragWorldPos)));

	vec3 baseCol;
	if (fragMaterial >= 0.0) {
		// Planar UV projection: pick the world-space plane whose normal
		// is most aligned with the face's normal, and use its other two
		// axes as UV. This auto-orients texture mapping per face without
		// needing per-vertex UVs.
		vec3 absN = abs(N);
		vec2 uv;
		if (absN.x > absN.y && absN.x > absN.z) {
			uv = fragWorldPos.zy; // face mostly X-facing
		} else if (absN.y > absN.z) {
			uv = fragWorldPos.xz; // face mostly Y-facing (top/bottom)
		} else {
			uv = fragWorldPos.xy; // face mostly Z-facing
		}
		baseCol = texture(buildingTextures, vec3(uv * 0.5, fragMaterial)).rgb;
	} else {
		baseCol = fragColor;
	}

	// Single directional key light. abs() makes lighting orientation-
	// agnostic so we don't depend on triangle winding.
	vec3 L = normalize(vec3(0.4, 1.0, 0.5));
	float NdotL = abs(dot(N, L));
	float ambient = 0.5;
	float diffuse = NdotL * 0.65;
	float lighting = ambient + diffuse;

	outCol1 = vec4(baseCol * lighting, 1.0);
}
