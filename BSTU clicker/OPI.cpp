#include "moduls.h"
void runOPI(sf::RenderWindow& window, GameData& data) {
    sf::Event event;

    // добавление кнопок
    float radius = 110.f;
    sf::CircleShape btnClick(radius);
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(sf::Color(28, 115, 82));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab1(sf::Vector2f(300.f, 70.f));
    btnLab1.setPosition(842.f - btnLab1.getGlobalBounds().width / 2.f, 8.f);
    btnLab1.setFillColor(sf::Color(28, 115, 82));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(842.f - btnLab2.getGlobalBounds().width / 2.f, 90.f);
    btnLab2.setFillColor(sf::Color(28, 115, 82));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(842.f - btnLab3.getGlobalBounds().width / 2.f, 172.f);
    btnLab3.setFillColor(sf::Color(28, 115, 82));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(842.f - btnLab4.getGlobalBounds().width / 2.f, 252.f);
    btnLab4.setFillColor(sf::Color(28, 115, 82));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(500.f - btnRandQuest.getGlobalBounds().width / 2.f, 160.f);
    btnRandQuest.setFillColor(sf::Color(28, 115, 82));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnPerezdacha(sf::Vector2f(320.f, 160.f));
    btnPerezdacha.setPosition(500.f - btnPerezdacha.getGlobalBounds().width / 2.f, 160.f);
    btnPerezdacha.setFillColor(sf::Color(28, 115, 82));
    btnPerezdacha.setOutlineThickness(3.f);
    btnPerezdacha.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape inputBox(sf::Vector2f(400.f, 50.f));
    inputBox.setPosition(300.f, 450.f);
    inputBox.setFillColor(sf::Color(30, 45, 42));
    inputBox.setOutlineThickness(2.f);
    inputBox.setOutlineColor(sf::Color(70, 185, 135));































    // glavns cicl
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                return;
            }
        }
        window.clear(sf::Color(16, 26, 24));
        window.draw(btnClick);
        window.draw(btnLab1);
        window.draw(btnLab2);
        window.draw(btnLab3);
        window.draw(btnLab4);
        window.display();
    }
}

