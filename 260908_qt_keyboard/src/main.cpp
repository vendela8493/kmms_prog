#include <QApplication>

#include "keyboard_window.hpp"
#include "welcome_window.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
	
    rva::WelcomeWindow welcome_window;
	rva::KeyBoardWindow keyboard_window;
	
	QObject::connect(
        &welcome_window,
        &rva::WelcomeWindow::goToKeyboard,
        &keyboard_window,
        &QWidget::show
    );

    QObject::connect(
        &welcome_window,
        &rva::WelcomeWindow::goToKeyboard,
        &welcome_window,
        &QWidget::hide
    );

    welcome_window.show();
	
    return app.exec();
}
