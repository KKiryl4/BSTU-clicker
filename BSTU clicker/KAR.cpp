#include "moduls.h"
#include <random>
#include <string>
#include <vector>

void runKAR(sf::RenderWindow& window, GameData& data) {

    //Вопросы из gamedata//
    QuestKAR questData;
    const std::vector<KAR>& kar = questData.kar;

    //Переменные для работы//
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(0, static_cast<int>(kar.size()) - 1);
    int RandomQuest = 0;
    float radius = 110.f;
    int OpenLab = -1;              //-1 - ничего не открыто, 0..3 - номер открытой работы
    bool ShowRandomQuest = false;
    bool ShowFalse = false;
    const float secundi = 2.0f;    //Время показа сообщения о неверном ответе
    sf::Clock perezdacha;
    sf::Event event;

    //Шрифт//
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");

    const sf::Color green(28, 115, 82);
    const sf::Color border(70, 185, 135);
    const sf::Color orange(255, 140, 35);

    //Кнопки//
    sf::CircleShape btnClick(radius);
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(green);
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(border);

    sf::RectangleShape btnLab[4];
    sf::Text txtLab[4];
    for (int i = 0; i < 4; i++) {
        btnLab[i].setSize(sf::Vector2f(300.f, 70.f));
        btnLab[i].setPosition(692.f, 8.f + 82.f * i);
        btnLab[i].setFillColor(green);
        btnLab[i].setOutlineThickness(3.f);
        btnLab[i].setOutlineColor(border);

        txtLab[i].setFont(font);
        txtLab[i].setCharacterSize(18);
        txtLab[i].setString(L"Контрольная работа №" + std::to_wstring(i + 1));
        txtLab[i].setPosition(842.f - txtLab[i].getGlobalBounds().width / 2.f, 30.f + 82.f * i);
        txtLab[i].setFillColor(orange);
    }

    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(160.f, 160.f);
    btnRandQuest.setFillColor(green);
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(border);

    //Текст//
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(orange);

    sf::Text txtCounter("", font, 18);
    txtCounter.setFillColor(orange);

    sf::Text txtFalse(L"Неверный ответ!", font, 34);
    txtFalse.setPosition(500.f - txtFalse.getGlobalBounds().width / 2.f, 240.f);
    txtFalse.setFillColor(sf::Color::Red);

    sf::Text txtQuest("", font, 16);
    txtQuest.setFillColor(orange);

    sf::Text txtLabScreen("", font, 24);
    txtLabScreen.setFillColor(orange);

    //Главный цикл//
    while (window.isOpen()) {

        //Обработка действий//
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (ShowFalse && perezdacha.getElapsedTime().asSeconds() >= secundi) {
                ShowFalse = false;
            }

            bool free = !ShowRandomQuest && !ShowFalse && OpenLab == -1;

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && free) {
                sf::Vector2f click = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

                if (btnClick.getGlobalBounds().contains(click)) {
                    ShowRandomQuest = true;
                    RandomQuest = dist(gen);
                    txtQuest.setString(kar[RandomQuest].text);
                    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 190.f);
                }

                for (int i = 0; i < 4; i++) {
                    if (btnLab[i].getGlobalBounds().contains(click) && data.ClickCounterKAR >= 5) {
                        data.ClickCounterKAR -= 5;
                        OpenLab = i;
                        txtLabScreen.setString(L"Контрольная работа №" + std::to_wstring(i + 1) + L"\n\nEsc - назад");
                        txtLabScreen.setPosition(500.f - txtLabScreen.getGlobalBounds().width / 2.f, 300.f);
                    }
                }
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    if (OpenLab != -1) {
                        OpenLab = -1;      //Закрываем работу
                    }
                    else if (!ShowRandomQuest) {
                        return;            //Выход в меню
                    }
                }

                if (ShowRandomQuest) {
                    int pressedKey = 0;
                    if (event.key.code == sf::Keyboard::Num1) pressedKey = 1;
                    if (event.key.code == sf::Keyboard::Num2) pressedKey = 2;
                    if (event.key.code == sf::Keyboard::Num3) pressedKey = 3;
                    if (event.key.code == sf::Keyboard::Num4) pressedKey = 4;

                    if (pressedKey != 0) {
                        ShowRandomQuest = false;
                        if (pressedKey == kar[RandomQuest].correctOption) {
                            data.ClickCounterKAR += 1;
                        }
                        else {
                            data.ClickCounterKAR -= 1;
                            ShowFalse = true;
                            perezdacha.restart();
                        }
                    }
                }
            }
        }

        if (ShowFalse && perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowFalse = false;
        }

        //Подсветка при наведении//
        sf::Vector2f cursor = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        btnClick.setOutlineColor(btnClick.getGlobalBounds().contains(cursor) ? orange : border);
        for (int i = 0; i < 4; i++) {
            btnLab[i].setOutlineColor(btnLab[i].getGlobalBounds().contains(cursor) ? orange : border);
        }

        //Вывод в окно//
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterKAR));
        txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);

        window.clear(sf::Color(16, 26, 24));

        if (ShowRandomQuest) {
            window.draw(btnRandQuest);
            window.draw(txtQuest);
        }
        else if (ShowFalse) {
            window.draw(btnRandQuest);
            window.draw(txtFalse);
        }
        else if (OpenLab != -1) {
            window.draw(txtLabScreen);
        }
        else {
            window.draw(btnClick);
            window.draw(txtTraining);
            window.draw(txtCounter);
            for (int i = 0; i < 4; i++) {
                window.draw(btnLab[i]);
                window.draw(txtLab[i]);
            }
        }

        window.display();
    }
}
