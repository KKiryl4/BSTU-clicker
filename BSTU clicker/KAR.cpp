#include "moduls.h"
#include <random>
#include <string>
#include <iostream>
#include <SFML/Audio.hpp>

void runKAR(sf::RenderWindow& window, GameData& data) {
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

    //Каждый блок содержит однотипный код который пишется по одному и тому же шаблону
    //Переменные для работы//
    QuestKAR questData; //Подключаю вопросы из gamedata
    QuestKARlab questLabData; //Вопросы для четырех контрольных работ из gamedata
    auto& questLab = questLabData.labs;
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(0, questData.kar.size() - 1);
    int RandomQuest = 0; //Переменная для вывода рандомного вопроса
    float radius = 110.f; //Радиус для кнопки
    bool Lab[4] = { false, false, false, false };
    bool ShowLab[4] = { false, false, false, false }; //Массив для вывода контрольной
    bool ShowRandomQuest = false; //Вывод рандомного вопроса при нажатии
    bool ShowFalse = false; //Вывод сообщения о неправильном ответе

    const float secundi = 2.0f; //Время показа сообщения о неверном ответе
    sf::Clock perezdacha; //Таймер для сообщения о неверном ответе
    sf::Event event; //Переменная для обработки действий пользователя
    int labStep = 0;
    int activeLab = -1; // ВАЖНО: -1, чтобы лаба не была активна сразу при старте
    //Загрузка шрифтов//
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");

    //Блок для создание кнопок//
    sf::CircleShape btnClick(radius);
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(sf::Color(28, 115, 82));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape btnLab1(sf::Vector2f(300.f, 70.f));
    btnLab1.setPosition(842.f - btnLab1.getGlobalBounds().width / 2.f, 8.f);
    btnLab1.setFillColor(sf::Color(28, 115, 82));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(842.f - btnLab2.getGlobalBounds().width / 2.f, 90.f);
    btnLab2.setFillColor(sf::Color(28, 115, 82));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(842.f - btnLab3.getGlobalBounds().width / 2.f, 172.f);
    btnLab3.setFillColor(sf::Color(28, 115, 82));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(842.f - btnLab4.getGlobalBounds().width / 2.f, 252.f);
    btnLab4.setFillColor(sf::Color(28, 115, 82));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(500.f - btnRandQuest.getGlobalBounds().width / 2.f, 160.f);
    btnRandQuest.setFillColor(sf::Color(28, 115, 82));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape btnPerezdacha(sf::Vector2f(320.f, 160.f));
    btnPerezdacha.setPosition(500.f - btnPerezdacha.getGlobalBounds().width / 2.f, 160.f);
    btnPerezdacha.setFillColor(sf::Color(28, 115, 82));
    btnPerezdacha.setOutlineThickness(3.f);
    btnPerezdacha.setOutlineColor(sf::Color(218, 165, 32));
    sf::RectangleShape inputBox(sf::Vector2f(400.f, 50.f));
    inputBox.setPosition(300.f, 450.f);
    inputBox.setFillColor(sf::Color(30, 45, 42));
    inputBox.setOutlineThickness(2.f);
    inputBox.setOutlineColor(sf::Color(218, 165, 32));

    //Блок для создание текста//
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 255, 255));
    sf::Text txtLabor1(L"Контрольная работа №1 ", font, 18);
    txtLabor1.setPosition(845.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 255, 255));
    sf::Text txtLabor2(L"Контрольная работа №2  ", font, 18);
    txtLabor2.setPosition(845.f - txtLabor2.getGlobalBounds().width / 2.f, 115.f);
    txtLabor2.setFillColor(sf::Color(255, 255, 255));
    sf::Text txtLabor3(L"Контрольная работа №3  ", font, 18);
    txtLabor3.setPosition(845.f - txtLabor3.getGlobalBounds().width / 2.f, 195.f);
    txtLabor3.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor4(L"Контрольная работа №4  ", font, 18);
    txtLabor4.setPosition(845.f - txtLabor4.getGlobalBounds().width / 2.f, 275.f);
    txtLabor4.setFillColor(sf::Color(255, 255, 255));
    sf::Text txtCounter(L"Подготовленность: " + std::to_wstring(data.ClickCounterKAR), font, 18);
    txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);
    txtCounter.setFillColor(sf::Color(255, 255, 255));
    sf::Text txtPerezdacha(L"Пересдача", font, 34);
    txtPerezdacha.setPosition(500.f - txtPerezdacha.getGlobalBounds().width / 2.f, 210.f);
    txtPerezdacha.setFillColor(sf::Color::Red);
    sf::Text txtFalse(L"Неверный ответ!", font, 34);
    txtFalse.setPosition(500.f - txtFalse.getGlobalBounds().width / 2.f, 240.f);
    txtFalse.setFillColor(sf::Color::Red);

    sf::Text txtQuest(questData.kar[RandomQuest].text, font, 16);
    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
    txtQuest.setFillColor(sf::Color(255, 255, 255));
    sf::String userInput = "";
    sf::Text txtInput;
    txtInput.setFont(font);
    txtInput.setCharacterSize(20);
    txtInput.setFillColor(sf::Color(255, 255, 255));
    txtInput.setPosition(425.f, 458.f);
    sf::Text txtSDAL(L"(Сдано)", font, 14);
    txtSDAL.setPosition(845.f - txtSDAL.getGlobalBounds().width / 2.f, 55.f);
    txtSDAL.setFillColor(sf::Color(255, 255, 255));
    //Главный цикл//
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Позиция курсора

        //Блок создания границ при наведении//
        btnLab1.setOutlineColor(btnLab1.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab2.setOutlineColor(btnLab2.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab3.setOutlineColor(btnLab3.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab4.setOutlineColor(btnLab4.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnClick.setOutlineColor(btnClick.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowFalse = false;
        }
        //Блок обработки действий//
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            //Ввод ответа в контрольной
            if (activeLab != -1 && ShowLab[activeLab]) {
                auto& currentVector = questLab[activeLab];
                if (event.type == sf::Event::TextEntered) {
                    sf::Uint32 c = event.text.unicode;
                    bool isLatin = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
                    bool isCyrill = (c >= 0x0410 && c <= 0x044F) || c == 0x0401 || c == 0x0451;
                    bool isDigit = (c >= '0' && c <= '9');
                    bool isSpace = (c == ' ');
                    if ((isLatin || isCyrill || isDigit || isSpace) && userInput.getSize() < 30) {
                        userInput += c;
                    }
                    else if (c == 8 && !userInput.isEmpty()) {
                        userInput.erase(userInput.getSize() - 1);
                    }
                    txtInput.setString(userInput);
                }
                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Enter &&
                    !userInput.isEmpty()) {

                    sf::String answer = userInput;
                    auto toLower = [](sf::String s) {
                        for (std::size_t i = 0; i < s.getSize(); ++i) {
                            sf::Uint32 ch = s[i];
                            if (ch >= 'A' && ch <= 'Z') ch += 32;
                            else if (ch >= 0x0410 && ch <= 0x042F) ch += 32;
                            else if (ch == 0x0401) ch = 0x0451;
                            s[i] = ch;
                        }
                        return s;
                        };
                    if (toLower(answer) == toLower(currentVector[labStep].correctOption)) {
                        userInput = "";
                        txtInput.setString("");
                        labStep++;
                        if (labStep >= currentVector.size()) {
                            ShowLab[activeLab] = false;
                            Lab[activeLab] = true;
                            activeLab = -1;
                            labStep = 0;
                        }
                    }
                    else {
                        userInput = "";
                        txtInput.setString("");
                        ShowLab[activeLab] = false;
                        activeLab = -1;
                        labStep = 0;
                        ShowFalse = true;
                        perezdacha.restart();
                    }
                }
            }

            // Клик мышью
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                //Рандомный вопрос
                if (btnClick.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse && activeLab == -1) {
                    ShowRandomQuest = true;
                    RandomQuest = dist(gen);
                    txtQuest.setString(questData.kar[RandomQuest].text);
                    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
                }
                //Контрольную можно открыть за 5 очков
                if (data.ClickCounterKAR >= 5 && !ShowRandomQuest && !ShowFalse && activeLab == -1) {
                    int labIndex = -1;
                    if (btnLab1.getGlobalBounds().contains(cursorPosition) && !Lab[0]) labIndex = 0;
                    if (btnLab2.getGlobalBounds().contains(cursorPosition) && !Lab[1]) labIndex = 1;
                    if (btnLab3.getGlobalBounds().contains(cursorPosition) && !Lab[2]) labIndex = 2;
                    if (btnLab4.getGlobalBounds().contains(cursorPosition) && !Lab[3]) labIndex = 3;
                    if (labIndex != -1) {
                        bool canOpen = (labIndex == 0) || Lab[labIndex - 1];
                        if (canOpen && labIndex < (int)questLab.size() && !questLab[labIndex].empty()) {
                            data.ClickCounterKAR -= 5;
                            activeLab = labIndex;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            ShowLab[activeLab] = true;
                        }
                    }
                }
            }
            if (activeLab == -1 && !ShowRandomQuest && !Lab[0] && !Lab[1] && !Lab[2] && !Lab[3]) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    return;
                }
            }

            // Ответ на случайный вопрос (клавиши 1–4)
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
        if (perezdacha.getElapsedTime().asSeconds() >= 2.0f) {
            ShowFalse = false;
        }
        //Блок работы с выводом в окно//
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterKAR));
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
        if (activeLab != -1 && ShowLab[activeLab]) {
            window.clear(sf::Color(15, 25, 45));
            window.draw(btnRandQuest);
            txtQuest.setString(questLab[activeLab][labStep].text);
            txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
            window.draw(txtQuest);
            window.draw(inputBox);
            window.draw(txtInput);
        }
        // Отметки "Сдано"
        if (activeLab == -1 && !ShowRandomQuest && !ShowFalse) {
            sf::RectangleShape* labButtons[4] = { &btnLab1, &btnLab2, &btnLab3, &btnLab4 };
            for (int i = 0; i < 4; i++) {
                if (Lab[i]) {
                    sf::FloatRect btnBounds = labButtons[i]->getGlobalBounds();
                    sf::FloatRect txtBounds = txtSDAL.getGlobalBounds();
                    txtSDAL.setPosition(
                        btnBounds.left + (btnBounds.width - txtBounds.width) / 2.f,
                        btnBounds.top + (btnBounds.height - txtBounds.height) / 2.f + 20.f
                    );
                    window.draw(txtSDAL);
                }
            }
        }
        window.display();
        //////////////
    }
}
