// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "MainWindow.h"
#include "CodeEditor.h"
#include <QBitmap>
#include <QDialog>
#include <QFileDialog>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QLabel>
#include <QPainter>
#include <QStandardPaths>
#include <QWidget>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextStream>
#include <QElapsedTimer>
#include <QApplication>
#include <QTimer>
#include <QFrame>
#include <QToolButton>
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QSurfaceFormat>
#include <cfloat>
#include <iostream>
#include "BuildingBlock.h"


MainWindow::MainWindow(QWidget *parent, Qt::WindowFlags flags)
	: QMainWindow(parent, flags)
{
	ui.setupUi(this);

	// Don't let the user resize below a size where the centered loading panel
	// (~580px wide, ~120px tall) and the top-right Debug button (96x26 with
	// 8px margin) start to clip or overlap. 800x600 is a usable floor for
	// the 3D viewport on top of that.
	setMinimumSize(800, 600);

	// Only menu action left: File > Quit App.
	connect(ui.actionExit, SIGNAL(triggered()), this, SLOT(close()));


	// Specify OpenGL context settings. QOpenGLWidget consumes a
	// QSurfaceFormat (set globally as default before widget construction,
	// or per-widget via setFormat()).
	QSurfaceFormat fmt;
	// 4.1 instead of 3.3. NVIDIA's GL 3.3 Core sampler-binding path
	// returned NaN-equivalent values from texture(), textureLod(), and
	// texelFetch() on this driver, despite verifiably correct binding
	// state and texture data. 4.1 takes a different driver code path,
	// and it's also the highest version macOS supports, which keeps a
	// future Mac port open.
	fmt.setVersion(4, 1);
	fmt.setProfile(QSurfaceFormat::CoreProfile);
	// 4x MSAA. Smooths the thin window-strip edges that sub-pixel-aliased
	// into dark patches on the satellite grid faces when zoomed out.
	fmt.setSamples(4);
	QSurfaceFormat::setDefaultFormat(fmt);

	// setup the OpenGL widget
	glWidget = new GLWidget3D();
	setCentralWidget(glWidget);


	// Centered loading overlay. Lives on the MainWindow rather than the
	// GLWidget so it doesn't fight the QGLWidget compositing path. Hidden
	// by default; setLoading() flips it during heavy work.
	//
	// The label uses ASCII dots (no U+2026), so MSVC's default non-UTF-8
	// source reading can't mojibake it into "â€¦". A QTimer animates the
	// trailing dots between 0 and 3 so the static-blocking parse has some
	// motion onscreen.
	m_loadingPanel = new QFrame(this);
	m_loadingPanel->setObjectName("loadingPanel");
	// Translucent-background was tempting here for rounded corners, but it
	// broke synchronous repaint(). Old text pixels in the rounded "cutout"
	// region don't get cleared between frames and ghost through the new
	// label. setMask() works instead, applied in positionLoadingLabel
	// after each adjustSize. The mask defines a hard rounded-rect paint
	// region, so the corners are genuinely outside the widget's bounds,
	// not just visually clipped.
	m_loadingPanel->setStyleSheet(
		"#loadingPanel {"
		"  background-color: rgba(28, 32, 42, 235);"
		"  border: 1px solid rgba(120, 140, 180, 200);"
		"  border-radius: 12px;"
		"}"
		"QLabel {"
		"  color: #f0f3fa;"
		"  font-size: 15pt;"
		"  font-weight: 500;"
		"  background: transparent;"
		"  border: none;"
		"}"
		"QProgressBar {"
		"  background-color: rgba(0, 0, 0, 120);"
		"  border: 1px solid rgba(120, 140, 180, 160);"
		"  border-radius: 4px;"
		"  text-align: center;"
		"  color: #f0f3fa;"
		"  font-size: 10pt;"
		"  min-height: 16px;"
		"}"
		"QProgressBar::chunk {"
		"  background-color: rgba(120, 170, 230, 220);"
		"  border-radius: 3px;"
		"}");
	m_loadingPanel->setAttribute(Qt::WA_TransparentForMouseEvents);

	auto* shadow = new QGraphicsDropShadowEffect(m_loadingPanel);
	shadow->setBlurRadius(28);
	shadow->setOffset(0, 4);
	shadow->setColor(QColor(0, 0, 0, 180));
	m_loadingPanel->setGraphicsEffect(shadow);

	auto* layout = new QVBoxLayout(m_loadingPanel);
	layout->setContentsMargins(28, 18, 28, 18);
	layout->setSpacing(10);
	m_loadingLabel = new QLabel(m_loadingPanel);
	m_loadingLabel->setAlignment(Qt::AlignCenter);
	// Pre-size for the widest expected text. "Loading searsTower.txt -
	// 999,999 / 999,999 ops" at 15pt fits in ~520px. Setting that on the
	// label (and never shrinking the panel) keeps the layout from
	// clipping when setLoadingProgress() swaps in the longer X/Y text
	// mid-load.
	m_loadingLabel->setMinimumWidth(520);
	layout->addWidget(m_loadingLabel);

	m_loadingBar = new QProgressBar(m_loadingPanel);
	m_loadingBar->setRange(0, 0);   // indeterminate until total is set
	m_loadingBar->setTextVisible(true);
	m_loadingBar->setFormat("%p%");
	layout->addWidget(m_loadingBar);

	// No dot-cycling timer. The text-cycle animation can't tick during the
	// blocking parse anyway, and a live QTimer plus QTimer::singleShot
	// reentrancy was crashing on the load path. Real progress comes from
	// setLoadingProgress() called by the interpreter, which uses repaint()
	// synchronously (no event-loop reentrancy).

	m_loadingPanel->hide();

	// Editor dock. Hidden by default. Shown by the Editor overlay button
	// or by toggling View > Editor. The CodeEditor inside provides line
	// numbers and current-line highlighting, with debounced live re-render
	// driven by m_editorDebounce / m_editorDwell below.
	m_editor = new CodeEditor(this);

	// Toolbar row: Export as OBJ on the left (stub for now), Save As on
	// the right. Layered above the editor in a vertical layout inside a
	// container widget that the dock holds. The stretch between the two
	// pushes Save As to the right edge.
	auto* editorContainer = new QWidget(this);
	auto* containerLayout = new QVBoxLayout(editorContainer);
	containerLayout->setContentsMargins(4, 4, 4, 4);
	containerLayout->setSpacing(4);

	auto* toolbarRow = new QHBoxLayout();
	toolbarRow->setContentsMargins(0, 0, 0, 0);
	auto* btnExport = new QPushButton(QStringLiteral("Export as OBJ"), editorContainer);
	auto* btnSaveAs = new QPushButton(QStringLiteral("Save As..."),    editorContainer);
	// Native Qt styling. No custom border-radius means no rounded-corner
	// artifacts, and we sidestep the WA_TranslucentBackground / repaint
	// interaction that ghosted text on the loading panel.
	connect(btnExport, &QPushButton::clicked, this, &MainWindow::onEditorExportObj);
	connect(btnSaveAs, &QPushButton::clicked, this, &MainWindow::onEditorSaveAs);
	toolbarRow->addWidget(btnExport);
	toolbarRow->addStretch();
	toolbarRow->addWidget(btnSaveAs);

	containerLayout->addLayout(toolbarRow);
	containerLayout->addWidget(m_editor, 1);   // editor takes remaining vertical space

	// Status label below the editor. Always-visible parse state, shows
	// "Parsed OK", "Line 4: ...", or "idle". Cheaper UX than popping a
	// dialog on every parse failure during typing.
	m_editorStatus = new QLabel(QStringLiteral("Status: idle"), editorContainer);
	m_editorStatus->setStyleSheet(
		"QLabel {"
		"  color: #9aa3b8;"
		"  background-color: transparent;"
		"  font-size: 9pt;"
		"  padding: 4px 6px;"
		"  border-top: 1px solid #2a3040;"
		"}");
	containerLayout->addWidget(m_editorStatus);

	// Non-modal syntax-error banner. Sits between the toolbar and the
	// editor, hidden by default. Pops in (red background, white text) on
	// a parse failure and dismisses itself when the parse succeeds. This
	// replaced the old QMessageBox::warning, which stole focus and played
	// the Windows error sound during typing.
	m_editorErrorBanner = new QFrame(editorContainer);
	m_editorErrorBanner->setObjectName(QStringLiteral("editorErrorBanner"));
	m_editorErrorBanner->setStyleSheet(
		"QFrame#editorErrorBanner {"
		"  background-color: #b03a3a;"
		"  border-radius: 4px;"
		"}"
		"QLabel { color: #ffffff; background-color: transparent;"
		"         font-size: 9pt; padding: 6px 8px; }"
		"QToolButton { color: #ffffff; background-color: transparent;"
		"              border: none; font-size: 11pt; padding: 0 8px; }"
		"QToolButton:hover { background-color: #c44848; }");
	auto* bannerLayout = new QHBoxLayout(m_editorErrorBanner);
	bannerLayout->setContentsMargins(0, 0, 0, 0);
	bannerLayout->setSpacing(0);
	m_editorErrorText = new QLabel(QString(), m_editorErrorBanner);
	m_editorErrorText->setWordWrap(true);
	auto* bannerClose = new QToolButton(m_editorErrorBanner);
	// ASCII "x", kept ASCII to dodge MSVC's source-encoding default. The
	// em-dash and U+00D7 multiplication sign get mojibaked to "Ã—" otherwise.
	bannerClose->setText(QStringLiteral("x"));
	bannerClose->setToolTip(QStringLiteral("Dismiss"));
	connect(bannerClose, &QToolButton::clicked, this, [this]() {
		if (m_editorErrorBanner) m_editorErrorBanner->hide();
	});
	bannerLayout->addWidget(m_editorErrorText, 1);
	bannerLayout->addWidget(bannerClose);
	m_editorErrorBanner->hide();
	// Insert above the editor (after the toolbar row) so it's visually tied
	// to the script being edited.
	containerLayout->insertWidget(1, m_editorErrorBanner);

	// Cursor-line-change trigger. When the caret moves to a different
	// line, fire an immediate render. The dwell timer is anchored to
	// text edits, not cursor motion: moving off a line means the
	// line-change render has already covered any errors there, so we
	// cancel the pending dwell.
	connect(m_editor, &CodeEditor::cursorPositionChanged, this, [this]() {
		if (!m_editor) return;
		const int line = m_editor->textCursor().blockNumber();
		if (line != m_lastEditorLine) {
			m_lastEditorLine = line;
			// Cancel any pending debounce or dwell so we don't double-fire.
			if (m_editorDebounce) m_editorDebounce->stop();
			if (m_editorDwell)    m_editorDwell->stop();
			// Explicit trigger: show the banner on parse failure. The user
			// has signaled "done with that line" by moving the caret.
			doEditorRender(true);
		}
	});

	// Debounced live-render. Restart the timer on every textChanged.
	// After 900ms of no further edits, fire an implicit render. Singleshot
	// so we don't accumulate timeouts. 900ms gives the user enough room to
	// delete an old number and type a new one in the middle of an
	// expression without the parser tripping mid-edit.
	m_editorDebounce = new QTimer(this);
	m_editorDebounce->setSingleShot(true);
	m_editorDebounce->setInterval(900);
	connect(m_editorDebounce, &QTimer::timeout, this, [this]() {
		doEditorRender(false);
	});

	// Dwell timer. Fires 2.5 s after the last keystroke. Triggers an
	// explicit render so the syntax-error banner pops if the user has
	// been sitting still on a broken line. Anchored to textChanged ONLY
	// (cursor motion doesn't restart it). Cancelled on line-change since
	// that path runs its own explicit render.
	m_editorDwell = new QTimer(this);
	m_editorDwell->setSingleShot(true);
	m_editorDwell->setInterval(2500);
	connect(m_editorDwell, &QTimer::timeout, this, [this]() {
		doEditorRender(true);
	});

	connect(m_editor, &CodeEditor::textChanged, this, [this]() {
		if (m_editorDebounce) m_editorDebounce->start();   // restart
		if (m_editorDwell)    m_editorDwell->start();      // restart
	});

	// Watch the editor for Enter/Return keypresses. Triggers an explicit
	// render (popup on fail) without consuming the keypress, so the
	// QPlainTextEdit still inserts the newline.
	m_editor->installEventFilter(this);

	m_editorDock = new QDockWidget(QStringLiteral("Editor"), this);
	m_editorDock->setObjectName(QStringLiteral("editorDock"));
	m_editorDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
	m_editorDock->setWidget(editorContainer);
	m_editorDock->setMinimumWidth(360);
	addDockWidget(Qt::LeftDockWidgetArea, m_editorDock);
	m_editorDock->resize(480, m_editorDock->height());
	m_editorDock->hide();

	// Floating "Editor" overlay button on the GL viewport. Visible only
	// when the editor dock is hidden, so the user has a discoverable click
	// target to reopen the editor after X-ing out the dock. Same pattern
	// as the Debug button: child of glWidget, sits on top of the GL
	// surface, repositioned by the GL widget's resize event.
	m_showEditorButton = new QPushButton(QStringLiteral("Editor"), glWidget);
	m_showEditorButton->setFocusPolicy(Qt::NoFocus);
	m_showEditorButton->setStyleSheet(
		"QPushButton {"
		"  background-color: rgba(28, 32, 42, 220);"
		"  color: #f0f3fa;"
		"  border: 1px solid rgba(120, 140, 180, 200);"
		"  border-radius: 6px;"
		"  padding: 4px 12px;"
		"  font-size: 10pt;"
		"}"
		"QPushButton:hover {"
		"  background-color: rgba(48, 58, 78, 235);"
		"}");
	m_showEditorButton->resize(80, 26);
	m_showEditorButton->move(8, 8);   // top-left, mirroring Debug's top-right

	// Apply a rounded-rect bitmap mask so the four corners outside the
	// rounded shape are genuinely outside the widget's paint region. Qt
	// won't fill them with the button's background-color, so the GL
	// surface beneath shows through cleanly. Without this, the rounded
	// border-radius styling would still leave visible corner squares.
	{
		QBitmap maskBmp(m_showEditorButton->size());
		maskBmp.fill(Qt::color0);             // start fully transparent
		QPainter mp(&maskBmp);
		mp.setRenderHint(QPainter::Antialiasing, false);  // 1-bit mask, no AA
		mp.setBrush(Qt::color1);              // opaque
		mp.setPen(Qt::NoPen);
		mp.drawRoundedRect(QRect(QPoint(0, 0), m_showEditorButton->size()), 6, 6);
		mp.end();
		m_showEditorButton->setMask(maskBmp);
	}

	connect(m_showEditorButton, &QPushButton::clicked, this, [this]() {
		if (!m_editorDock) return;
		// If the editor already has buffer content, just reveal the dock.
		// That preserves any in-progress edits across hide/show cycles.
		if (m_editor && !m_editor->toPlainText().isEmpty()) {
			m_editorDock->show();
			m_editorDock->raise();
			m_editor->setFocus();
			return;
		}
		// Editor is empty. Populate with whatever script the scene
		// currently shows (Default and Import set m_currentSourcePath after
		// a successful render), or fall back to the empty-scene starter
		// when nothing is loaded. Either way, the user gets an editor view
		// of the script they're already looking at.
		if (!m_currentSourcePath.isEmpty()) {
			openEditorWith(m_currentSourcePath);
		} else {
			openEditorWith(QStringLiteral("assets/scripts/editor_starter.txt"));
		}
	});

	// Tie button visibility to dock visibility. Show the button precisely
	// when the dock is hidden; hide it when the dock is visible. Qt fires
	// visibilityChanged(false) when the user clicks the dock's X button or
	// toggles via View > Editor; visibilityChanged(true) when shown.
	connect(m_editorDock, &QDockWidget::visibilityChanged, this, [this](bool visible) {
		if (m_showEditorButton) m_showEditorButton->setVisible(!visible);
		// Also repack the other two so they fill the empty slot when the
		// Editor button is hidden.
		layoutOverlayButtons(visible);
	});

	// Initial state: dock is hidden by default at startup, so the button
	// should be visible. Set explicitly because visibilityChanged doesn't
	// fire for the initial hidden state.
	m_showEditorButton->show();

	// Blank Editor and Import overlay buttons. Two more pill-shaped overlay
	// buttons. These never hide (unlike Editor, which hides while the dock
	// is open). When the editor IS open and the Editor button is hidden,
	// these two slide LEFT to fill the empty slot. See layoutOverlayButtons().
	// Blank Editor opens the editor on the floor-only starter script.
	// Import opens a file picker rooted at assets/scripts/.
	const QString overlayBtnStyle =
		"QPushButton {"
		"  background-color: rgba(28, 32, 42, 220);"
		"  color: #f0f3fa;"
		"  border: 1px solid rgba(120, 140, 180, 200);"
		"  border-radius: 6px;"
		"  padding: 4px 12px;"
		"  font-size: 10pt;"
		"}"
		"QPushButton:hover {"
		"  background-color: rgba(48, 58, 78, 235);"
		"}"
		"QPushButton:disabled {"
		"  color: #6c7080;"
		"  border-color: rgba(80, 90, 110, 180);"
		"}";

	auto buildOverlayButton = [this, &overlayBtnStyle](const QString& text, int x, int w) {
		auto* btn = new QPushButton(text, glWidget);
		btn->setFocusPolicy(Qt::NoFocus);
		btn->setStyleSheet(overlayBtnStyle);
		btn->resize(w, 26);
		btn->move(x, 8);
		// Rounded mask so the four corners are truly outside the widget
		// (parent shows through). Same pattern as m_showEditorButton.
		QBitmap maskBmp(btn->size());
		maskBmp.fill(Qt::color0);
		QPainter mp(&maskBmp);
		mp.setRenderHint(QPainter::Antialiasing, false);
		mp.setBrush(Qt::color1);
		mp.setPen(Qt::NoPen);
		mp.drawRoundedRect(QRect(QPoint(0, 0), btn->size()), 6, 6);
		mp.end();
		btn->setMask(maskBmp);
		btn->show();
		return btn;
	};

	// Editor: (8, 8) 80px → ends at x=88. Blank Editor starts at x=96 when
	// Editor is showing; layoutOverlayButtons slides it back to x=8 when
	// Editor hides.
	m_showBlankEditorButton = buildOverlayButton(QStringLiteral("Blank Editor"), 96,  120);
	m_showImportButton      = buildOverlayButton(QStringLiteral("Import"),       224, 80);

	connect(m_showBlankEditorButton, &QPushButton::clicked, this, &MainWindow::onBlankEditor);
	connect(m_showImportButton,      &QPushButton::clicked, this, &MainWindow::onImport);

	// Initial layout. The dock starts hidden, so use the wide layout where
	// Editor sits at x=8 and the other two trail to its right.
	layoutOverlayButtons(/*editorDockVisible=*/false);
}

void MainWindow::resizeEvent(QResizeEvent* e)
{
	QMainWindow::resizeEvent(e);
	positionLoadingLabel();
}

void MainWindow::positionLoadingLabel()
{
	if (!m_loadingPanel) return;
	m_loadingPanel->adjustSize();
	int x = (width()  - m_loadingPanel->width())  / 2;
	int y = (height() - m_loadingPanel->height()) / 2;
	m_loadingPanel->move(x, y);

	// Refresh the rounded-rect mask now that the panel has its final size.
	// adjustSize() runs whenever the label content changes (idle / Loading /
	// Uploading / Done), and each call may shift the panel's width/height,
	// so the mask has to be rebuilt for that exact size or the corners
	// won't line up with the styled border-radius.
	const QSize sz = m_loadingPanel->size();
	if (sz.width() > 0 && sz.height() > 0) {
		QBitmap maskBmp(sz);
		maskBmp.fill(Qt::color0);
		QPainter mp(&maskBmp);
		mp.setRenderHint(QPainter::Antialiasing, false);
		mp.setBrush(Qt::color1);
		mp.setPen(Qt::NoPen);
		mp.drawRoundedRect(QRect(QPoint(0, 0), sz), 12, 12);
		mp.end();
		m_loadingPanel->setMask(maskBmp);
	}
}

void MainWindow::setLoading(bool on, const QString& text)
{
	if (!m_loadingPanel) return;
	if (on) {
		m_loadingBaseText = text.isEmpty() ? QStringLiteral("Loading") : text;
		m_loadingPhase = 0;
		m_loadingLabel->setText(m_loadingBaseText);
		// Reset to indeterminate; the first setLoadingProgress() call after
		// the AST is parsed will switch it to determinate with the real total.
		if (m_loadingBar) {
			m_loadingBar->setRange(0, 0);
			m_loadingBar->setFormat("%p%");
		}
		positionLoadingLabel();
		m_loadingPanel->raise();
		m_loadingPanel->show();
		// Synchronous paint that does NOT re-enter the event loop. This is
		// the only safe way to make the indicator visible before kicking
		// off a blocking parse. processEvents() and QTimer::singleShot()
		// both give Qt a chance to deliver other queued events (timer
		// ticks, expose events), which crash if they fire while bldg or GL
		// are in a transient state.
		m_loadingPanel->repaint();
	} else {
		m_loadingPanel->hide();
	}
}

void MainWindow::setLoadingProgress(int done, int total)
{
	if (!m_loadingPanel || !m_loadingBar) return;
	const QLocale loc;
	// Locale-aware grouping. QString::number with the 'g' flag would
	// round, so use locale().toString for integer formatting. Separator
	// is ASCII " - " (not the em-dash) because MSVC defaults to a non-UTF-8
	// source encoding and would mojibake U+2014 into "â€"" in the panel.
	// Same hazard as "..." vs U+2026 elsewhere in this file.
	if (total <= 0 || done > total) {
		// Either no estimate available, or the estimate has been
		// falsified by the actual op count (the estimator skips
		// rule-expansion and dynamic for-loops, so grammar-heavy
		// scripts blow past it). Switch to indeterminate (busy bar)
		// and show just the running op count so the user sees real
		// activity rather than nonsense like "53,500 / 373 ops".
		m_loadingBar->setRange(0, 0);
		const QString line = (done > 0)
			? QStringLiteral("%1 - %2 ops").arg(m_loadingBaseText).arg(loc.toString(done))
			: m_loadingBaseText;
		m_loadingLabel->setText(line);
	} else {
		m_loadingBar->setRange(0, total);
		m_loadingBar->setValue(done);
		const QString line = QStringLiteral("%1 - %2 / %3 ops")
			.arg(m_loadingBaseText)
			.arg(loc.toString(done))
			.arg(loc.toString(total));
		m_loadingLabel->setText(line);
	}
	// Synchronous repaint of just the panel. Same safety property as
	// setLoading: no event-loop reentrancy, no crash risk from queued
	// timer ticks or expose events firing on half-mutated bldg/GL state.
	m_loadingPanel->repaint();
}

void MainWindow::setLoadingBytes(qint64 done, qint64 total)
{
	if (!m_loadingPanel || !m_loadingBar) return;
	if (total <= 0) {
		m_loadingBar->setRange(0, 0);
		m_loadingLabel->setText(m_loadingBaseText);
	} else {
		// Bar tracks KB so a multi-GB upload would still fit in int range.
		// At ~16 MB the resolution is ~16k steps, way more than the bar
		// can render anyway.
		const int totalKb = (int)(total / 1024);
		const int doneKb  = (int)(done  / 1024);
		m_loadingBar->setRange(0, totalKb > 0 ? totalKb : 1);
		m_loadingBar->setValue(doneKb);
		const double doneMb  = (double)done  / (1024.0 * 1024.0);
		const double totalMb = (double)total / (1024.0 * 1024.0);
		// ASCII " - " separator (no em-dash). MSVC's default non-UTF-8
		// source encoding mojibakes U+2014 in the panel.
		const QString line = QStringLiteral("%1 - %2 / %3 MB")
			.arg(m_loadingBaseText)
			.arg(doneMb,  0, 'f', 1)
			.arg(totalMb, 0, 'f', 1);
		m_loadingLabel->setText(line);
	}
	m_loadingPanel->repaint();
}

void MainWindow::onBlankEditor()
{
	// Triggered by the "Blank Editor" overlay button. Opens the editor
	// dock and seeds it with the floor-only starter script. Discards
	// whatever was previously rendered (and any unsaved editor edits).
	openEditorWith(QStringLiteral("assets/scripts/editor_starter.txt"));
}

void MainWindow::onImport()
{
	// Triggered by the "Import" overlay button. The dialog opens rooted
	// at the project's assets/scripts/ folder so the bundled examples
	// (simpleHouse, stripedTower, searsTower, default, etc.) are
	// immediately visible. Saves a few clicks compared with starting in
	// the user's home directory.
	const QString scriptsDir = QFileInfo(QStringLiteral("assets/scripts")).absoluteFilePath();
	const QString path = QFileDialog::getOpenFileName(this,
		QStringLiteral("Open script"), scriptsDir,
		QStringLiteral("Edifice scripts (*.txt)"));
	if (path.isEmpty()) return;
	loadAndRender(path);
}

void MainWindow::loadAndRender(const QString& path)
{
	// Switching to a file-backed view (Default or Import) means the user
	// is moving away from editor mode, so close the editor dock. The
	// floating "Editor" button on the GL viewport will reappear via the
	// dock's visibilityChanged signal. Do this before the same-source
	// short-circuit so the dock still closes if the user picks Default
	// while default.txt is already loaded.
	if (m_editorDock && m_editorDock->isVisible()) {
		m_editorDock->hide();
	}
	// Also clear the editor's buffer so the next click on the floating
	// "Editor" button populates it from the current scene's source path
	// (m_currentSourcePath), rather than showing whatever script the user
	// had in there before navigating away. Any unsaved edits in the
	// editor are lost. The user is expected to Save As before navigating
	// if they want to keep them.
	if (m_editor) {
		m_editor->clear();
	}
	m_lastEditorRenderOK = false;
	if (m_editorStatus) m_editorStatus->setText(QStringLiteral("Status: idle"));

	// Same source picked twice in a row → no-op. Avoids the crash that
	// happens when the Building accumulates a second load's worth of
	// (already-existing) named blocks on top of the first. Comparing the
	// canonical absolute path means picking Default twice still no-ops
	// even if the dialog returned different relative-path strings.
	const QString absPath = QFileInfo(path).absoluteFilePath();
	if (!m_currentSourcePath.isEmpty() && m_currentSourcePath == absPath) {
		return;
	}

	QElapsedTimer timer;
	timer.start();

	const QString shortName = QFileInfo(path).fileName();
	setLoading(true, QStringLiteral("Loading %1").arg(shortName));

	// Reset the Building's state before the new load so blockList / faces /
	// groups don't pile on top of the previous build. makeCurrent first so
	// the GL deletes inside Building::clear hit the active context.
	glWidget->makeCurrent();
	bldg->clear();

	// Progress callback fires every ~500 Building::* ops from inside the
	// interpreter. setLoadingProgress() updates the bar value and calls
	// repaint() synchronously on the panel. No event-loop reentrancy.
	GLWidget3D::LoadResult lr = glWidget->connectParserFromFile(path,
		[this](int done, int total) { setLoadingProgress(done, total); });

	if (lr.parseFailed) {
		setLoading(false);
		QMessageBox::warning(this, QStringLiteral("Syntax error"),
			QStringLiteral("Line %1 has a syntax error.\n%2").arg(lr.parseLine).arg(lr.parseMsg));
		return;
	}

	// Interpreter finished. Switch to the GPU-upload phase. The buffer upload
	// is chunked inside makeVertexArrayObj so the bar fills as bytes go to
	// the GPU; same repaint() pattern as the parse phase, no event-loop
	// reentrancy.
	setLoading(true, QStringLiteral("Uploading to GPU"));
	// Re-make-current right before the GPU upload. Between the earlier
	// makeCurrent() and this point, the parser's progress callbacks and
	// setLoading() spin the Qt event loop, which can release the GL
	// context. If makeVertexArrayObj runs without a current context the
	// VAO it creates is unusable when paintGL later tries to bind it
	// (glBindVertexArray raises GL_INVALID_OPERATION). Auto-load of
	// default.txt at startup didn't hit this because there's no UI churn
	// between init and upload, but every subsequent Import did. That's
	// where the "second-load works, first-load invisible" pattern came
	// from. This makeCurrent() fixes it.
	glWidget->makeCurrent();
	bldg->makeVertexArrayObj([this](size_t done, size_t total) {
		setLoadingBytes((qint64)done, (qint64)total);
	});

	if (!bldg->blockList.empty()) {
		float xmin =  FLT_MAX, ymin =  FLT_MAX, zmin =  FLT_MAX;
		float xmax = -FLT_MAX, ymax = -FLT_MAX, zmax = -FLT_MAX;
		for (BuildingBlock* b : bldg->blockList) {
			for (const boxStruct& v : b->boxCoordinates) {
				if (v.boxPos.x < xmin) xmin = v.boxPos.x;
				if (v.boxPos.x > xmax) xmax = v.boxPos.x;
				if (v.boxPos.y < ymin) ymin = v.boxPos.y;
				if (v.boxPos.y > ymax) ymax = v.boxPos.y;
				if (v.boxPos.z < zmin) zmin = v.boxPos.z;
				if (v.boxPos.z > zmax) zmax = v.boxPos.z;
			}
		}
		camera->frameToBox(xmin, xmax, ymin, ymax, zmin, zmax);
	}

	glWidget->update();

	// Record the canonical path of what's now loaded so a duplicate pick
	// short-circuits the next loadAndRender. Set only on success. A parse
	// failure leaves m_currentSourcePath whatever it was, which is the
	// right behavior (the previous geometry is still on screen).
	m_currentSourcePath = absPath;

	// Linger on the completed state for a moment so the user actually
	// sees the bar reach 100%. The GPU upload is fast enough on modern
	// hardware that without this the panel flashes by. The event loop is
	// unblocked at this point (we're returning to it momentarily), so
	// QTimer fires normally. The panel is mouse-transparent, so it doesn't
	// block input.
	m_loadingLabel->setText(QStringLiteral("Done"));
	if (m_loadingBar) {
		// Lock the bar to 100% during the linger.
		m_loadingBar->setRange(0, 1);
		m_loadingBar->setValue(1);
	}
	m_loadingPanel->repaint();
	QTimer::singleShot(600, this, [this]() { setLoading(false); });

	std::cout << "================================================" << std::endl;
	if (bldg->blockList.empty()) {
		std::cout << "[done] " << shortName.toUtf8().constData()
		          << " parsed but produced no geometry." << std::endl;
	} else {
		std::cout << "[done] " << shortName.toUtf8().constData()
		          << " loaded successfully in " << timer.elapsed() << " ms." << std::endl;
	}
	std::cout << "================================================" << std::endl;
}

void MainWindow::keyPressEvent(QKeyEvent* e) {
	// Forward to the GL widget so WASD pan works regardless of which
	// widget currently has focus. WASD now lives in keyPressEvent (was
	// release) so holding a key feels continuous via auto-repeat.
	if (glWidget) glWidget->keyPressEvent(e);
}

void MainWindow::keyReleaseEvent(QKeyEvent* e) {
	switch (e->key()) {
	case Qt::Key_Escape:
		QApplication::quit();
		break;
	default:
		if (glWidget) glWidget->keyReleaseEvent(e);
		break;
	}
}

void MainWindow::layoutOverlayButtons(bool editorDockVisible)
{
	// When the Editor button hides (dock visible), the other two slide
	// LEFT to fill its slot. When the Editor button shows (dock hidden),
	// they shift back right to leave room for it.
	if (!m_showBlankEditorButton || !m_showImportButton) return;
	if (editorDockVisible) {
		// Editor button hidden. Blank Editor takes its slot.
		m_showBlankEditorButton->move(8,   8);
		m_showImportButton     ->move(132, 8);   // 8 + 120 (BlankEditor width) + 4 gap
	} else {
		// Editor button at x=8 width 80; gap; Blank Editor at x=96.
		m_showBlankEditorButton->move(96,  8);
		m_showImportButton     ->move(224, 8);
	}
}

void MainWindow::renderFromBuffer(const QString& source)
{
	// Mirror of loadAndRender but parses from a string instead of a file.
	// Called once when the editor opens, and by live-edit triggers
	// (Enter / debounced textChanged) once the buffer is populated.
	QElapsedTimer timer;
	timer.start();

	setLoading(true, QStringLiteral("Loading from editor"));

	// Always reset Building state before parsing. Same rationale as
	// loadAndRender: prevents the "second load piles on top of stale
	// state" crash. Editor mode is not file-backed, so m_currentSourcePath
	// stays empty. A later Import pick can then proceed without
	// short-circuiting on the same-source guard.
	glWidget->makeCurrent();
	bldg->clear();
	m_currentSourcePath.clear();

	GLWidget3D::LoadResult lr = glWidget->connectParserFromString(source,
		[this](int done, int total) { setLoadingProgress(done, total); });

	if (lr.parseFailed) {
		setLoading(false);
		QMessageBox::warning(this, QStringLiteral("Syntax error"),
			QStringLiteral("Line %1 has a syntax error.\n%2").arg(lr.parseLine).arg(lr.parseMsg));
		return;
	}

	// Initial editor load succeeded. Flag this as a "previous success" so
	// the live-edit popup logic in doEditorRender treats subsequent
	// breakage as a regression worth popping over.
	m_lastEditorRenderOK = true;
	if (m_editorStatus) m_editorStatus->setText(QStringLiteral("Status: parsed OK"));

	setLoading(true, QStringLiteral("Uploading to GPU"));
	// Same context-currency guard as the file-import path. See the
	// comment there for full context. setLoading() and parser progress
	// can release the GL context, so re-make-current here.
	glWidget->makeCurrent();
	bldg->makeVertexArrayObj([this](size_t done, size_t total) {
		setLoadingBytes((qint64)done, (qint64)total);
	});

	if (!bldg->blockList.empty()) {
		float xmin =  FLT_MAX, ymin =  FLT_MAX, zmin =  FLT_MAX;
		float xmax = -FLT_MAX, ymax = -FLT_MAX, zmax = -FLT_MAX;
		for (BuildingBlock* b : bldg->blockList) {
			for (const boxStruct& v : b->boxCoordinates) {
				if (v.boxPos.x < xmin) xmin = v.boxPos.x;
				if (v.boxPos.x > xmax) xmax = v.boxPos.x;
				if (v.boxPos.y < ymin) ymin = v.boxPos.y;
				if (v.boxPos.y > ymax) ymax = v.boxPos.y;
				if (v.boxPos.z < zmin) zmin = v.boxPos.z;
				if (v.boxPos.z > zmax) zmax = v.boxPos.z;
			}
		}
		camera->frameToBox(xmin, xmax, ymin, ymax, zmin, zmax);
	}

	glWidget->update();

	m_loadingLabel->setText(QStringLiteral("Done"));
	if (m_loadingBar) {
		m_loadingBar->setRange(0, 1);
		m_loadingBar->setValue(1);
	}
	m_loadingPanel->repaint();
	QTimer::singleShot(600, this, [this]() { setLoading(false); });

	std::cout << "================================================" << std::endl;
	std::cout << "[done] editor buffer loaded in " << timer.elapsed() << " ms." << std::endl;
	std::cout << "================================================" << std::endl;
}

void MainWindow::openEditorWith(const QString& path)
{
	if (!m_editor || !m_editorDock) return;

	QString fileContent;
	{
		QFile f(path);
		if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
			fileContent = QString::fromUtf8(f.readAll());
			f.close();
		}
	}
	const bool sameContent = (m_editor->toPlainText() == fileContent);
	if (m_editorDock->isVisible() && sameContent) {
		m_editorDock->raise();
		m_editor->setFocus();
		return;
	}

	// Populate the editor and reveal the dock. setPlainText replaces the
	// buffer wholesale; the editor's blockCountChanged signal then resizes
	// the line-number gutter to fit.
	m_editor->setPlainText(fileContent);
	m_editorDock->show();
	m_editorDock->raise();
	m_editor->setFocus();

	// Skip the re-render if the scene is already showing the script we're
	// loading into the editor. Common case: user is in Default view, hits
	// the floating Editor button. They want an editor over the existing
	// scene, not a wasteful 10s rebuild of the same geometry. Compare via
	// canonical absolute paths (matches what loadAndRender stores).
	const QString absPath = QFileInfo(path).absoluteFilePath();
	if (!m_currentSourcePath.isEmpty() && m_currentSourcePath == absPath) {
		// Scene already matches. Sync the editor's "last render OK" so
		// the popup gating treats subsequent breakage as a regression.
		m_lastEditorRenderOK = true;
		if (m_editorStatus) m_editorStatus->setText(QStringLiteral("Status: parsed OK"));
		return;
	}

	// Scene is showing something else (or nothing). Render the editor's
	// content for visual consistency.
	renderFromBuffer(m_editor->toPlainText());
}

void MainWindow::onEditorSaveAs()
{
	if (!m_editor) return;
	// Default to the user's Downloads folder. QStandardPaths picks the
	// platform-correct location (e.g. C:/Users/<name>/Downloads on Windows).
	const QString downloads = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
	const QString defaultPath = downloads + QStringLiteral("/script.txt");

	const QString path = QFileDialog::getSaveFileName(this,
		QStringLiteral("Save script as..."),
		defaultPath,
		QStringLiteral("Edifice scripts (*.txt)"));
	if (path.isEmpty()) return;   // user cancelled

	QFile f(path);
	if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
		QMessageBox::warning(this, QStringLiteral("Save failed"),
			QStringLiteral("Could not open the file for writing:\n%1").arg(path));
		return;
	}
	const QByteArray bytes = m_editor->toPlainText().toUtf8();
	f.write(bytes);
	f.close();
}

void MainWindow::onEditorExportObj()
{
	// Export the currently-loaded building geometry as Wavefront OBJ.
	// Pulls vertex positions, per-vertex colors, and triangle indices
	// from bldg's last (group) block. Same data the renderer draws.
	if (!bldg || bldg->blockList.empty()) {
		QMessageBox::warning(this, QStringLiteral("Export as OBJ"),
			QStringLiteral("No geometry to export. Load a scene first."));
		return;
	}
	BuildingBlock* group = bldg->blockList[bldg->blockList.size() - 1];
	if (!group || group->texCoords.empty() || group->texIndices.empty()) {
		QMessageBox::warning(this, QStringLiteral("Export as OBJ"),
			QStringLiteral("No geometry to export."));
		return;
	}

	// Default filename derived from the current source script (default.txt
	// → default.obj). Falls back to "edifice.obj" when running from the
	// editor with no file backing.
	QString stem = QStringLiteral("edifice");
	if (!m_currentSourcePath.isEmpty()) {
		stem = QFileInfo(m_currentSourcePath).completeBaseName();
		if (stem.isEmpty()) stem = QStringLiteral("edifice");
	}

	// Resolve Downloads up front; if the platform doesn't expose one, fall
	// back to the user's home directory so the dialog still has somewhere
	// reasonable to open.
	QString downloads = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
	if (downloads.isEmpty() || !QDir(downloads).exists()) {
		downloads = QDir::homePath();
	}

	// Use an explicit QFileDialog instance instead of the static
	// getSaveFileName so setDirectory() + selectFile() reliably win over
	// Qt's "last visited location" cache (which would otherwise keep the
	// dialog parked wherever the previous Import/Open dialog left it).
	QFileDialog dlg(this, QStringLiteral("Export as OBJ..."));
	dlg.setAcceptMode(QFileDialog::AcceptSave);
	dlg.setNameFilter(QStringLiteral("Wavefront OBJ (*.obj)"));
	dlg.setDefaultSuffix(QStringLiteral("obj"));
	dlg.setDirectory(downloads);
	dlg.selectFile(stem + QStringLiteral(".obj"));
	if (dlg.exec() != QDialog::Accepted) return;
	const QStringList chosen = dlg.selectedFiles();
	if (chosen.isEmpty()) return;
	const QString path = chosen.first();

	QFile f(path);
	if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
		QMessageBox::warning(this, QStringLiteral("Export failed"),
			QStringLiteral("Could not open the file for writing:\n%1").arg(path));
		return;
	}
	QTextStream out(&f);
	// C locale so floats use '.' decimal separators regardless of OS
	// locale. Importers (Blender, MeshLab, etc.) parse numerics as C-locale.
	out.setLocale(QLocale::c());
	out.setRealNumberPrecision(6);
	out.setRealNumberNotation(QTextStream::FixedNotation);

	const auto& V = group->texCoords;
	const auto& I = group->texIndices;
	const size_t triCount = I.size() / 3;

	out << "# Edifice OBJ export\n";
	out << "# vertices: " << (qulonglong)V.size()
	    << "  triangles: " << (qulonglong)triCount << "\n";
	out << "o " << stem << "\n";

	// Per-vertex position + RGB color. The "v x y z r g b" extension is
	// recognized by Blender, MeshLab, and most modern OBJ importers; a
	// stricter importer that ignores trailing fields just sees plain xyz.
	// boxNorm holds the per-vertex color from setColor; boxPos is world
	// position in build-script units (no scale / no shader-side z offset).
	for (const boxStruct& v : V) {
		out << "v "
		    << v.boxPos.x  << " " << v.boxPos.y  << " " << v.boxPos.z  << " "
		    << v.boxNorm.x << " " << v.boxNorm.y << " " << v.boxNorm.z << "\n";
	}

	// Triangulated faces. texIndices is identity-valued and sized in
	// multiples of 3 (every glDrawElements run hits the asserts in
	// Building::sanityCheckTexIndices). OBJ indices are 1-based.
	for (size_t t = 0; t < triCount; ++t) {
		const int a = I[3*t + 0] + 1;
		const int b = I[3*t + 1] + 1;
		const int c = I[3*t + 2] + 1;
		out << "f " << a << " " << b << " " << c << "\n";
	}

	out.flush();
	f.close();

	QMessageBox::information(this, QStringLiteral("Export as OBJ"),
		QStringLiteral("Exported %1 vertices and %2 triangles to:\n%3")
			.arg(V.size()).arg(triCount).arg(path));
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
	// Watch the editor for Enter/Return key presses. We ALSO trigger a
	// render here, but don't consume the event (return false / fall through
	// to QMainWindow::eventFilter). QPlainTextEdit's own keyPressEvent then
	// inserts the newline normally.
	if (m_editor && watched == m_editor && event->type() == QEvent::KeyPress) {
		auto* ke = static_cast<QKeyEvent*>(event);
		if (ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter) {
			// Cancel any pending debounced render so we don't render twice.
			if (m_editorDebounce) m_editorDebounce->stop();
			// Defer to next event-loop tick so the newline lands in the
			// editor buffer before we read toPlainText().
			QTimer::singleShot(0, this, [this]() { doEditorRender(true); });
		}
	}
	return QMainWindow::eventFilter(watched, event);
}

void MainWindow::doEditorRender(bool fromExplicit)
{
	if (!m_editor) return;
	const QString source = m_editor->toPlainText();
	if (source.isEmpty()) {
		if (m_editorStatus) m_editorStatus->setText(QStringLiteral("Status: idle"));
		return;
	}

	QElapsedTimer timer;
	timer.start();

	// makeCurrent so snapshot/restore inside the interpreter can issue
	// glDelete* on stale GPU handles via Building::restore.
	glWidget->makeCurrent();
	GLWidget3D::LoadResult lr = glWidget->connectParserIncremental(source, {});

	if (lr.parseFailed) {
		// Inline status always: quiet feedback for the user mid-typing.
		const QString shortMsg = QStringLiteral("Status: line %1: %2")
			.arg(lr.parseLine).arg(lr.parseMsg);
		if (m_editorStatus) m_editorStatus->setText(shortMsg);
		// Banner only fires on "explicit" triggers (line-change, Enter,
		// dwell timeout). The debounced auto-render stays silent so the
		// user isn't slapped with a red banner mid-line while typing an
		// incomplete expression.
		if (fromExplicit && m_editorErrorText) {
			m_editorErrorText->setText(QStringLiteral("Syntax error on line %1: %2")
				.arg(lr.parseLine).arg(lr.parseMsg));
			if (m_editorErrorBanner) m_editorErrorBanner->show();
		}
		return;
	}
	// Parse succeeded. Clear any stale banner.
	if (m_editorErrorBanner) m_editorErrorBanner->hide();

	if (m_editorStatus) m_editorStatus->setText(QStringLiteral("Status: parsed OK"));
	m_lastEditorRenderOK = true;

	bldg->makeVertexArrayObj({});

	// Skip camera reframing on incremental edits. Keeps the user's current
	// orbit and zoom intact.
	glWidget->update();

	const QString durStr = QString::number(timer.elapsed());
	std::cout << "[done] incremental render in " << durStr.toUtf8().constData()
	          << " ms (trigger=" << (fromExplicit ? "explicit" : "debounce") << ")."
	          << std::endl;
}



