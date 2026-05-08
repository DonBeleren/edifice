// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once

// QPlainTextEdit subclass with a line-number gutter on the left side. Follows
// Qt's official "Code Editor" example pattern: a small QWidget child paints
// the line numbers, this class drives its width / scroll / repaint by
// reacting to text-block count and scroll signals from the underlying
// document.
//
// Used by MainWindow's editor dock. No syntax highlighting, no auto-indent,
// just a readable editing surface for the Edifice DSL.

#include <QPlainTextEdit>
#include <QObject>

class QPaintEvent;
class QResizeEvent;

// No Q_OBJECT here on purpose: we'd have to add a CustomBuild moc step in
// the .vcxproj for every QObject subclass. Member-function-pointer connect
// (Qt 5+) works fine without it, since the only signals we listen for live
// on QPlainTextEdit (which already has Q_OBJECT). No new signals declared.
class CodeEditor : public QPlainTextEdit {
public:
	explicit CodeEditor(QWidget* parent = nullptr);

	// Painted by the LineNumberArea child widget, which delegates here so the
	// font / scroll / palette state lives in one place.
	void lineNumberAreaPaintEvent(QPaintEvent* event);

	// Width of the gutter, sized to fit the current document's max line
	// number (e.g. ~3 chars wide for a 100-line script).
	int  lineNumberAreaWidth() const;

protected:
	void resizeEvent(QResizeEvent* event) override;

private:
	// Adjust the editor's left viewport margin whenever the line count
	// changes (i.e. enough that the gutter needs more digits).
	void updateLineNumberAreaWidth(int newBlockCount);

	// Highlight the line under the cursor with a subtle bg tint so editing
	// feels grounded.
	void highlightCurrentLine();

	// Forwarded from QPlainTextEdit::updateRequest. Scrolls and repaints the
	// gutter in lockstep with the text view.
	void updateLineNumberArea(const QRect& rect, int dy);

	QWidget* m_lineNumberArea = nullptr;
};
