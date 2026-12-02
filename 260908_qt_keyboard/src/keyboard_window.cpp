#include "keyboard_window.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>
#include <QMessageBox>

using rva::KeyBoardWindow;

KeyBoardWindow::KeyBoardWindow(QWidget* parent) : QWidget(parent) {
	const int keyboard_width = 1160;
	resize(keyboard_width, 710);
    setWindowTitle("Весёлая Клавиатура");
	
	QPixmap pixmap("img/happy.png");
	QLabel* image = new QLabel(this);
	image->setFixedSize(200, 200);
	image->setPixmap(pixmap);
	image->setScaledContents(true);
	
	QHBoxLayout* smail_layout = new QHBoxLayout();
	smail_layout->addWidget(image);

    display = new QLineEdit();
	display->setFocusPolicy(Qt::NoFocus);
	display->setMinimumHeight(80);
	display->setFont(QFont("Roboto", 40));
    display->setReadOnly(true);
	display->setPlaceholderText("Напиши Клавику что-нибудь приятное");

	keyboard = new KeyBoard(keyboard_width);
	
	connect(keyboard, &KeyBoard::textPressed, this, [this](const QString& text) {
		display->setText(display->text() + text);
	});
	
	connect(keyboard, &KeyBoard::backspacePressed, this, [this]() {
		QString text = display->text();
		text.chop(1);
		display->setText(text);
	});
	
	connect(keyboard, &KeyBoard::enterPressed, this, [this]() {
		QString text = display->text().trimmed();
		QMessageBox::information(this, "Клавик", "Теперь мне веселее!");
	});

    QVBoxLayout* main_layout = new QVBoxLayout(this);
	main_layout->addLayout(smail_layout);
    main_layout->addWidget(display);
    main_layout->addWidget(keyboard);
}

void KeyBoardWindow::keyPressEvent(QKeyEvent* event) {
	const int key = event->key();
	
	if (key == Qt::Key_Backspace ||
		key == Qt::Key_Return ||
		key == Qt::Key_Enter ||
		key == Qt::Key_Space) {
		keyboard->press_special_key(key);
		return;
	}
	
	const int native_key = event->nativeVirtualKey();
	
	if (keyboard->is_key_allowed(native_key)) {
		keyboard->animate_button(native_key);
	}
}
