#include "keyboard_button.hpp"

#include <QSizePolicy>

using rva::KeyBoardButton;

KeyBoardButton::KeyBoardButton(const QString& text, QWidget* parent)
    : QPushButton(parent) {
	setFont(QFont("Roboto", 20));
	setText(text);
	setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	setFocusPolicy(Qt::NoFocus);
}
