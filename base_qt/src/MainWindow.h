// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <ui_MainWindow.h>
#include <QAction>
#include <QDockWidget>
#include <QKeyEvent>
#include <QLabel>
#include <QFrame>
#include <QProgressBar>
#include <QResizeEvent>
#include <QTimer>
#include "GLWidget3D.h"

class CodeEditor;


class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(QWidget *parent = 0, Qt::WindowFlags flags = 0);
	QStringList values;

public slots:
	// GL-overlay button slots. Three persistent buttons at top-left of the
	// viewport that switch source. Blank Editor opens the editor with the
	// floor-only starter script (editor_starter.txt). Import opens a file
	// dialog rooted at assets/scripts/. The Editor button (current scene
	// view) is wired separately; its click-handler is a lambda in the
	// constructor.
	void onBlankEditor();
	void onImport();

	// Editor toolbar slots.
	void onEditorSaveAs();   // QFileDialog > Downloads > write editor's text to .txt
	void onEditorExportObj();// Writes the current geometry as a Wavefront OBJ.

public:
	// Parses + interprets `path` and renders the result. Drives the loading
	// panel through both the parse phase and the GPU upload phase. Used by
	// Default and Import, and by main.cpp on launch. Pops a syntax-error
	// dialog if parsing fails.
	void loadAndRender(const QString& path);

	// Same flow as loadAndRender but parses from an in-memory string instead
	// of a file. Used by the editor dock for the initial load, and by the
	// live-edit triggers (debounce, dwell, line-change, Enter).
	void renderFromBuffer(const QString& source);

	// Reveal the editor dock and load `path` into it as the starting
	// content. Idempotent: if the dock is already visible with the same
	// content, just brings it forward.
	void openEditorWith(const QString& path);

protected:
	void keyPressEvent(QKeyEvent* e) override;
	void keyReleaseEvent(QKeyEvent* e);
	void resizeEvent(QResizeEvent* e) override;
	// Watches the CodeEditor for Enter/Return key presses to fire an
	// immediate live-render. Doesn't consume the event; the newline still
	// gets inserted by QPlainTextEdit's normal handling.
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	Ui::MainWindowClass ui;
	//Ui::TextFinder *ui;
	GLWidget3D* glWidget;

	// Loading indicator (centered overlay panel, painted via repaint() so
	// it can update even though the parse blocks the event loop).
	QFrame*        m_loadingPanel = nullptr;
	QLabel*        m_loadingLabel = nullptr;
	QProgressBar*  m_loadingBar   = nullptr;
	QString        m_loadingBaseText;
	int            m_loadingPhase = 0;

	// Path of the most recently-loaded script (resolved/absolute). Empty
	// before any load completes, and empty during editor mode (where the
	// source is the editor buffer, not a file). Used by loadAndRender to
	// short-circuit when the user picks the same file source twice in a row.
	QString        m_currentSourcePath;

	// Editor dock. Created in the constructor, hidden by default. Opened
	// by the floating Editor overlay button, closed by user-clicking its X
	// button or by the loadAndRender flow when switching to a file-backed
	// view. Holds a CodeEditor child widget.
	QDockWidget*   m_editorDock = nullptr;
	CodeEditor*    m_editor     = nullptr;

	// Three GL-viewport overlay buttons (top-left, child of glWidget so
	// they paint on top of the GL surface). Editor hides when the dock is
	// visible; Blank Editor and Import always show. When Editor hides,
	// Blank Editor + Import slide left to fill the empty slot.
	class QPushButton* m_showEditorButton      = nullptr;
	class QPushButton* m_showBlankEditorButton = nullptr;
	class QPushButton* m_showImportButton      = nullptr;

	// Repositions Blank Editor + Import based on the editor dock's
	// visibility. Called from the dock's visibilityChanged signal.
	void layoutOverlayButtons(bool editorDockVisible);

	// Live-edit infrastructure. m_editorDebounce restarts on every
	// textChanged signal. When the user pauses for 900ms, it fires an
	// implicit render. Enter key + cursor-line-change also trigger a render
	// (via the event filter / cursorPositionChanged). m_editorStatus shows
	// the latest parse outcome inline. m_editorErrorBanner is a non-modal
	// red banner over the editor that surfaces syntax errors without
	// stealing focus or playing the OS error sound. m_lastEditorLine
	// tracks the cursor's current line so we can detect line-change
	// events (better trigger for "user is done with this line" than
	// debounce alone).
	QTimer* m_editorDebounce = nullptr;
	// Dwell timer. Fires 5 s after the user goes idle (no text or cursor
	// movement). Used to surface the syntax-error banner if the user
	// stayed on a broken line without moving away. Cancelled / restarted
	// by every textChanged + cursorPositionChanged signal.
	QTimer* m_editorDwell = nullptr;
	QLabel* m_editorStatus   = nullptr;
	QFrame* m_editorErrorBanner = nullptr;
	QLabel* m_editorErrorText   = nullptr;
	int     m_lastEditorLine = -1;
	bool    m_lastEditorRenderOK = false;

	// Live-render engine. fromExplicit = true shows the red syntax-error
	// banner on parse failure (line-change, Enter, dwell timeout). false
	// stays silent (inline status label only) so the debounced
	// auto-render doesn't pop the banner mid-line. Never drives the
	// centered loading panel. That's reserved for full file loads
	// (loadAndRender / renderFromBuffer), which call setLoading directly.
	void doEditorRender(bool fromExplicit);

	void positionLoadingLabel();
	void setLoading(bool on, const QString& text = QString());
	// Updates the loading bar mid-parse. `total` of 0 means indeterminate;
	// otherwise determinate with the label re-rendered as "X / Y ops".
	// Calls repaint() synchronously on the panel so the new state is on
	// screen before returning, even with the event loop blocked.
	void setLoadingProgress(int done, int total);
	// Same idea but for the GPU-upload phase, where the natural unit is bytes.
	// Label re-rendered as "X.X / Y.Y MB". Bar value is in KB to keep within
	// QProgressBar's int range while preserving sub-MB resolution.
	void setLoadingBytes(qint64 done, qint64 total);
};

#endif // MAINWINDOW_H
