// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "TextureMapping.h"
#include "GLWidget3D.h"

#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#include <QImage>
#include <QString>

TextureMapping* TextureMapping::s_instance = nullptr;

int TextureMapping::layerForName(const std::string& name) {
	if (!s_instance) return -1;
	return s_instance->layerForTexture(name);
}

TextureMapping::TextureMapping() {
	s_instance = this;
}


GLuint TextureMapping::initializationGLStuff(GLuint buildingShader0, GLuint uniform0) {
	glEnable(GL_DEPTH_TEST);//only needs to be run once
	// Backface culling: BuildingBlock winds triangles CW outward, so we tell
	// GL CW = front and cull the back. With the 36-combo windowing this
	// hides internal coincident faces and keeps only the outward-facing copy.
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	// Honor the multisample buffer requested in MainWindow's QGLFormat.
	glEnable(GL_MULTISAMPLE);
	glClearColor(0.55, 0.7, 0.85, 1.0); // daylight sky background

	// Compile and link shader program
	//vector<GLuint> shader1;
	//shader1.push_back(compileShader(GL_VERTEX_SHADER, "buildingOutline_v.glsl"));
	//shader1.push_back(compileShader(GL_FRAGMENT_SHADER, "buildingOutline_f.glsl"));
	//buildingShader1 = linkProgram(shader1);
	//// Release shader sources
	//for (auto s = shader1.begin(); s != shader1.end(); ++s)
	//	glDeleteShader(*s);
	//shader1.clear();

	vector<GLuint> shader0;
	shader0.push_back(compileShader(GL_VERTEX_SHADER, "assets/shaders/building_v.glsl"));
	shader0.push_back(compileShader(GL_FRAGMENT_SHADER, "assets/shaders/building_f.glsl"));
	buildingShader0 = linkProgram(shader0);
	// Release shader sources
	for (auto s = shader0.begin(); s != shader0.end(); ++s)
		glDeleteShader(*s);
	shader0.clear();

	// Locate uniforms. Store as MEMBERS, not into the by-value parameter
	// (which doesn't propagate back to the caller).
	GLint xformLoc   = glGetUniformLocation(buildingShader0, "xform");
	GLint texUniformLoc = glGetUniformLocation(buildingShader0, "buildingTextures");
	xformUniform           = (GLuint)xformLoc;
	buildingTextureUniform = (GLuint)texUniformLoc;
	uniform0 = xformUniform;  // also set the by-value param so caller-side legacy logging is consistent
	std::cout << "[shader] xform uniform location = " << xformLoc
	          << ", buildingTextures uniform location = " << texUniformLoc
	          << "; if -1, the uniform was optimized out"
	          << std::endl;

	// Load every wall_*.png / window_*.png in assets/textures/ as a layer
	// in a single GL_TEXTURE_2D_ARRAY. The DSL's texture(name) and
	// setTexture(group, block, face, name) builtins use the same stems
	// (e.g. "wall_brick_red") to look up layer indices via
	// layerForTexture(); the indices end up in boxStruct::boxMaterial,
	// which the fragment shader uses to sample.
	loadBuildingTextureArray();

	assert(glGetError() == GL_NO_ERROR);

	return buildingShader0;
}

void TextureMapping::paintGLStuff(float width, float height, GLuint buildingShader0, GLuint uniform0, GLuint uniform1, GLuint uniform2, GLuint texDemo, GLuint tex_unit_location, GLuint textureCounter) {
	// Per-script-load error trace: re-fires whenever vaoFace changes
	// (i.e. each new script load), so we can see GL errors specific
	// to a given building's geometry, not just the first one.
	static bool s_traceDone = false;
	static GLuint s_traceLastVao = 0;
	if ((GLuint)bldg->vaoFace != s_traceLastVao) {
		s_traceDone = false;
		s_traceLastVao = (GLuint)bldg->vaoFace;
	}
	auto traceErr = [](const char* tag) {
		if (s_traceDone) return;
		GLenum e = glGetError();
		if (e != GL_NO_ERROR) {
			std::cout << "[paint-trace] after " << tag
			          << " err=0x" << std::hex << e << std::dec << std::endl;
		}
	};
	if (!s_traceDone) {
		// Drain any pre-existing accumulated errors so we attribute
		// each 0x502 to the specific call that raised it.
		while (glGetError() != GL_NO_ERROR) {}
	}

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //does this before or after hte glUseProgram.
	traceErr("glClear");

	//glUseProgram(buildingShader1);
	//	glm::mat4 proj1 = glm::perspective(glm::radians(45.0f), (float)width() / (float)height(), 0.01f, 1000.0f);
	//	glm::mat4 view1 = glm::translate(glm::mat4(1.0f), glm::vec3(0.0, 0.0, -camera.z));
	//	glm::mat4 xform1 = proj1 * view1;
	//	glBindVertexArray(wall_mesh->vaoOutline);
	//	glUniform1i(uniDepth, wall_mesh->depth);
	//	//glUniform3fv(uniColorOutline, 3, glm::value_ptr(wall_mesh->colorOutline)); //this is set manually in wallMesh. 3 is the size
	//	//glUniform1i(uniColorMode, colorMode);
	//	//glUniform1i(uniTexMode, texMode);
	//	glDrawElements(GL_LINES, 8 * wall_mesh->totalRooms, GL_UNSIGNED_INT, 0);//* wall_mesh->totalRooms
	//	glBindVertexArray(0);
	//glUseProgram(0);

	glUseProgram(buildingShader0);
	traceErr("glUseProgram");
	// Create view and projection matrices
	/*float aspect = (float)width() / (float)height();
	glm::mat4 proj = glm::perspective(90.0f, aspect, 0.1f, 100.0f);
	glm::mat4 view = glm::translate(glm::mat4(1.0f), { 0.0f, 0.0f, -camera.z });
	glm::mat4 rot = glm::rotate(glm::mat4(1.0f), glm::radians(camera.y), { 1.0f, 0.0f, 0.0f });
	rot = glm::rotate(rot, glm::radians(camera.x), { 0.0f, 1.0f, 0.0f });
	glm::mat4 model = translate(glm::mat4(1.0f), pos);
	transform = proj * view * rot * model;*/

	//textureCodeGoesHere
	//glBindTexture(GL_TEXTURE_2D, tex);
	//assert(glIsTexture(tex));
	//glUniform1i(tex_unit_location, textureCounter); //what is his refer to top?

	// Near plane at 1.0f (was 0.01f). The 500,000:1 ratio starved depth precision
	// at distance and let coplanar split children of adjacent satellite blocks
	// z-fight into dark patches. Camera::MIN_DISTANCE is 5.0f, so 1.0f is safe.
	glm::mat4 proj1 = glm::perspective(glm::radians(45.0f), width / height, 1.0f, 5000.0f);

	// Orbit camera: pull target to origin → yaw → pitch → pull back by distance.
	// Composing this way means rotation pivots around the building center, not
	// the world origin, so the target stays centered as you drag.
	glm::mat4 toOrigin = glm::translate(glm::mat4(1.0f),
		glm::vec3(-camera->target_x, -camera->target_y, -camera->target_z));
	glm::mat4 yawM   = glm::rotate(glm::mat4(1.0f),
		glm::radians(camera->yaw_deg),   glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 pitchM = glm::rotate(glm::mat4(1.0f),
		glm::radians(camera->pitch_deg), glm::vec3(1.0f, 0.0f, 0.0f));
	glm::mat4 pullback = glm::translate(glm::mat4(1.0f),
		glm::vec3(0.0f, 0.0f, -camera->distance));

	glm::mat4 view1 = pullback * pitchM * yawM * toOrigin;
	glm::mat4 xform = proj1 * view1;
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glBindVertexArray(bldg->vaoFace);
	traceErr("glBindVertexArray");
	// Use the MEMBER xformUniform, not the parameter. The parameter was
	// always 0 due to the pass-by-value bug in initializationGLStuff,
	// which caused us to write the matrix into the sampler uniform every
	// frame and silently break texture sampling.
	glUniformMatrix4fv((GLint)xformUniform, 1, GL_FALSE, glm::value_ptr(xform));
	traceErr("glUniformMatrix4fv(xform)");

	// Bind the building texture array on unit 0 and tell the fragment
	// shader's sampler2DArray uniform to read from it. Per-vertex
	// boxMaterial picks the layer; -1 means "ignore the array, use
	// fragColor instead", which the shader handles.
	if (buildingTextureArray && buildingTextureArray->isCreated()) {
		// Qt-routed bind: equivalent to glActiveTexture(GL_TEXTURE0) +
		// glBindTexture(GL_TEXTURE_2D_ARRAY, id), but goes through Qt's
		// context-bound function table which fixes the sampler-binding
		// edge case that the raw-GL path tripped over on this driver.
		buildingTextureArray->bind(0);
		traceErr("buildingTextureArray->bind(0)");
		if ((GLint)buildingTextureUniform >= 0) {
			glUniform1i((GLint)buildingTextureUniform, 0);
			traceErr("glUniform1i(buildingTextures, 0)");
		}

		// One-shot per VAO change (i.e. once per script load): confirm
		// bind state by reading the active texture binding back via
		// glGet, plus print bounding-box & vertex stats so we can tell
		// a "geometry built but invisible" load apart from a "geometry
		// missing" load.
		static GLuint s_lastDiagVao = 0;
		const GLuint currentVao = (GLuint)bldg->vaoFace;
		if (currentVao != s_lastDiagVao) {
			s_lastDiagVao = currentVao;
			GLint activeUnit = -1, boundArray = -1, boundProg = -1;
			glGetIntegerv(GL_ACTIVE_TEXTURE,            &activeUnit);
			glGetIntegerv(GL_TEXTURE_BINDING_2D_ARRAY,  &boundArray);
			glGetIntegerv(GL_CURRENT_PROGRAM,           &boundProg);
			GLenum err = glGetError();
			std::cout << "[draw-diag] activeTexUnit=" << (activeUnit - GL_TEXTURE0)
			          << " boundArray=" << boundArray
			          << " (expected=" << buildingTextureArray->textureId() << ")"
			          << " program=" << boundProg
			          << " err=0x" << std::hex << err << std::dec
			          << std::endl;
			std::cout << "[draw-diag] vaoFace=" << bldg->vaoFace
			          << " buildingShader0=" << buildingShader0
			          << " xformUniform=" << (GLint)xformUniform
			          << " buildingTextureUniform=" << (GLint)buildingTextureUniform
			          << std::endl;
			// Geometry summary: number of blocks, total boxes, and the
			// drawCount used by glDrawElements. If drawCount is 0 the
			// building is empty (script ran but produced no geometry).
			size_t totalBoxes = 0;
			float xmn= 1e30f, xmx=-1e30f, ymn= 1e30f, ymx=-1e30f, zmn= 1e30f, zmx=-1e30f;
			for (BuildingBlock* b : bldg->blockList) {
				totalBoxes += b->boxCoordinates.size();
				for (const boxStruct& v : b->boxCoordinates) {
					if (v.boxPos.x < xmn) xmn = v.boxPos.x;
					if (v.boxPos.x > xmx) xmx = v.boxPos.x;
					if (v.boxPos.y < ymn) ymn = v.boxPos.y;
					if (v.boxPos.y > ymx) ymx = v.boxPos.y;
					if (v.boxPos.z < zmn) zmn = v.boxPos.z;
					if (v.boxPos.z > zmx) zmx = v.boxPos.z;
				}
			}
			GLsizei drawCount = bldg->blockList.empty() ? 0 :
				(GLsizei)bldg->blockList.back()->texIndices.size();
			std::cout << "[draw-diag] blocks=" << bldg->blockList.size()
			          << " totalVerts=" << totalBoxes
			          << " indices=" << drawCount
			          << " bbox=(" << xmn << ".." << xmx << ", "
			          << ymn << ".." << ymx << ", "
			          << zmn << ".." << zmx << ")"
			          << std::endl;
			std::cout << "[draw-diag] cam: target=("
			          << camera->target_x << "," << camera->target_y << "," << camera->target_z
			          << ") yaw=" << camera->yaw_deg
			          << " pitch=" << camera->pitch_deg
			          << " dist=" << camera->distance
			          << std::endl;
		}
	}
	//glUniform1f(uniform1,  bldg->texMode);//y
	//glUniform1f(uniform2, bldg->colorMode); //y
	//glUniform1i(texDemo, bldg->texDemoValue); //y

	//glUniform1i(uniDepth, wall_mesh->depth); //retrieves the data from wall mesh for connection
	//glUniform3fv(uniBuildingColor, 3, glm::value_ptr(building_mesh->buildingColor));//this is set manually in wallMesh
	//glUniform1i(uniTexMode, texMode);
	if (bldg->blockList.size() == 0) {
		glDrawElements(GL_TRIANGLES, 0, GL_UNSIGNED_INT, 0);
	} else {
		const GLsizei drawCount = (GLsizei)bldg->blockList[bldg->blockList.size() - 1]->texIndices.size();
		glDrawElements(GL_TRIANGLES, drawCount, GL_UNSIGNED_INT, 0);
	}
	traceErr("glDrawElements");
	s_traceDone = true; // only trace the first paint
#if 0  // legacy [draw] diagnostic. Re-enable if rendering breaks again.
	{
		static int s_lastVAO = -1;
		static GLsizei s_lastCount = -1;
		const int currVAO = (int)bldg->vaoFace;
		if (currVAO != s_lastVAO || drawCount != s_lastCount) {
			GLenum drawErr = glGetError();
			std::cout << "[draw] vao=" << currVAO
			          << " indices=" << drawCount
			          << " blocks=" << bldg->blockList.size()
			          << " texArray=" << buildingTextureArray
			          << " err=0x" << std::hex << drawErr << std::dec
			          << std::endl;
			s_lastVAO = currVAO;
			s_lastCount = drawCount;
		}
	}
#endif
	glBindVertexArray(0);
	glUseProgram(0);
}



void TextureMapping::textureMain(GLuint buildingShader0, GLuint uniform0, int textureCounter){
	readInImage();
	glActiveTexture(GL_TEXTURE0 + textureCounter);
	uniform0 = glGetUniformLocation(buildingShader0, "tex_unit");
	prepareTexture();
	assert(glGetError() == GL_NO_ERROR);
}

void TextureMapping::readInImage() {
	const char * filename = "assets/textures/Brick-Texture1.png";//loading the image
	image_data = stbi_load(filename, &image_width, &image_height, &num_channels, 0);

	// Do some simple checking.
	if (image_data == nullptr) {
		std::cerr << "Image reading failed." << std::endl;
	}
	else if (num_channels != 3 && num_channels != 4) {
		std::cerr << "The loaded image doesn't have RGB color components." << std::endl;
		std::cerr << "The loaded image has " << num_channels << " channels" << std::endl;
	}
	else {
		std::cout << "The image loaded has size " << image_width << "x" << image_height << std::endl;
	}
}

void TextureMapping::prepareTexture() {
	// Manages the memory data in `image_data` as an OpenGL texture.
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexImage2D(GL_TEXTURE_2D,				// The texture is 2D. (guess what, 1D and 3D are also supported by OpenGL.)
		0,							// level of mipmapping. Just make this 0.
		GL_RGB,					// How the image should be represented.
		image_width, image_height,		// width and height of the image
		0,							// Don't worry about this.
		GL_RGB,					// The format of the image data source. `image_data` has 3 channels.
		GL_UNSIGNED_BYTE,			// Data type of the image data source. `image_data` is an array of unsigned char.
		image_data);
	// Sets wrapping and filtering of the texture. Don't worry about them - just copy/paste.
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// Generates mipmapping for better sampling.
	glGenerateMipmap(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, 0);
	assert(glGetError() == GL_NO_ERROR);
	delete[] image_data;
}

// ---------- Building texture array --------------------------------------

void TextureMapping::loadBuildingTextureArray() {
	// Catalog of texture stems to load. Order here defines the layer index
	// (which is what setTexture stores in boxStruct::boxMaterial). Adding
	// a new texture: drop a wall_*.png / window_*.png in assets/textures/
	// and append its stem here. All files MUST share the same dimensions.
	// GL_TEXTURE_2D_ARRAY requires a uniform layer size. The tools/
	// gen_textures.py generator emits all of these at 256x256 RGB.
	static const char* kStems[] = {
		"wall_brick_red",
		"wall_brick_brown",
		"wall_concrete",
		"wall_stucco",
		"wall_wood",
		"wall_metal",
		"wall_stone",
		"wall_grass",
		"wall_panel_white",
		"wall_panel_gray",
		"wall_panel_dark",
		"wall_panel_blue",
		"wall_panel_green",
		"window_grid_2x2",
		"window_grid_3x3",
		"window_grid_4x2",
		"window_strip",
		"window_arch",
		"window_circle",
	};
	const int kCount = sizeof(kStems) / sizeof(kStems[0]);
	const int kLayerW = 256;
	const int kLayerH = 256;

	// Decode each PNG via Qt's QImage, convert to RGBA8888, and flip
	// vertically so OpenGL's bottom-up texture coords match QImage's
	// top-down storage. Using QImage (instead of stb_image) keeps
	// every texture-pipeline call inside Qt's image+GL ecosystem,
	// which is the suspected fix for the NaN-on-sample issue.
	std::vector<QImage> images;
	images.reserve(kCount);
	for (int i = 0; i < kCount; ++i) {
		QString path = QString("assets/textures/") + kStems[i] + ".png";
		QImage img(path);
		if (img.isNull()) {
			std::cout << "[texture] failed to load " << kStems[i]
			          << "; slot left blank" << std::endl;
			images.push_back(QImage(kLayerW, kLayerH, QImage::Format_RGBA8888));
			continue;
		}
		if (img.width() != kLayerW || img.height() != kLayerH) {
			std::cout << "[texture] " << kStems[i] << " has size "
			          << img.width() << "x" << img.height()
			          << " (expected " << kLayerW << "x" << kLayerH
			          << "); slot left blank" << std::endl;
			images.push_back(QImage(kLayerW, kLayerH, QImage::Format_RGBA8888));
			continue;
		}
		// `mirrored()` flips Y to match GL convention. QImage stores
		// rows top-to-bottom; OpenGL textures sample from bottom-to-top.
		images.push_back(img.convertToFormat(QImage::Format_RGBA8888).mirrored());
		textureLayerByName[kStems[i]] = i;
	}

	// QOpenGLTexture handles the entire upload + bind path through Qt's
	// context-bound function dispatch. This routes around the raw-GL
	// sampler-binding edge case that produced NaN samples in every prior
	// attempt despite verified-correct binding state.
	buildingTextureArray = new QOpenGLTexture(QOpenGLTexture::Target2DArray);
	buildingTextureArray->setSize(kLayerW, kLayerH);
	buildingTextureArray->setLayers(kCount);
	buildingTextureArray->setFormat(QOpenGLTexture::RGBA8_UNorm);
	// Allocate the full mip chain (256, 128, ..., 1 = 9 levels). Mip 0 is
	// uploaded explicitly per-layer below; the rest get generated via
	// glGenerateMipmap. Without mips, distant textures alias into
	// shimmering/dotty patterns, especially the window-grid textures.
	buildingTextureArray->setMipLevels(buildingTextureArray->maximumMipLevels());
	buildingTextureArray->allocateStorage();
	buildingTextureArray->setMagnificationFilter(QOpenGLTexture::Linear);
	buildingTextureArray->setWrapMode(QOpenGLTexture::Repeat);

	while (glGetError() != GL_NO_ERROR) {} // drain any pre-existing errors
	for (int i = 0; i < kCount; ++i) {
		buildingTextureArray->setData(0, i,                          // mip level, layer
		                              QOpenGLTexture::RGBA,
		                              QOpenGLTexture::UInt8,
		                              images[i].constBits());
		GLenum e = glGetError();
		if (e != GL_NO_ERROR) {
			std::cout << "[texture] setData(layer=" << i << ", " << kStems[i]
			          << ") err=0x" << std::hex << e << std::dec << std::endl;
		}
	}

	// Build the rest of the mip chain. mip 0 (full-res) is already
	// uploaded for every layer above; this filters down to 128, 64, ...
	// and writes the smaller levels into the storage we allocated.
	buildingTextureArray->generateMipMaps();

	// Pin sampler state for trilinear (mipmap-aware) min filter and
	// max-supported anisotropic filtering. Trilinear eliminates the
	// distance shimmer; AF sharpens surfaces seen at oblique angles
	// (the tower walls when the camera is below the cap, etc.).
	// AF: GL_TEXTURE_MAX_ANISOTROPY is core in GL 4.6, but the
	// EXT_texture_filter_anisotropic constants have been universal for
	// 20+ years; we define them inline since gl_core_3_3.h doesn't.
	#ifndef GL_TEXTURE_MAX_ANISOTROPY
	#define GL_TEXTURE_MAX_ANISOTROPY     0x84FE
	#endif
	#ifndef GL_MAX_TEXTURE_MAX_ANISOTROPY
	#define GL_MAX_TEXTURE_MAX_ANISOTROPY 0x84FF
	#endif

	buildingTextureArray->bind();
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S,     GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T,     GL_REPEAT);

	GLfloat maxAniso = 1.0f;
	glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &maxAniso);
	if (maxAniso > 1.0f) {
		glTexParameterf(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_ANISOTROPY, maxAniso);
		std::cout << "[texture] anisotropic filtering enabled, max=" << maxAniso << std::endl;
	} else {
		std::cout << "[texture] anisotropic filtering NOT available (max=" << maxAniso << ")" << std::endl;
	}

	GLenum loadErr = glGetError();
	std::cout << "[texture] loaded " << textureLayerByName.size() << "/" << kCount
	          << " into QOpenGLTexture array (id=" << buildingTextureArray->textureId()
	          << ", isCreated=" << (buildingTextureArray->isCreated() ? "yes" : "NO")
	          << ", err=0x" << std::hex << loadErr << std::dec
	          << ")" << std::endl;
}

int TextureMapping::layerForTexture(const std::string& name) const {
	auto it = textureLayerByName.find(name);
	if (it == textureLayerByName.end()) return -1;
	return it->second;
}