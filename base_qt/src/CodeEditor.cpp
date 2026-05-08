// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "CodeEditor.h"

#include <QFont>
#include <QFontMetrics>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QTextBlock>

namespace {
	// Tiny gutter widget that just delegates painting back to the editor.
	// Defined inline rather than in a separate header. The only consumer
	// is CodeEditor itself.
	class LineNumberArea : public QWidget {
	public:
		explicit LineNumberArea(CodeEditor* editor)
			: QWidget(editor), m_editor(editor) {}

		QSize sizeHint() const override {
			return QSize(m_editor->lineNumberAreaWidth(), 0);
		}

	protected:
		void paintEvent(QPaintEvent* event) override {
			m_editor->lineNumberAreaPaintEvent(event);
		}

	private:
		CodeEditor* m_editor;
	};
}

CodeEditor::CodeEditor(QWidget* parent)
	: QPlainTextEdit(parent),
	  m_lineNumberArea(new LineNumberArea(this))
{
	// Monospace 11pt: readable for code, comfortable for the typical 80-col
	// width the editor dock will get.
	QFont mono(QStringLiteral("Consolas"));
	if (!mono.exactMatch()) mono.setFamily(QStringLiteral("Courier New"));
	mono.setStyleHint(QFont::Monospace);
	mono.setPointSize(11);
	setFont(mono);

	// Explicit dark palette so the editor is readable on systems where the
	// inherited theme would otherwise leave dark text on a dark background
	// (or the inverse). Matches the rest of the app's dark visual: gutter
	// gets a slightly darker shade so it stands apart from the text area.
	setStyleSheet(
		"QPlainTextEdit {"
		"  background-color: #1e222c;"
		"  color: #e8eaef;"
		"  selection-background-color: #3a4a66;"
		"  selection-color: #ffffff;"
		"  border: none;"
		"}");

	// Tab as 4 spaces of width (display only; doesn't insert spaces on Tab
	// press, that's fine for the DSL which uses whitespace flexibly).
	const int tabWidth = 4 * QFontMetrics(font()).horizontalAdvance(QLatin1Char(' '));
	setTabStopDistance(tabWidth);

	// Wire up the gutter to react to document changes / scroll / cursor moves.
	connect(this, &CodeEditor::blockCountChanged,
	        this, &CodeEditor::updateLineNumberAreaWidth);
	connect(this, &CodeEditor::updateRequest,
	        this, &CodeEditor::updateLineNumberArea);
	connect(this, &CodeEditor::cursorPositionChanged,
	        this, &CodeEditor::highlightCurrentLine);

	updateLineNumberAreaWidth(0);
	highlightCurrentLine();
}

int CodeEditor::lineNumberAreaWidth() const {
	// Scale the gutter to the widest line number present. log10(blockCount)
	// gives us digit count; clamp to at least 2 so the gutter never collapses
	// to a sliver.
	int digits = 1;
	int max = qMax(1, blockCount());
	while (max >= 10) { max /= 10; ++digits; }
	digits = qMax(2, digits);
	const int padding = 12;  // 6px on each side
	return padding + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
}

void CodeEditor::updateLineNumberAreaWidth(int /*newBlockCount*/) {
	setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

void CodeEditor::updateLineNumberArea(const QRect& rect, int dy) {
	if (dy)
		m_lineNumberArea->scroll(0, dy);
	else
		m_lineNumberArea->update(0, rect.y(), m_lineNumberArea->width(), rect.height());
	if (rect.contains(viewport()->rect()))
		updateLineNumberAreaWidth(0);
}

void CodeEditor::resizeEvent(QResizeEvent* event) {
	QPlainTextEdit::resizeEvent(event);
	const QRect cr = contentsRect();
	m_lineNumberArea->setGeometry(QRect(cr.left(), cr.top(),
	                                    lineNumberAreaWidth(), cr.height()));
}

void CodeEditor::highlightCurrentLine() {
	QList<QTextEdit::ExtraSelection> extras;
	if (!isReadOnly()) {
		QTextEdit::ExtraSelection sel;
		// A few shades lighter than the editor background (#1e222c) so the
		// active line is visibly tinted without obscuring the text on it.
		sel.format.setBackground(QColor(46, 54, 72));
		sel.format.setProperty(QTextFormat::FullWidthSelection, true);
		sel.cursor = textCursor();
		sel.cursor.clearSelection();
		extras.append(sel);
	}
	setExtraSelections(extras);
}

void CodeEditor::lineNumberAreaPaintEvent(QPaintEvent* event) {
	QPainter painter(m_lineNumberArea);
	// Slightly darker than the text area's background (#1e222c) so the
	// gutter is a distinct vertical stripe against the body, not blended in.
	painter.fillRect(event->rect(), QColor(22, 26, 34));

	QTextBlock block = firstVisibleBlock();
	int blockNumber = block.blockNumber();
	int top    = (int)blockBoundingGeometry(block).translated(contentOffset()).top();
	int bottom = top + (int)blockBoundingRect(block).height();

	// Muted blue-gray so digits read clearly without shouting.
	const QColor numberColor(150, 160, 180);
	painter.setPen(numberColor);

	while (block.isValid() && top <= event->rect().bottom()) {
		if (block.isVisible() && bottom >= event->rect().top()) {
			const QString number = QString::number(blockNumber + 1);
			painter.drawText(0, top,
			                 m_lineNumberArea->width() - 6,
			                 fontMetrics().height(),
			                 Qt::AlignRight, number);
		}
		block = block.next();
		top = bottom;
		bottom = top + (int)blockBoundingRect(block).height();
		++blockNumber;
	}
}
