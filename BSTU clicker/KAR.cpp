#include "moduls.h"
#include <random>
#include <string>
#include <iostream>
#include <SFML/Audio.hpp>

void runKAR(sf::RenderWindow& window, GameData& data) {

    //Каждый блок содержит однотипный код который пишется по одному и тому же шаблону

    //Блок музыки//
    sf::Music music; //Переменная для музыки
    if (!music.openFromFile("kar.wav")) {
        std::cout << "Ошибка: файл с музыкой не найден" << std::endl;
    }
    else {
        music.setLoop(true); //Музыка играет по кругу
        music.setVolume(30.f); //Громкость от 0 до 100
        music.play();
    }
    //////////////

    //Переменные для работы//
    QuestKAR questData; //Подключаю вопросы из gamedata
    static std::mt19937 gen(std::random_device{}()); //Создание генератора рандомных чисел для вопросов
    std::uniform_int_distribution<> dist(0, questData.kar.size() - 1);
    int RandomQuest = 0; //Переменная для вывода рандомного вопроса
    float radius = 110.f; //Радиус для кнопки
    bool ShowLab[4] = { false, false, false, false }; //Массив для вывода контрольной
    bool ShowRandomQuest = false; //Вывод рандомного вопроса при нажатии
    bool ShowFalse = false; //Вывод сообщения о неправильном ответе
    const float secundi = 2.0f; //Время показа сообщения о неверном ответе
    sf::Clock perezdacha; //Таймер для сообщения о неверном ответе
    sf::Event event; //Переменная для обработки действий пользователя
    //////////////

    //Загрузка шрифтов//
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");
    //////////////

    //Блок для создание кнопок//
    sf::CircleShape btnClick(radius);
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(sf::Color(35, 110, 65));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab1(sf::Vector2f(300.f, 70.f));
    btnLab1.setPosition(692.f, 8.f);
    btnLab1.setFillColor(sf::Color(35, 110, 65));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(692.f, 90.f);
    btnLab2.setFillColor(sf::Color(35, 110, 65));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(692.f, 172.f);
    btnLab3.setFillColor(sf::Color(35, 110, 65));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(692.f, 254.f);
    btnLab4.setFillColor(sf::Color(35, 110, 65));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(160.f, 160.f);
    btnRandQuest.setFillColor(sf::Color(35, 110, 65));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(218, 165, 32));
    //////////////

    //Блок для создание текста//
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor1(L"Контрольная работа №1", font, 18);
    txtLabor1.setPosition(842.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor2(L"Контрольная работа №2", font, 18);
    txtLabor2.setPosition(842.f - txtLabor2.getGlobalBounds().width / 2.f, 112.f);
    txtLabor2.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor3(L"Контрольная работа №3", font, 18);
    txtLabor3.setPosition(842.f - txtLabor3.getGlobalBounds().width / 2.f, 194.f);
    txtLabor3.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor4(L"Контрольная работа №4", font, 18);
    txtLabor4.setPosition(842.f - txtLabor4.getGlobalBounds().width / 2.f, 276.f);
    txtLabor4.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtCounter("", font, 18);
    txtCounter.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtFalse(L"Неверный ответ!", font, 34);
    txtFalse.setPosition(500.f - txtFalse.getGlobalBounds().width / 2.f, 240.f);
    txtFalse.setFillColor(sf::Color::Red);

    sf::Text txtQuest("", font, 16);
    txtQuest.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtBack(L"Контрольная работа\n\nEsc - назад", font, 24);
    txtBack.setPosition(500.f - txtBack.getGlobalBounds().width / 2.f, 300.f);
    txtBack.setFillColor(sf::Color(255, 255, 255));
    //////////////

    //Главный цикл//
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Позиция курсора

        //Блок создания границ при наведении//
        if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
            btnLab1.setOutlineColor(sf::Color(255, 255, 255));
        }
        else {
            btnLab1.setOutlineColor(sf::Color(218, 165, 32));
        }
        if (btnLab2.getGlobalBounds().contains(cursorPosition)) {
            btnLab2.setOutlineColor(sf::Color(255, 255, 255));
        }
        else {
            btnLab2.setOutlineColor(sf::Color(218, 165, 32));
        }
        if (btnLab3.getGlobalBounds().contains(cursorPosition)) {
            btnLab3.setOutlineColor(sf::Color(255, 255, 255));
        }
        else {
            btnLab3.setOutlineColor(sf::Color(218, 165, 32));
        }
        if (btnLab4.getGlobalBounds().contains(cursorPosition)) {
            btnLab4.setOutlineColor(sf::Color(255, 255, 255));
        }
        else {
            btnLab4.setOutlineColor(sf::Color(218, 165, 32));
        }
        if (btnClick.getGlobalBounds().contains(cursorPosition)) {
            btnClick.setOutlineColor(sf::Color(255, 255, 255));
        }
        else {
            btnClick.setOutlineColor(sf::Color(218, 165, 32));
        }
        //////////////

        //Блок обработки действий//
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (!ShowRandomQuest && !ShowFalse && !ShowLab[0] && !ShowLab[1] && !ShowLab[2] && !ShowLab[3]) {
                    if (btnClick.getGlobalBounds().contains(cursorPosition)) {
                        ShowRandomQuest = true;
                        RandomQuest = dist(gen);
                        txtQuest.setString(questData.kar[RandomQuest].text);
                        txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 190.f);
                    }
                    if (data.ClickCounterKAR >= 5) { //Контрольную можно открыть за 5 очков
                        if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
                            data.ClickCounterKAR -= 5;
                            ShowLab[0] = true;
                        }
                        if (btnLab2.getGlobalBounds().contains(cursorPosition)) {
                            data.ClickCounterKAR -= 5;
                            ShowLab[1] = true;
                        }
                        if (btnLab3.getGlobalBounds().contains(cursorPosition)) {
                            data.ClickCounterKAR -= 5;
                            ShowLab[2] = true;
                        }
                        if (btnLab4.getGlobalBounds().contains(cursorPosition)) {
                            data.ClickCounterKAR -= 5;
                            ShowLab[3] = true;
                        }
                    }
                }
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                if (ShowLab[0] || ShowLab[1] || ShowLab[2] || ShowLab[3]) { //Закрываем контрольную
                    ShowLab[0] = false;
                    ShowLab[1] = false;
                    ShowLab[2] = false;
                    ShowLab[3] = false;
                }
                else if (!ShowRandomQuest) {
                    return; //Выход в меню, музыка выключится сама
                }
            }
            if (ShowRandomQuest) {
                if (event.type == sf::Event::KeyPressed) {
                    int pressedKey = 0;
                    if (event.key.code == sf::Keyboard::Num1) pressedKey = 1;
                    if (event.key.code == sf::Keyboard::Num2) pressedKey = 2;
                    if (event.key.code == sf::Keyboard::Num3) pressedKey = 3;
                    if (event.key.code == sf::Keyboard::Num4) pressedKey = 4;

                    if (pressedKey != 0) {
                        if (pressedKey == questData.kar[RandomQuest].correctOption) {
                            data.ClickCounterKAR += 1;
                            ShowRandomQuest = false;
                        }
                        else {
                            data.ClickCounterKAR -= 1;
                            ShowRandomQuest = false;
                            ShowFalse = true;
                            perezdacha.restart();
                        }
                    }
                }
            }
        }
        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowFalse = false;
        }
        //////////////


        //Блок работы с выводом в окно//
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterKAR));
        txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);

        window.clear(sf::Color(15, 25, 45));
        window.draw(btnClick);
        window.draw(btnLab1);
        window.draw(btnLab2);
        window.draw(btnLab3);
        window.draw(btnLab4);
        window.draw(txtTraining);
        window.draw(txtCounter);
        window.draw(txtLabor1);
        window.draw(txtLabor2);
        window.draw(txtLabor3);
        window.draw(txtLabor4);
        if (ShowFalse) {
            window.clear(sf::Color(15, 25, 45));
            window.draw(btnRandQuest);
            window.draw(txtFalse);
        }
        if (ShowRandomQuest) {
            window.clear(sf::Color(15, 25, 45));
            window.draw(btnRandQuest);
            window.draw(txtQuest);
        }
        if (ShowLab[0] || ShowLab[1] || ShowLab[2] || ShowLab[3]) {
            window.clear(sf::Color(15, 25, 45));
            window.draw(txtBack);
        }
        window.display();

        //////////////
    }
}