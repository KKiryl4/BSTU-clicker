#include "moduls.h"

int main() {

	GameData data;
	sf::Event event;

	sf::RenderWindow window(sf::VideoMode(1000, 800), L"BSTU life");
	window.setFramerateLimit(60);

	//Создание кнопок
	sf::RectangleShape btnOPI(sf::Vector2f(250.f, 70.f));
	btnOPI.setPosition(500.f - btnOPI.getGlobalBounds().width / 2.f, 280.f);
	btnOPI.setFillColor(sf::Color(28, 115, 82));
	btnOPI.setOutlineThickness(3.f);
	btnOPI.setOutlineColor(sf::Color(70, 185, 135));

	sf::RectangleShape btnKAR(sf::Vector2f(250.f, 70.f));
	btnKAR.setPosition(500.f - btnKAR.getGlobalBounds().width / 2.f, 360.f);
	btnKAR.setFillColor(sf::Color(28, 115, 82));
	btnKAR.setOutlineThickness(3.f);
	btnKAR.setOutlineColor(sf::Color(70, 185, 135));

	sf::RectangleShape btnALOWS(sf::Vector2f(250.f, 70.f));
	btnALOWS.setPosition(500.f - btnALOWS.getGlobalBounds().width / 2.f, 440.f);
	btnALOWS.setFillColor(sf::Color(28, 115, 82));
	btnALOWS.setOutlineThickness(3.f);
	btnALOWS.setOutlineColor(sf::Color(70, 185, 135));

	sf::RectangleShape btnLINAL(sf::Vector2f(250.f, 70.f));
	btnLINAL.setPosition(500.f - btnLINAL.getGlobalBounds().width / 2.f, 520.f);
	btnLINAL.setFillColor(sf::Color(28, 115, 82));
	btnLINAL.setOutlineThickness(3.f);
	btnLINAL.setOutlineColor(sf::Color(70, 185, 135));

	sf::RectangleShape btnOAIP(sf::Vector2f(250.f, 70.f));
	btnOAIP.setPosition(500.f - btnOAIP.getGlobalBounds().width / 2.f, 600.f);
	btnOAIP.setFillColor(sf::Color(28, 115, 82));
	btnOAIP.setOutlineThickness(3.f);
	btnOAIP.setOutlineColor(sf::Color(70, 185, 135));

	//Создание шрифтов
	sf::Font BSTUL;
	BSTUL.loadFromFile("9303.ttf");
	sf::Font font;
	font.loadFromFile("Montserrat.ttf");

	//Создание текста
	sf::Text txtBSTU(L"BSTU  LIFE", BSTUL, 50);
	txtBSTU.setPosition(500.f - txtBSTU.getGlobalBounds().width / 2.f, 100.f);
	txtBSTU.setFillColor(sf::Color(255, 140, 35));

	sf::Text txtKAR(L"КЯР", font, 30);
	txtKAR.setPosition(500.f - txtKAR.getGlobalBounds().width / 2.f, 380.f);
	txtKAR.setFillColor(sf::Color(255, 140, 35));

	sf::Text txtALOWS(L"АЛОВС", font, 30);
	txtALOWS.setPosition(500.f - txtALOWS.getGlobalBounds().width / 2.f, 460.f);
	txtALOWS.setFillColor(sf::Color(255, 140, 35));

	sf::Text txtOPI(L"ОПИ", font, 30);
	txtOPI.setPosition(500.f - txtOPI.getGlobalBounds().width / 2.f, 300.f);
	txtOPI.setFillColor(sf::Color(255, 140, 35));

	sf::Text txtOAIP(L"ОАиП", font, 30);
	txtOAIP.setPosition(500.f - txtOAIP.getGlobalBounds().width / 2.f, 620.f);
	txtOAIP.setFillColor(sf::Color(255, 140, 35));

	sf::Text txtLINAL(L"ЛИНАЛ", font, 30);
	txtLINAL.setPosition(490.f - txtOAIP.getGlobalBounds().width / 2.f, 540.f);
	txtLINAL.setFillColor(sf::Color(255, 140, 35));

	//Главный цикл
	while (window.isOpen()) {
		sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		while (window.pollEvent(event)) { //Обработка действий пользователя
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
				if (btnOPI.getGlobalBounds().contains(cursorPosition)) {
					runOPI(window, data);
				}
				if (btnKAR.getGlobalBounds().contains(cursorPosition)) {
					runKAR(window, data);
				}
				if (btnALOWS.getGlobalBounds().contains(cursorPosition)) {
					runALOWS(window, data);
				}
				if (btnLINAL.getGlobalBounds().contains(cursorPosition)) {
					runLINAL(window, data);
				}
				if (btnOAIP.getGlobalBounds().contains(cursorPosition)) {
					runOAIP(window, data);
				}
			}
		}

		// Смена цвета границы при наведении
		if (btnOPI.getGlobalBounds().contains(cursorPosition)) {
			btnOPI.setOutlineColor(sf::Color(255, 140, 35));
		}
		else {
			btnOPI.setOutlineColor(sf::Color(70, 185, 135));
		}
		if (btnKAR.getGlobalBounds().contains(cursorPosition)) {
			btnKAR.setOutlineColor(sf::Color(255, 140, 35));
		}
		else {
			btnKAR.setOutlineColor(sf::Color(70, 185, 135));
		}
		if (btnALOWS.getGlobalBounds().contains(cursorPosition)) {
			btnALOWS.setOutlineColor(sf::Color(255, 140, 35));
		}
		else {
			btnALOWS.setOutlineColor(sf::Color(70, 185, 135));
		}
		if (btnLINAL.getGlobalBounds().contains(cursorPosition)) {
			btnLINAL.setOutlineColor(sf::Color(255, 140, 35));
		}
		else {
			btnLINAL.setOutlineColor(sf::Color(70, 185, 135));
		}
		if (btnOAIP.getGlobalBounds().contains(cursorPosition)) {
			btnOAIP.setOutlineColor(sf::Color(255, 140, 35));
		}
		else {
			btnOAIP.setOutlineColor(sf::Color(70, 185, 135));
		}

		//Вывод всего нарисованного на экран
		window.clear(sf::Color(16, 26, 24));
		window.draw(btnOPI);
		window.draw(txtOPI);
		window.draw(btnKAR);
		window.draw(txtKAR);
		window.draw(btnALOWS);
		window.draw(txtALOWS);
		window.draw(btnLINAL);
		window.draw(txtLINAL);
		window.draw(btnOAIP);
		window.draw(txtOAIP);
		window.draw(txtBSTU);

		window.display();
	}
	return 0;
}