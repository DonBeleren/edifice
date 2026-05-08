// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#include "MainWindow.h"
#include <QApplication>
#include <QTimer>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	MainWindow w;
	// showMaximized opens the window to the primary screen's availableGeometry,
	// i.e. full screen minus the OS taskbar. It still triggers show() internally,
	// so GLWidget3D::initializeGL runs as usual. The user can restore-down to
	// the .ui-defined 1100x746 size and resize down to setMinimumSize.
	w.showMaximized();

	// Auto-load the default scene once the GL widget has finished its first
	// paint cycle. QTimer::singleShot(0) posts to the tail of the event loop,
	// so initializeGL and resizeGL have both run by the time loadAndRender
	// uploads to the GL context. The three top-left overlay buttons (Editor,
	// Default Scene, Import) handle later source switching.
	QTimer::singleShot(0, &w, [&w]() {
		w.loadAndRender(QStringLiteral("assets/scripts/skyline.txt"));
	});

	return a.exec();
}
