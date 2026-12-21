#include "moduls.h"

int main() {

	GameData data;
	sf::Event event;
	sf::RenderWindow window(sf::VideoMode(1000, 800), L"BSTU life");
	window.setFramerateLimit(60);

	//Шрифты
	sf::Font BSTUL;
	BSTUL.loadFromFile("9303.ttf");
	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	//Создание кнопок дисциплин
	const float btnW = 340.f, btnH = 64.f, btnX = (1000.f - btnW) / 2.f;
	Theme::Button btnOPI(btnX, 268.f, btnW, btnH, 16.f);
	Theme::Button btnKAR(btnX, 344.f, btnW, btnH, 16.f);
	Theme::Button btnALOWS(btnX, 420.f, btnW, btnH, 16.f);
	Theme::Button btnLINAL(btnX, 496.f, btnW, btnH, 16.f);
	Theme::Button btnOAIP(btnX, 572.f, btnW, btnH, 16.f);

	//Создание текста
	sf::Text txtBSTU = Theme::text(L"BSTU  LIFE", BSTUL, 54, Theme::ACCENT);
	Theme::center(txtBSTU, 500.f, 92.f);

	sf::Text txtHint = Theme::text(L"Выберите дисциплину, чтобы начать подготовку", font, 15, Theme::TEXT_DIM);
	Theme::center(txtHint, 500.f, 656.f);

	sf::Text txtEsc = Theme::text(L"Esc — выход", font, 14, Theme::TEXT_DIM);
	Theme::center(txtEsc, 500.f, 754.f);

	//Подписи на кнопках
	struct Item {
		Theme::Button* btn;
		std::wstring label;
		int* counter;
	};
	Item items[5] = {
		{ &btnOPI,    L"ОПИ",    &data.ClickCounterOPI },
		{ &btnKAR,    L"КЯР",    &data.ClickCounterKAR },
		{ &btnALOWS,  L"АЛОВС",  &data.ClickCounterAlows },
		{ &btnLINAL,  L"ЛИНАЛ",  &data.ClickCounterLINAL },
		{ &btnOAIP,   L"ОАиП",   &data.ClickCounterOAIP },
	};

	//Главный цикл
	while (window.isOpen()) {

		sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		while (window.pollEvent(event)) { //Обработка действий пользователя
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
				window.close();
			}
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				if (btnOPI.hit(cursorPosition))    { runOPI(window, data);    UserMusic::stop(); }
				if (btnKAR.hit(cursorPosition))    { runKAR(window, data);    UserMusic::stop(); }
				if (btnALOWS.hit(cursorPosition))  { runALOWS(window, data);  UserMusic::stop(); }
				if (btnLINAL.hit(cursorPosition))  { runLINAL(window, data);  UserMusic::stop(); }
				if (btnOAIP.hit(cursorPosition))   { runOAIP(window, data);   UserMusic::stop(); }
			}
		}

		//Вывод всего нарисованного на экран
		Theme::festive(window, 22.f); //Ночь, снег и гирлянда

		window.draw(txtBSTU);

		//Снежинки по бокам заголовка
		Theme::snowflake(window, 286.f, 118.f, 20.f, Theme::SNOW, 160.f);
		Theme::snowflake(window, 714.f, 118.f, 20.f, Theme::SNOW, 160.f);

		//Новогодний разделитель: красный — золото — зелёный
		Theme::roundRect(window, 380.f, 214.f, 76.f, 3.f, 2.f,
			Theme::XMAS_RED, Theme::mix(Theme::XMAS_RED, sf::Color::Black, 0.3f),
			sf::Color::Transparent, 0.f, false);
		Theme::roundRect(window, 462.f, 214.f, 76.f, 3.f, 2.f,
			Theme::ACCENT, Theme::mix(Theme::ACCENT, sf::Color::Black, 0.35f),
			sf::Color::Transparent, 0.f, false);
		Theme::roundRect(window, 544.f, 214.f, 76.f, 3.f, 2.f,
			Theme::XMAS_GREEN, Theme::mix(Theme::XMAS_GREEN, sf::Color::Black, 0.3f),
			sf::Color::Transparent, 0.f, false);

		for (auto& it : items) {
			bool hovered = it.btn->hit(cursorPosition);
			it.btn->draw(window, cursorPosition);

			sf::Text label = Theme::text(it.label, font, 26,
				hovered ? Theme::ACCENT : Theme::TEXT);
			Theme::center(label, it.btn->pos.x + it.btn->size.x / 2.f, it.btn->pos.y + 9.f);
			window.draw(label);

			sf::Text sub = Theme::text(L"подготовленность: " + std::to_wstring(*it.counter),
				font, 13, Theme::TEXT_DIM);
			Theme::center(sub, it.btn->pos.x + it.btn->size.x / 2.f, it.btn->pos.y + 40.f);
			window.draw(sub);
		}

		window.draw(txtHint);
		window.draw(txtEsc);

		window.display();
	}
	return 0;
}
