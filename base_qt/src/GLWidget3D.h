// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

#include "gl_core_3_3.h"
#include <QOpenGLWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QPushButton>
#include <QVector3D>
#include <functional>
#include <vector>
#include <glm/gtc/type_ptr.hpp>

#include <QElapsedTimer>
#include <QTimer>
#include <set>

#include "Camera.h"
#include "Building.hpp"
#include "TextureMapping.h"

#include "parser.h"

// Forward decl so we don't have to pull in Interpreter.h (which transitively
// drags in Ast.h + Building.hpp). The unique_ptr destructor lives in
// GLWidget3D.cpp where the full type is available.
namespace edifice { class Interpreter; }

using namespace std;

extern Building* bldg;
extern Camera* camera;

class GLWidget3D : public QOpenGLWidget
{
public:
	GLWidget3D();
	~GLWidget3D();

	// Optional callback invoked by the interpreter every ~500 Building::* ops.
	// Caller passes a lambda that updates the loading panel's progress bar.
	// The callback runs on the UI thread (synchronously, mid-load) and must
	// only do work that's safe without an event loop (e.g. setValue + repaint).
	using ProgressFn = std::function<void(int done, int total)>;

	// Result of a parse + interpret. If parseFailed is true, parseLine /
	// parseMsg describe the syntax error at parse time. If interpretFailed
	// is true, parsing succeeded but the interpreter hit a runtime error
	// (already logged to stderr today). Both false = success.
	struct LoadResult {
		bool parseFailed = false;
		bool interpretFailed = false;
		int  parseLine = 0;
		QString parseMsg;
	};

	// Loads from the given file path. Used by Default and Import. Each
	// call resets the interpreter (no incremental rollback) and treats
	// the new program as a fresh start.
	LoadResult connectParserFromFile(const QString& path, ProgressFn progress = {});

	// Loads from an in-memory string. Same semantics as
	// connectParserFromFile: full reset, no diffing against the previous
	// program. Used for the initial render when the editor opens.
	LoadResult connectParserFromString(const QString& source, ProgressFn progress = {});

	// Incremental variant: parses `source`, AST-diffs against the
	// interpreter's previously-run program, and replays only the changed
	// suffix on top of a snapshot rolled back to before the earliest
	// changed top-level statement. Falls back to a full run if there's no
	// previous program. Used by the editor's live-edit triggers
	// (debounced textChanged, dwell timer, line-change, Enter).
	LoadResult connectParserIncremental(const QString& source, ProgressFn progress = {});

	// Force the next connectParser* call to be a full run (no incremental
	// rollback). Used after Building::clear() since the interpreter's
	// checkpoints are no longer valid against the cleared state.
	void resetInterpreterState();

	void keyReleaseEvent(QKeyEvent *e) override;
	// WASD pan handled here (not on release) so holding a key fires
	// repeated keyPressEvents at the OS auto-repeat rate. Feels continuous
	// instead of single-step-on-release.
	void keyPressEvent(QKeyEvent *e) override;

	//shaders
	GLuint buildingShader0; //for 3D building
	//GLuint buildingShader1; //for 3D building
	GLuint uniXform;	//3D building
	GLuint uniDepth;
	GLuint uniBuildingOutline;
	GLuint uniBuildingColor;
	GLuint texUnitLocation;
	GLuint textureCounter;
	GLuint uniColorMode; //y
	GLuint uniTexMode; //y
	GLuint texDemo; //y


	

protected:
	void initializeGL();
	void resizeGL(int width, int height);
	void paintGL();
	void resizeEvent(QResizeEvent *e) override;
	void mousePressEvent(QMouseEvent *e) override ;
	void mouseMoveEvent(QMouseEvent *e) override;
	void mouseReleaseEvent(QMouseEvent *e) override;

	void wheelEvent(QWheelEvent *e) override;

	//void drawOutline(int route); //draw outline function

		

private:
	// Persistent interpreter, kept across loads so its m_checkpoints and
	// m_lastProgram stay valid for incremental diffs. Allocated lazily on
	// first use (after bldg has been initialized in initializeGL). The
	// destructor lives in the .cpp file where the full Interpreter type
	// is in scope.
	std::unique_ptr<edifice::Interpreter> m_interpreter;
	void ensureInterpreter();

	//unsigned int boxVAO;
	//unsigned int boxVBO;

	// Bounding box
	glm::vec3 minBB;
	glm::vec3 maxBB;

	//this affects the translation
	float dx;
	float dy;
	float dz;

	// Auto-orbit timer. Runs at ~60 Hz while the right mouse button is
	// held, bumping camera->yaw_deg each tick to spin the camera around
	// the focus point. Rotation rate is integrated against real elapsed
	// time (m_orbitClock) so the visible speed stays constant even when
	// paintGL is slow and ticks come in late. Started in mousePressEvent
	// on right-button, stopped in mouseReleaseEvent.
	QTimer*        m_autoOrbitTimer = nullptr;
	QElapsedTimer  m_orbitClock;

	// WASD pan. Tracked as a set of currently-held keys plus a 60 Hz
	// timer that applies fluid per-tick movement. Replaces the OS
	// keyboard auto-repeat path, which has a ~500 ms initial delay and
	// fires at only ~30 Hz, so WASD felt like big jumps. With the timer
	// we get smooth motion that starts immediately on press and
	// stops cleanly on release.
	std::set<int> m_panKeys;
	QTimer*       m_panTimer = nullptr;

};

