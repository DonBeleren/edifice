// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

#include "BuildingBlock.h"

// Plain-data snapshot of Building's CPU-side state. Captured at each
// top-level statement boundary by Interpreter, used to roll back to before
// an edit and replay only the changed portion of the script.
//
// Owns each BuildingBlock by value (deep copy via the default copy
// constructor) so the original blockList can be deleted/replaced without
// affecting snapshots. The blockList and groupBlocks vectors hold POINTERS
// in Building, and groupBlocks aliases pointers that also live in
// blockList. We preserve that aliasing on restore by storing each as an
// index into the snapshot's `blocks` vector instead of a raw pointer.
struct BuildingSnapshot {
	std::vector<BuildingBlock> blocks;            // unique deep copies
	std::vector<int> blockListMap;                // size = original blockList; values index into blocks
	std::vector<int> groupBlockMap;               // size = original groupBlocks; values index into blocks

	std::vector<std::string> groupNames;
	std::vector<std::vector<std::string>> groupMembers;
	std::vector<std::vector<int>> groupMemberFaceCount;
	std::vector<std::string> blockNames;

	float xmin = 0.0f, xmax = 0.0f;
	float ymin = 0.0f, ymax = 0.0f;
	float zmin = 0.0f, zmax = 0.0f;
};
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "gl_core_3_3.h"
#include <vector>
#include <iterator>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <iostream>
#include <cmath>
#include <ctime>
#include <random>
#include <Utility.h>

using namespace std;

class Building
{
public:
	Building();
	~Building() {}

	GLuint vaoFace; //vao is the coordinates
	GLuint vaoOutline;
	GLuint eboFace; //ebo refers to indice
	GLuint eboOutline;
	GLuint vbuf; //buffer
	vec3 buildingColor;
	vec3 buildingColorOutline;

	// List of all building blocks in building
	vector<BuildingBlock*> blockList;

	// Building's bounding box values
	float xmax, xmin, ymax, ymin, zmax, zmin;


	// Reset all CPU and GPU state so the next load starts from scratch.
	// Frees blockList contents (deduped against groupBlocks pointer aliasing),
	// clears every parallel array, and releases the VAO/VBO/EBO. Caller must
	// have made the GL context current before calling. clear() invokes
	// glDelete* on the handles.
	void clear();

	// Capture the current CPU state for later rollback. Excludes GL handles
	// (those get rebuilt by makeVertexArrayObj after restore). Each block is
	// deep-copied by value into the snapshot, so the live blockList can be
	// freely mutated or freed afterwards without affecting the snapshot.
	BuildingSnapshot snapshot() const;

	// Replace the current state with the given snapshot. Frees the existing
	// blockList contents (deduped) and GL handles, then re-allocates
	// BuildingBlocks from the snapshot's `blocks` vector and rebuilds
	// blockList / groupBlocks using the index maps so pointer aliases are
	// preserved. Caller must have made the GL context current.
	void restore(const BuildingSnapshot& s);

	void createBox(string name, string type, float pos_x, float pos_z, float pos_y, float length, float width, float height);

	// Optional callback for the GPU upload step. Fires after each ~512 KB
	// chunk of glBufferSubData with (bytes_uploaded_so_far, total_bytes).
	// Pass {} to skip progress reporting (default behavior, single upload).
	using GpuProgressFn = std::function<void(size_t doneBytes, size_t totalBytes)>;
	void makeVertexArrayObj(GpuProgressFn progress = {});

	void makeGround();

	////////////////////////
	// MERGE FUNCTIONALITY

	// Counter for how many vertices overlap per adjacencySearch.
	// Resets every adjacencySearch.
	int overlapCount = 0;
	vector<int> block1OverlappingFaces;
	vector<int> block2OverlappingFaces;

	void merge(string name, string obj1, string obj2);
	void coplanarSearch(BuildingBlock * block1, BuildingBlock * block2, string name);
	void adjacencySearch(BuildingBlock * block1, BuildingBlock * block2, vector<int> face1, vector<int> face2, string name, string axis, int face1Index, int face2Index);
	void axisX(BuildingBlock * block1, BuildingBlock * block2, vector<int> face1, vector<int> face2, int i, int j);
	void axisY(BuildingBlock * block1, BuildingBlock * block2, vector<int> face1, vector<int> face2, int i, int j);
	void axisZ(BuildingBlock * block1, BuildingBlock * block2, vector<int> face1, vector<int> face2, int i, int j);
	void getMergedBoundingBox(vector<boxStruct> mergedBoxCoordinates);
	vector<vector<int>> restructureFaces(vector<vector<int>> faces);

	// END MERGE FUNCTIONALITY
	///////////////////////////


	////////////////////////////
	// SPLIT FUNCTIONALITY

	void blockSplit(string blockName, string axis, float percentage);			// No longer in development:
	vector<vec3> blockGetNewCoordsX(BuildingBlock * block, float offset);		//
	vector<vec3> blockGetNewCoordsY(BuildingBlock * block, float offset);		//
	vector<vec3> blockGetNewCoordsZ(BuildingBlock * block, float offset);		//
	void multiBlockSplit(BuildingBlock * block, string axis, int numOfSplits);	//

	void surfaceSplit(string faceName1, string faceName2, string blockName, string faceName, string axis, float percentage);
	void surfaceSplit(string faceName1, string faceName2, string groupName, string blockName, string faceName, string axis, float percentage);
	void surfaceGetNewCoordsX(BuildingBlock * block, float offset, int faceIndex);
	void surfaceGetNewCoordsY(BuildingBlock * block, float offset, int faceIndex);
	void surfaceGetNewCoordsZ(BuildingBlock * block, float offset, int faceIndex);

	// END SPLIT FUNCTIONALITY
	////////////////////////////

	////////////////////////////
	// MAKE GROUP FUNCTIONALITY

	// List of groups by name
	vector<string> groupNames;		// NOTE: Retrieve the index from here to access the vectors below:
	vector<BuildingBlock*> groupBlocks; // Each group made has a vector<BuildingBlock*> holding all render data about that group.
	vector<vector<string>> groupMembers; 	// Each group made has a vector<string> holding all members.
	vector<vector<int>> groupMemberFaceCount;
	
	// Not parallel
	vector<string> blockNames; // This can be changed to a vector<vector<string>> if necessary

	/*
	groupNames and groupMembers are parralel.
	groupNames[i=0] names of groups - returns string
	groupMembers[i] collection of members - returns vector<string>
	groupMembers[i][j] Specific Member of groupMembers[i] - returns string
	groupBlocks[i] render data for group - returns BuildingBlock*
	
	groupNames[0] --> "tower"
	groupNames[1] --> "factory"
	groupMembers[0][0] --> "ground"
	groupMembers[0] --> vector<string> towerMembers
	groupBlocks[0] --> BuildingBlock* towerRenderData
	groupBlocks[0][0] --> Does not exist
	groupBlocks[1] --> BuildingBlock* factoryRenderData
	*/

	void makeGroup(string groupName);
	void groupInsert(string groupName, string blockName);
	int getGroupIndex(string groupName);
	void updateBlockData(string blockName, BuildingBlock* groupData);


	// END MAKE GROUP FUNCTIONALITY
	////////////////////////////

	////////////////////////////
	// MISC UTILITIES

	// Apply a texture (looked up by name in the global TextureMapping)
	// to a single face of a block within a group. Sets boxStruct::boxMaterial
	// to the texture's array layer index for all 6 vertices of the face;
	// rendering picks it up in the next paintGL. Names not in the registry
	// silently no-op.
	void setTexture(string groupName, string blockName, string faceName, string textureName);

	BuildingBlock* getBuildingBlock(string blockName);
	int getFaceIndex(int groupIndex, string blockName, string faceName);
	int getFaceIndex(BuildingBlock* block, string faceName);
	int getFaceIndex(BuildingBlock* block, string faceName, int startingIndex);
	void setColor(string groupBlock, string blockName, string faceName, float r, float g, float b);
	void Building::colorGroup(string groupName, string faceName, float r, float g, float b);
	void setName(string newFaceName, string blockName, string faceName);
	void setBoundingBox(BuildingBlock * block1, BuildingBlock * block2);
	void setBoundingBox(vector<boxStruct> boxCoordinates);

	// BuildingBlock data log:
	void printCoords(vector<boxStruct> boxCoordinates);
	void printIndices(vector<int> boxIndices);
	void printFaceNames(vector<string> faceNames);

	// END MISC UTILITIES
	///////////////////////////

protected:
	void release(GLuint vao, GLuint vbuf);		//Release OpenGL resources

	// Bounding box
	glm::vec3 minBB1;
	glm::vec3 maxBB1;


	//std::unique_ptr<ReaderBox> box_mesh;
};



