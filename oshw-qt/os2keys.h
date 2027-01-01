/* os2keys.h - the keys every OS2Play game has: Alt+Enter switches between full screen
 * and window, Ctrl+X quits (public domain). */
#ifndef OS2KEYS_H
#define OS2KEYS_H
#include <QApplication>
#include <QKeyEvent>
#include <QTimer>
#include <QWidget>
#include <cstdlib>

class Os2Keys : public QObject
{
public:
	explicit Os2Keys(QObject *parent) : QObject(parent) { qApp->installEventFilter(this); }

	bool eventFilter(QObject *watched, QEvent *event) override
	{
		// games that rely on the application name for their title get none on OS/2
		if (event->type() == QEvent::Show) {
			auto *shown = qobject_cast<QWidget *>(watched);
			if (shown && shown->isWindow() && shown->inherits("QMainWindow") && shown->windowTitle().isEmpty())
				shown->setWindowTitle(QGuiApplication::applicationDisplayName());
		}
		if (event->type() != QEvent::KeyPress)
			return QObject::eventFilter(watched, event);
		auto *key = static_cast<QKeyEvent *>(event);
		const auto mods = key->modifiers() & (Qt::ControlModifier | Qt::AltModifier);
		if (mods == Qt::ControlModifier && key->key() == Qt::Key_X) {
			// open dialogs first, then the windows: closing them lets the game save,
			// as the close button does; quit() also leaves a dialog's own event loop
			while (QWidget *dialog = QApplication::activeModalWidget()) {
				if (!dialog->close())
					break;
			}
			QApplication::closeAllWindows();
			// a window still open means the game refused (e.g. "No" to "discard the game?")
			const auto windows = QApplication::topLevelWidgets();
			for (QWidget *window : windows) {
				if (window->isVisible() && window->inherits("QMainWindow"))
					return true;
			}
			QTimer::singleShot(500, qApp, &QCoreApplication::quit);
			// games that wait for the player in a loop of their own never see quit()
			QTimer::singleShot(3000, qApp, [] { std::_Exit(0); });
			return true;
		}
		if (mods == Qt::AltModifier && (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)) {
			auto *widget = qobject_cast<QWidget *>(watched);
			QWidget *window = widget ? widget->window() : QApplication::activeWindow();
			if (window)
				window->setWindowState(window->windowState() ^ Qt::WindowFullScreen);
			return true;
		}
		return QObject::eventFilter(watched, event);
	}
};
#endif
