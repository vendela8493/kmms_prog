#include "welcome_window.hpp"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

using rva::WelcomeWindow;

WelcomeWindow::WelcomeWindow(QWidget* parent) : QWidget(parent) {
	resize(500, 300);
	setWindowTitle("Приветствие");
	
	QLabel* greeting = new QLabel("Привет! Я Клавик!", this);
	greeting->setAlignment(Qt::AlignCenter);
	
	QPushButton* button = new QPushButton("Перейти к клавиатуре", this);
	
	QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(greeting);
    layout->addWidget(button);

    connect(button, &QPushButton::clicked,
            this, &WelcomeWindow::goToKeyboard);
}