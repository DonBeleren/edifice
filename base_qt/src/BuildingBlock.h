// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "gl_core_3_3.h"
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <iostream>
#include <cstdlib> //not needed?
#include <cstdio> //not needed?
#include <array> //not needed?
#include <cmath>
#include <ctime>
#include <random>
#include <Utility.h>

using namespace std;
using namespace glm;

class BuildingBlock {

public:
	// Names assigned to each face in string format
	// Index represents faceIndex
	vector<string> faceNames;

	// Inverse index of faceNames: name -> position in faceNames (and the
	// parallel arrays faces[i], texCoords[6*i+j], texIndices[…]). Maintained
	// incrementally by Building::surfaceSplit / setName / updateBlockData so
	// getFaceIndex() can lookup by name in O(1) instead of scanning. If you
	// add a new mutation site for faceNames, update this map there too.
	std::unordered_map<std::string, int> faceNameIndex;

	// Scope/Boundary Box
	float xmax, xmin, ymax, ymin, zmax, zmin;
	
	string name;

	// Primitive type. "" or "box" for the original 6-face cube, "gable" for
	// the 5-face pitched roof (ridge along Z), "hip" for the 5-face hip roof
	// (ridge along the longer footprint axis). setFaceNames branches on this.
	string type;

	// Object Data Structures
	vector<vector<int>> faces;
	vector<int> boxIndices;
	struct boxStruct coordinate;
	std::vector<boxStruct> boxCoordinates;
	std::vector<boxStruct> texCoords;
	vector<int> texIndices;

	BuildingBlock(string name, string type, float pos_x, float pos_z, float pos_y, float length, float width, float height);
	// Constructor exclusively for creating merged objects:
	BuildingBlock(string name, vector<vector<int>> faces, vector<int> boxIndices, vector<boxStruct> boxCoordinates, std::vector<boxStruct> texCoords, vector<int> texIndices);
	BuildingBlock();
	~BuildingBlock() {};

	void setFaceNames();
	void setBoundingBox(vector<boxStruct> boxCoordinates);

};

