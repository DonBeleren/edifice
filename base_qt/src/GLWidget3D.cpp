// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include <iostream>
#include <string>    //d
#include <fstream>   //d
#include <sstream>   //d
#include <array>
#include <cfloat>
#include <cmath>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>
#include "GLWidget3D.h"
#include "util.hpp"
#include "MainWindow.h"
#include "stb_image.h"
#include "BuildingBlock.h"

Building* bldg;
Camera* camera;
TextureMapping* texture;

GLWidget3D::GLWidget3D() : QOpenGLWidget(nullptr) {

	buildingShader0 = 0;
	uniXform = 0;
	uniColorMode = false; //y
	uniTexMode = false;//y

	//building
	dx = 0.0;	//translation features
	dy = 0.0;
	dz = 0.0;

	// Auto-orbit timer. Fires at ~60 Hz while the right mouse button is
	// held. Each tick bumps camera->yaw_deg by a fixed delta and triggers
	// a redraw, so the camera spins continuously around the focus point.
	// Same effect as holding a left-drag with constant horizontal motion,
	// hands-free.
	m_autoOrbitTimer = new QTimer(this);
	m_autoOrbitTimer->setInterval(16);   // ~60 fps target
	connect(m_autoOrbitTimer, &QTimer::timeout, this, [this]() {
		if (!camera) return;
		// Integrate against real elapsed time so a slow tick (e.g. when
		// paintGL is heavy) doesn't shorten that frame's rotation. Speed
		// stays a constant deg/sec regardless of actual tick spacing.
		constexpr float DEG_PER_SEC = 37.5f;   // full orbit ~9.6 sec
		const qint64 elapsedMs = m_orbitClock.restart();
		// Clamp the delta in case the clock paused (window minimized,
		// debugger break, etc.) so we don't snap-rotate on resume.
		float dt = qBound<qint64>(0, elapsedMs, 100) / 1000.0f;
		camera->yaw_deg -= DEG_PER_SEC * dt;
		update();
	});

	// WASD pan timer. Runs at 60 Hz while any of W/A/S/D is held. Each
	// tick consults m_panKeys and applies a per-key step proportional to
	// camera distance, so panning feels consistent at any zoom level.
	// Stopped in keyReleaseEvent when the held set goes empty.
	m_panTimer = new QTimer(this);
	m_panTimer->setInterval(16);
	connect(m_panTimer, &QTimer::timeout, this, [this]() {
		if (!camera || m_panKeys.empty()) return;
		// 0.015 * distance per tick at 60 Hz works out to ~0.9 * distance
		// per second. Enough to traverse a typical building width in
		// ~1.5 sec at the default framing. Floor at 0.5 so close-up
		// panning still moves.
		float step = camera->distance * 0.015f;
		if (step < 0.5f) step = 0.5f;
		if (m_panKeys.count(Qt::Key_W)) camera->panUp(step);
		if (m_panKeys.count(Qt::Key_S)) camera->panUp(-step);
		if (m_panKeys.count(Qt::Key_A)) camera->panRight(-step);
		if (m_panKeys.count(Qt::Key_D)) camera->panRight(step);
		update();
	});
}

GLWidget3D::~GLWidget3D() {
	if (buildingShader0) { glDeleteProgram(buildingShader0); buildingShader0 = 0; }
}

/**
 * This event handler is called when the mouse press events occur.
 */
void GLWidget3D::mousePressEvent(QMouseEvent *e)
{
	camera->mouseDown(e->x(), e->y());
	if (e->button() == Qt::RightButton && m_autoOrbitTimer) {
		// Reset the orbit clock so the first tick after start sees a
		// near-zero dt instead of however long ago the previous orbit
		// session ended.
		m_orbitClock.start();
		m_autoOrbitTimer->start();
	}
}

/**
 * This event handler is called when the mouse release events occur.
 */
void GLWidget3D::mouseReleaseEvent(QMouseEvent *e)
{
	camera->mouseUp();
	if (e->button() == Qt::RightButton && m_autoOrbitTimer) {
		m_autoOrbitTimer->stop();
	}
	update();
}

void GLWidget3D::wheelEvent(QWheelEvent *e)
{
	// Scale the zoom step with current distance so the wheel feel stays
	// consistent at any zoom level.
	float step = camera->distance * 0.05f;
	if (step < 1.0f) step = 1.0f;
	if (e->angleDelta().y() > 0) {
		camera->distance -= step;
	}
	else if (e->angleDelta().y() < 0) {
		camera->distance += step;
	}
	if (camera->distance < 5.0f) camera->distance = 5.0f;
	update();
}

void GLWidget3D::keyPressEvent(QKeyEvent *e)
{
	// WASD pans the camera target on the screen-aligned plane. Tracked
	// as a held-keys set + a 60 Hz pan timer so motion feels fluid (no
	// ~500 ms OS auto-repeat delay, no chunky 30 Hz step rate). Auto-
	// repeat presses are ignored. The key is already in m_panKeys and
	// the timer is already running, so there's nothing to do.
	if (e->isAutoRepeat()) {
		QOpenGLWidget::keyPressEvent(e);
		return;
	}
	const int k = e->key();
	if (k == Qt::Key_W || k == Qt::Key_A || k == Qt::Key_S || k == Qt::Key_D) {
		m_panKeys.insert(k);
		if (m_panTimer && !m_panTimer->isActive()) m_panTimer->start();
		return;
	}
	QOpenGLWidget::keyPressEvent(e);
}

void GLWidget3D::keyReleaseEvent(QKeyEvent *e)
{
	// Filter out auto-repeat releases. The OS sends a phantom release/
	// press pair on every repeat, which would chew the key out of
	// m_panKeys mid-hold and stutter the motion.
	if (e->isAutoRepeat()) {
		QOpenGLWidget::keyReleaseEvent(e);
		return;
	}
	const int k = e->key();
	if (k == Qt::Key_W || k == Qt::Key_A || k == Qt::Key_S || k == Qt::Key_D) {
		m_panKeys.erase(k);
		if (m_panKeys.empty() && m_panTimer) m_panTimer->stop();
		return;
	}
	QOpenGLWidget::keyReleaseEvent(e);
}

void GLWidget3D::mouseMoveEvent(QMouseEvent *e)
{
	// Left drag = manual rotate. Right drag is reserved for the
	// hands-free auto-orbit (driven by m_autoOrbitTimer while held, so
	// pointer motion is irrelevant). Wheel is the dedicated zoom path.
	if (e->buttons() & Qt::LeftButton) {
		camera->rotate(e->x(), e->y());
	}
	update();
}


/**
 * This function is called once before the first call to paintGL() or resizeGL().
 */
void GLWidget3D::initializeGL() {
	// Allocate the global TextureMapping before invoking it. Previously the
	// call worked by accident: initializationGLStuff didn't touch `this`,
	// so a null `texture` pointer didn't fault. Now that the function
	// records itself as TextureMapping::s_instance and stores per-instance
	// state (texture array, name-to-layer map), we need a real instance.
	if (!texture) texture = new TextureMapping();

	buildingShader0 = texture->initializationGLStuff(buildingShader0, uniXform);
	bldg = new Building();
	camera = new Camera();
}

/**
 * This function is called whenever the widget has been resized.
 */
void GLWidget3D::resizeGL(int width, int height)
{
	 
	height = height?height:1;

	camera->setWindowSize(width, height);
	//camera.setWindowSize(300, 300); //this doesnt make a difference

	//glViewport(0, 0, (GLint)300, (GLint)300);
	glViewport( 0, 0, (GLint)width, (GLint)height );
}

/**
 * This function is called whenever the widget needs to be painted.
 */
void GLWidget3D::paintGL()
{
	//texture->textureMain(buildingShader0, texUnitLocation, textureCounter);
	float w = width();
	float h = height();
	texture->paintGLStuff(w, h, buildingShader0, uniXform, uniTexMode, uniColorMode, texDemo, texUnitLocation, textureCounter);
}

void GLWidget3D::resizeEvent(QResizeEvent *e)
{
	QOpenGLWidget::resizeEvent(e);
}

// Externals owned by the parser/lexer.
extern int yyparse();
extern int yylineno;
namespace edifice { struct BlockStmt; }
extern std::unique_ptr<edifice::BlockStmt> g_program;

// Flex's in-memory buffer API. yy_scan_string sets yyin to a string-backed
// buffer; yy_delete_buffer frees it after yyparse() returns. yyrestart
// re-initializes the lexer's buffer to read from the given FILE*. Needed
// after a yy_delete_buffer to avoid leaving YY_CURRENT_BUFFER dangling
// when the next yyparse() expects to read from yyin (i.e., switching from
// editor mode back to a file load). Flex generates these as C++-linkage
// symbols (since lexer.cpp compiles as C++), so we declare them with
// default C++ linkage, no extern "C".
typedef struct yy_buffer_state* YY_BUFFER_STATE;
YY_BUFFER_STATE yy_scan_string(const char* str);
void yy_delete_buffer(YY_BUFFER_STATE buffer);
void yyrestart(FILE* input_file);

#include "Interpreter.h"
#include "ParseError.h"

// Definitions previously lived in src/WallMesh.cpp (now removed). The
// parser declares `extern void yyerror(const char* s)` and references
// `edifice::g_parseError` via ParseError.h. Both need exactly one
// definition somewhere in the link, and this file is the natural home
// since it also wires up yyparse and lexer state.
namespace edifice { ParseError g_parseError; }
void yyerror(const char* s) {
	edifice::g_parseError.hadError = true;
	edifice::g_parseError.line = yylineno;
	edifice::g_parseError.msg  = (s ? s : "");
	std::cerr << "script:" << yylineno << ": parse error: " << (s ? s : "") << std::endl;
}

// (no anonymous namespace. Interpreter usage moved into member methods so
// it can persist across calls.)

void GLWidget3D::ensureInterpreter() {
	// Lazy: initializeGL allocates `bldg`, so we can't construct the
	// Interpreter at GLWidget3D construction time. First connectParser*
	// call after initializeGL creates it.
	if (!m_interpreter) {
		m_interpreter.reset(new edifice::Interpreter(bldg));
	}
}

void GLWidget3D::resetInterpreterState() {
	// Drop the interpreter so the next ensureInterpreter() makes a fresh
	// one. Used after Building::clear(). Its checkpoints reference a
	// state that no longer exists, so they can't be restored from anyway.
	m_interpreter.reset();
}

// Helper: runs the interpreter via run() (full reset, no incremental)
// against the AST sitting in g_program. Used by the file/string variants
// when the caller has signaled that incremental rollback isn't appropriate
// (e.g. after a Building::clear()).
static GLWidget3D::LoadResult runFullOnPersistedInterpreter(
		edifice::Interpreter& interp,
		GLWidget3D::ProgressFn progress) {
	GLWidget3D::LoadResult r;
	std::cout << "[parse] ok, AST built. running interpreter..." << std::endl;
	if (progress) interp.setProgressCallback(std::move(progress));
	if (!interp.run(std::move(g_program))) {
		std::cout << "[interpret] FAILED" << std::endl;
		r.interpretFailed = true;
	} else {
		std::cout << "[interpret] ok" << std::endl;
	}
	return r;
}

GLWidget3D::LoadResult GLWidget3D::connectParserFromFile(const QString& path, ProgressFn progress) {
	LoadResult r;
	const QByteArray pathBytes = path.toUtf8();
	FILE* fp = fopen(pathBytes.constData(), "r");
	if (!fp) {
		std::cout << "file could not open: " << pathBytes.constData() << std::endl;
		r.parseFailed = true;
		r.parseMsg = QStringLiteral("could not open file");
		return r;
	}
	extern FILE* yyin;
	yyin = fp;
	// Re-establish the lexer's buffer for this file. Without this, a
	// previous yy_scan_string + yy_delete_buffer cycle (used by the
	// editor's incremental flow) would have left YY_CURRENT_BUFFER
	// dangling, and yyparse() would fault dereferencing it. yyrestart
	// also sets yyin internally, but we set it above for clarity.
	yyrestart(fp);
	yylineno = 1;
	g_program.reset();
	edifice::g_parseError = {};
	std::cout << "[parse] starting (file=" << pathBytes.constData() << ")..." << std::endl;
	int rc = yyparse();
	fclose(fp);
	if (rc != 0 || !g_program) {
		std::cout << "[parse] FAILED (rc=" << rc << ")" << std::endl;
		r.parseFailed = true;
		r.parseLine = edifice::g_parseError.line;
		r.parseMsg = QString::fromStdString(edifice::g_parseError.msg);
		if (r.parseMsg.isEmpty()) r.parseMsg = QStringLiteral("parse error");
		return r;
	}
	// File loads are full resets. The caller has cleared Building, so the
	// old interpreter checkpoints would point at freed state. Drop them.
	resetInterpreterState();
	ensureInterpreter();
	return runFullOnPersistedInterpreter(*m_interpreter, std::move(progress));
}

GLWidget3D::LoadResult GLWidget3D::connectParserFromString(const QString& source, ProgressFn progress) {
	LoadResult r;
	const QByteArray bytes = source.toUtf8();
	yylineno = 1;
	g_program.reset();
	edifice::g_parseError = {};
	std::cout << "[parse] starting (in-memory, " << bytes.size() << " bytes)..." << std::endl;
	YY_BUFFER_STATE buf = yy_scan_string(bytes.constData());
	int rc = yyparse();
	yy_delete_buffer(buf);
	if (rc != 0 || !g_program) {
		std::cout << "[parse] FAILED (rc=" << rc << ")" << std::endl;
		r.parseFailed = true;
		r.parseLine = edifice::g_parseError.line;
		r.parseMsg = QString::fromStdString(edifice::g_parseError.msg);
		if (r.parseMsg.isEmpty()) r.parseMsg = QStringLiteral("parse error");
		return r;
	}
	// String loads from the editor's initial open are also full resets.
	resetInterpreterState();
	ensureInterpreter();
	return runFullOnPersistedInterpreter(*m_interpreter, std::move(progress));
}

GLWidget3D::LoadResult GLWidget3D::connectParserIncremental(const QString& source, ProgressFn progress) {
	LoadResult r;
	const QByteArray bytes = source.toUtf8();
	yylineno = 1;
	g_program.reset();
	edifice::g_parseError = {};
	std::cout << "[parse incremental] starting (in-memory, " << bytes.size() << " bytes)..." << std::endl;
	YY_BUFFER_STATE buf = yy_scan_string(bytes.constData());
	int rc = yyparse();
	yy_delete_buffer(buf);
	if (rc != 0 || !g_program) {
		std::cout << "[parse incremental] FAILED (rc=" << rc << ")" << std::endl;
		r.parseFailed = true;
		r.parseLine = edifice::g_parseError.line;
		r.parseMsg = QString::fromStdString(edifice::g_parseError.msg);
		if (r.parseMsg.isEmpty()) r.parseMsg = QStringLiteral("parse error");
		return r;
	}
	ensureInterpreter();
	if (progress) m_interpreter->setProgressCallback(std::move(progress));
	std::cout << "[parse incremental] ok, running runOrPartial..." << std::endl;
	if (!m_interpreter->runOrPartial(std::move(g_program))) {
		std::cout << "[interpret incremental] FAILED" << std::endl;
		r.interpretFailed = true;
	} else {
		std::cout << "[interpret incremental] ok" << std::endl;
	}
	return r;
}

