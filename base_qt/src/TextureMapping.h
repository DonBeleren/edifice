// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include "util.hpp"
#include "stb_image.h"
#include "stb_image_write.h"
#include "Building.hpp"

#include <QOpenGLTexture>
#include <string>
#include <unordered_map>

class TextureMapping
{
public:
	//textures
	GLuint tex;
	int image_width, image_height, num_channels;
	unsigned char * image_data;

	// Building texture array. One GL_TEXTURE_2D_ARRAY holding every PNG
	// in assets/textures/wall_*.png and assets/textures/window_*.png as
	// separate layers. The fragment shader samples it via the
	// buildingTextures uniform (texture unit 0). The per-vertex
	// boxMaterial picks the layer.
	QOpenGLTexture* buildingTextureArray = nullptr; // Qt-routed sampler binding
	GLuint          buildingTextureUniform = 0;     // sampler2DArray uniform location
	// xform (mat4) uniform location. Stored as a member because the
	// initializationGLStuff signature takes the location by value, so
	// updates inside the function don't propagate back to the caller.
	// Pre-fix, this caused glUniformMatrix4fv to write into uniform 0
	// (the sampler!) every frame, silently breaking texture sampling.
	GLuint          xformUniform = 0;
	std::unordered_map<std::string, int> textureLayerByName;

	TextureMapping();
	GLuint initializationGLStuff(GLuint shader0, GLuint uniform0);
	void paintGLStuff(float width, float height, GLuint shader0, GLuint uniform0, GLuint uniform1, GLuint uniform2, GLuint texDemo, GLuint tex_unit_location, GLuint textureCounter);
	void textureMain(GLuint buildingShader0, GLuint uniform0, int kTextureUnitInUse);
	void readInImage();
	void prepareTexture();

	// Loads every PNG under assets/textures/ matching wall_*.png or
	// window_*.png into a GL_TEXTURE_2D_ARRAY, populating
	// textureLayerByName. Caller must have a current GL context. Called
	// once from initializationGLStuff. Stem (e.g. "wall_brick_red") is
	// the lookup key the DSL's texture(name) builtin uses.
	void loadBuildingTextureArray();

	// Returns the layer index for a given texture name, or -1 if unknown.
	int  layerForTexture(const std::string& name) const;

	// Static accessor. Building::setTexture (a long way away from any
	// TextureMapping pointer) calls this to resolve a name to a layer
	// without needing to be passed an instance pointer. Set by
	// initializationGLStuff. Effectively a singleton handle since only
	// one TextureMapping exists per app.
	static int layerForName(const std::string& name);
	static TextureMapping* s_instance;


protected:

};