#pragma once

#include <QWidget>

namespace rva {
	class WelcomeWindow : public QWidget {
		Q_OBJECT
		
		public:
			WelcomeWindow(QWidget* parent = nullptr);
		
		signals:
			void goToKeyboard();
	};
}