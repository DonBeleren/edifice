// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "BuildingBlock.h"
using namespace std;
using namespace glm;

// Debugging Locks:
bool boundingBoxLock = false;
bool faceNamesLock = false;

BuildingBlock::BuildingBlock() {}

// Helper: emit one boxStruct per face-vertex, default-colored gray with no
// texture. The texCoords array is the per-face vertex pool the renderer
// reads; texIndices is identity-valued (the GL element-array buffer).
static void seedTexCoordsAndIndices(
		const vector<vector<int>>& faces,
		const vector<boxStruct>& boxCoordinates,
		vector<boxStruct>& texCoords,
		vector<int>& texIndices) {
	const vec3 defaultColor(0.5f, 0.5f, 0.5f);
	for (size_t i = 0; i < faces.size(); ++i) {
		for (size_t j = 0; j < faces[i].size(); ++j) {
			boxStruct c;
			c.boxPos      = boxCoordinates[faces[i][j]].boxPos;
			c.boxNorm     = defaultColor;
			c.boxMaterial = -1.0f;
			texCoords.push_back(c);
		}
	}
	for (size_t i = 0; i < texCoords.size(); ++i) {
		texIndices.push_back((int)i);
	}
}

BuildingBlock::BuildingBlock(string name, string type, float pos_x, float pos_y, float pos_z, float length, float width, float height) {
	this->name = name;
	this->type = type;

	// Dispatch on primitive type. "gable" and "hip" emit different vertex
	// pools and face lists than the standard 6-face cube; everything else
	// (including the empty / "box" / unknown) falls through to the box path.
	if (type == "gable") {
		// Gable roof. Pitched, ridge along Z (parallel to depth).
		// 6 vertices: 4 base corners + 2 ridge endpoints.
		const float halfW = length * 0.5f;
		boxCoordinates.resize(6);
		boxCoordinates[0].boxPos = vec3(pos_x,          pos_y,          pos_z);          // v0 base FL
		boxCoordinates[1].boxPos = vec3(pos_x + length, pos_y,          pos_z);          // v1 base FR
		boxCoordinates[2].boxPos = vec3(pos_x,          pos_y,          pos_z + width);  // v2 base BL
		boxCoordinates[3].boxPos = vec3(pos_x + length, pos_y,          pos_z + width);  // v3 base BR
		boxCoordinates[4].boxPos = vec3(pos_x + halfW,  pos_y + height, pos_z);          // v4 ridge front
		boxCoordinates[5].boxPos = vec3(pos_x + halfW,  pos_y + height, pos_z + width);  // v5 ridge back

		// 5 faces: 1 base quad + 2 slope quads + 2 triangle gable ends.
		// Every face is stored as 6 indices (two triangles' worth) so the
		// per-face stamping math in setColor / setTexture / surfaceSplit
		// (which assumes `i + 6 * faceIndex`) stays uniform. Triangle
		// faces pad with a degenerate triangle (repeated vertex). Winding
		// follows Edifice's CW-front convention: each tri's geometric
		// normal must point INTO the building (same direction as the
		// outside camera's view direction looking IN).
		faces = {
			// bottom (CW from below): tri (1,0,2) + tri (2,3,1)
			{1, 0, 2, 2, 3, 1},
			// slopeLeft (-X side): tri (0,4,5) + tri (5,2,0)
			{0, 4, 5, 5, 2, 0},
			// slopeRight (+X side): tri (5,4,1) + tri (1,3,5)
			{5, 4, 1, 1, 3, 5},
			// gableFront (-Z end): tri (0,1,4) + degenerate (4,4,4)
			{0, 1, 4, 4, 4, 4},
			// gableBack (+Z end): tri (3,2,5) + degenerate (5,5,5)
			{3, 2, 5, 5, 5, 5},
		};
	}
	else if (type == "hip") {
		// Hip roof. 4 sloped sides meeting at a ridge along the longer
		// footprint axis. We assume length >= width; if width > length, swap
		// the ridge orientation. 6 vertices: 4 base corners + 2 ridge ends.
		const bool ridgeAlongX = (length >= width);
		const float inset = (ridgeAlongX ? width : length) * 0.5f;
		boxCoordinates.resize(6);
		boxCoordinates[0].boxPos = vec3(pos_x,          pos_y, pos_z);            // v0 base FL
		boxCoordinates[1].boxPos = vec3(pos_x + length, pos_y, pos_z);            // v1 base FR
		boxCoordinates[2].boxPos = vec3(pos_x,          pos_y, pos_z + width);    // v2 base BL
		boxCoordinates[3].boxPos = vec3(pos_x + length, pos_y, pos_z + width);    // v3 base BR
		// Same per-face 6-index convention as the gable above. Triangle
		// faces pad with a degenerate triangle so the stamping math stays
		// uniform across the engine.
		if (ridgeAlongX) {
			// Ridge runs parallel to X at z = z + width/2; inset from front/back.
			boxCoordinates[4].boxPos = vec3(pos_x + inset,           pos_y + height, pos_z + width * 0.5f);
			boxCoordinates[5].boxPos = vec3(pos_x + length - inset,  pos_y + height, pos_z + width * 0.5f);
			faces = {
				{1, 0, 2, 2, 3, 1},                  // bottom (quad)
				{0, 1, 5, 5, 4, 0},                  // eaveFront (-Z, trapezoid)
				{3, 2, 4, 4, 5, 3},                  // eaveBack  (+Z, trapezoid)
				{0, 4, 2, 2, 2, 2},                  // hipLeft   (-X, triangle padded)
				{1, 3, 5, 5, 5, 5},                  // hipRight  (+X, triangle padded)
			};
		} else {
			// Ridge runs parallel to Z at x = x + length/2; inset from left/right.
			boxCoordinates[4].boxPos = vec3(pos_x + length * 0.5f, pos_y + height, pos_z + inset);
			boxCoordinates[5].boxPos = vec3(pos_x + length * 0.5f, pos_y + height, pos_z + width - inset);
			faces = {
				{1, 0, 2, 2, 3, 1},                  // bottom (quad)
				{0, 4, 1, 1, 1, 1},                  // eaveFront (-Z, triangle padded)
				{3, 5, 2, 2, 2, 2},                  // eaveBack  (+Z, triangle padded)
				{0, 2, 5, 5, 4, 0},                  // hipLeft   (-X, trapezoid)
				{3, 1, 4, 4, 5, 3},                  // hipRight  (+X, trapezoid)
			};
		}
	}
	else {
		// Standard box: 8 corners, 6 faces. This is the original code.
		std::vector<vec3> colorVecs = {
			vec3(0, 0 ,1), vec3(0, 1 ,0),
			vec3(0, 1 ,1), vec3(1, 0 ,0),
			vec3(1, 0 ,1), vec3(1, 1 ,0),
			vec3(1, 1, 1), vec3(0, 0, 0)
		};
		float i, j, h; int x = 0;
		for (h = 0; h <= height; h += height) {
			for (j = 0; j <= width; j += width) {
				for (i = 0; i <= length; i += length) {
					coordinate.boxPos  = vec3(pos_x + i, pos_y + h, pos_z + j);
					coordinate.boxNorm = colorVecs[x];
					boxCoordinates.push_back(coordinate);
					x++;
				}
			}
		}
		std::vector<int> bi = {
			1,0,2, 2,3,1,    // bottom
			6,7,3, 3,2,6,    // back
			7,5,1, 1,3,7,    // right
			5,4,0, 0,1,5,    // front
			4,6,2, 2,0,4,    // left
			7,6,4, 4,5,7,    // top
		};
		boxIndices = bi;
		for (size_t k = 0; k < bi.size(); k += 6) {
			vector<int> temp(bi.begin() + k, bi.begin() + k + 6);
			faces.push_back(temp);
		}
	}

	// Flatten faces into boxIndices for the gable / hip paths. The cube
	// path already filled boxIndices directly. updateBlockData rebuilds
	// the per-block face groups from boxIndices, walking it in 6-index
	// strides, so for the merge path to see the right faces, boxIndices
	// must equal `faces` flattened in face order.
	if (boxIndices.empty()) {
		for (const auto& f : faces) {
			boxIndices.insert(boxIndices.end(), f.begin(), f.end());
		}
	}

	setFaceNames();

	if (faceNamesLock) {
		cout << "\nFace Names (" << (type.empty() ? "box" : type) << "):" << endl;
		for (size_t i = 0; i < faceNames.size(); i++) cout << faceNames[i] << endl;
	}

	seedTexCoordsAndIndices(faces, boxCoordinates, texCoords, texIndices);

	// Set bounding box
	setBoundingBox(boxCoordinates);
}

// Used in:
// 1. merge
BuildingBlock::BuildingBlock(string name, vector<vector<int>> faces, vector<int> boxIndices, vector<boxStruct> boxCoordinates, std::vector<boxStruct> texCoords, vector<int> texIndices) {
	this->name = name;
	this->boxCoordinates = boxCoordinates;
	this->boxIndices = boxIndices;
	this->faces = faces;
	this->texCoords = texCoords;
	this->texIndices = texIndices;

	// Assign each face a name:
	setFaceNames();

	// Set bounding box
	setBoundingBox(boxCoordinates);
}

void BuildingBlock::setFaceNames() {
	faceNames.clear();
	// Order of face names MUST match the order faces[] was emitted in the
	// constructor. Each primitive declares its own naming.
	if (type == "gable") {
		faceNames.push_back("bottom");
		faceNames.push_back("slopeLeft");
		faceNames.push_back("slopeRight");
		faceNames.push_back("gableFront");
		faceNames.push_back("gableBack");
	} else if (type == "hip") {
		faceNames.push_back("bottom");
		faceNames.push_back("eaveFront");
		faceNames.push_back("eaveBack");
		faceNames.push_back("hipLeft");
		faceNames.push_back("hipRight");
	} else {
		// Cube. Preserves the original (long-standing) name ordering.
		// NOTE: the actual geometry order in boxIndices is bottom / back /
		// right / front / left / top, so what scripts call "front" is the
		// face at +Z and "back" is at -Z, so front/back are swapped relative
		// to the geometric labels. Existing scripts (default.txt etc) treat
		// front and back symmetrically, so the swap is invisible. Don't
		// "fix" the naming without auditing every demo script.
		faceNames.push_back("bottom"); // EX: buildingFaceNames[0] = OBJ1bottom
		faceNames.push_back("front");
		faceNames.push_back("right");
		faceNames.push_back("back");
		faceNames.push_back("left");
		faceNames.push_back("top");
	}
	// Mirror into the lookup map. Reserved generously since by end of load
	// each split-fully block holds ~9k unique face names.
	faceNameIndex.clear();
	faceNameIndex.reserve(16);
	for (int i = 0; i < (int)faceNames.size(); ++i) {
		faceNameIndex[faceNames[i]] = i;
	}
}

void BuildingBlock::setBoundingBox(vector<boxStruct> boxCoordinates) {
	xmax = 0.0;
	xmin = 0.0;
	ymax = 0.0;
	ymin = 0.0;
	zmax = 0.0;
	zmin = 0.0;

	// Iterate over all box coordinates and store the max/min of each axis
	for (int i = 0; i < boxCoordinates.size(); i++) {
		// Set X bounds
		if (xmax < boxCoordinates[i].boxPos.x) {
			xmax = boxCoordinates[i].boxPos.x;
		}
		if (xmin > boxCoordinates[i].boxPos.x) {
			xmin = boxCoordinates[i].boxPos.x;
		}
		// Set Y bounds
		if (ymax < boxCoordinates[i].boxPos.y) {
			ymax = boxCoordinates[i].boxPos.y;
		}
		if (ymin > boxCoordinates[i].boxPos.y) {
			ymin = boxCoordinates[i].boxPos.y;
		}
		// Set Z bounds
		if (zmax < boxCoordinates[i].boxPos.z) {
			zmax = boxCoordinates[i].boxPos.z;
		}
		if (zmin > boxCoordinates[i].boxPos.z) {
			zmin = boxCoordinates[i].boxPos.z;
		}
	} // end i

	if (boundingBoxLock) {
		cout << "\nBlock Bounds------------" << endl;
		cout << "xmax = " << xmax << ", ";
		cout << "xmin = " << xmin << endl;
		cout << "ymax = " << ymax << ", ";
		cout << "ymin = " << ymin << endl;
		cout << "zmax = " << zmax << ", ";
		cout << "zmin = " << zmin << endl;
		cout << "------------------------" << endl;
	}

}



