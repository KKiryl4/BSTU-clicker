#include "moduls.h"
void runOPI(sf::RenderWindow& window, GameData& data) {
    sf::Event event;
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
        window.display();
    }
}

