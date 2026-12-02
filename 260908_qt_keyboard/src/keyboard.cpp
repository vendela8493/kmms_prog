#include "keyboard.hpp"

using rva::KeyBoard;

KeyBoard::KeyBoard(const int width, QWidget* parent) 
	: button_width(width / 29), QWidget(parent) {

	keyboard_data = new KeyBoardData();
	
    QGridLayout* keys_layout = new QGridLayout(this);
	keys_layout->setContentsMargins(0, 0, 0, 0);
    keys_layout->setSpacing(5);
	
	// 1-я линия
	create_buttons(keyboard_data->get_line1(), keys_layout, 0, 0);
	
	backspace_button = new KeyBoardButton("Удалить");
	backspace_button->setMinimumSize(2 * button_width, button_width);
	backspace_button->setFocusPolicy(Qt::NoFocus);
	keys_layout->addWidget(backspace_button, 0, 26, 2, 3);
	
	connect(backspace_button, &QPushButton::clicked,
			this, &KeyBoard::backspacePressed);

	// 2-я линия
	KeyBoardButton* tab_btn = new KeyBoardButton("Tab");
	tab_btn->setMinimumSize(2 * button_width, button_width);
	keys_layout->addWidget(tab_btn, 2, 0, 2, 3);
	
	create_buttons(keyboard_data->get_line2(), keys_layout, 2, 3);
	
	// 3-я линия
	KeyBoardButton* caps_btn = new KeyBoardButton("Caps");
	caps_btn->setMinimumSize(2 * button_width, button_width);
	keys_layout->addWidget(caps_btn, 4, 0, 2, 4);
	
	create_buttons(keyboard_data->get_line3(), keys_layout, 4, 4);
	
	enter_button = new KeyBoardButton("Enter");
	enter_button->setMinimumSize(2 * button_width, button_width);
	enter_button->setFocusPolicy(Qt::NoFocus);
	keys_layout->addWidget(enter_button, 4, 26, 2, 3);
	
	connect(enter_button, &QPushButton::clicked,
			this, &KeyBoard::enterPressed);
	
	// 4-я линия
	KeyBoardButton* left_shift_btn = new KeyBoardButton("Shift");
	left_shift_btn->setMinimumSize(2 * button_width, button_width);
	keys_layout->addWidget(left_shift_btn, 6, 0, 2, 5);
	
	create_buttons(keyboard_data->get_line4(), keys_layout, 6, 5);
	
	KeyBoardButton* right_shift_btn = new KeyBoardButton("Shift");
	right_shift_btn->setMinimumSize(2 * button_width, button_width);
	keys_layout->addWidget(right_shift_btn, 6, 25, 2, 4);

	// 5-я линия
	space_button = new KeyBoardButton();
	space_button->setMinimumSize(8 * button_width, button_width);
	space_button->setFocusPolicy(Qt::NoFocus);
	keys_layout->addWidget(space_button, 8, 7, 2, 16);
	
	connect(space_button, QPushButton::clicked, this, [this]() {
		emit textPressed(" ");
	});
}

void KeyBoard::animate_button(const int code) {
	buttons.at(code)->click();
}

QString KeyBoard::get_key_text(const int code) const {
	return buttons.at(code)->text();
}

bool KeyBoard::is_key_allowed(const int code) const noexcept {
	return buttons.find(code) != buttons.end();
}

void KeyBoard::press_special_key(int key) {
    if (key == Qt::Key_Backspace) {
        backspace_button->click();
    } else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
        enter_button->click();
    } else if (key == Qt::Key_Space) {
        space_button->click();
    }
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
void KeyBoard::create_buttons(
	const std::vector<KeyData>& data, 
	QGridLayout* layout, 
	const int line,
	const int start_position
) {
	for (int i = 0; i < data.size(); i++) {
        KeyBoardButton* btn = new KeyBoardButton(data[i].text);
		
		btn->setFocusPolicy(Qt::NoFocus);
		
		connect(btn, &QPushButton::clicked, this, [this, btn]() {
			emit textPressed(btn->text());
		});
		
		btn->setMinimumSize(button_width, button_width);
        
		layout->addWidget(btn, line, i * 2 + start_position, 2, 2);
		
		buttons[data[i].code] = btn;
	}
}
