#include "moduls.h"
#include <algorithm>
#include <random>

void runOPI(sf::RenderWindow& window, GameData& data) {

    // Переменные для работы
    QuestOPI questData;
    QuestOPIlab questLab;
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(0, questData.labsOPI.size() - 1);
    int RandomQuest = 0;
    float radius = 110.f;

    bool Lab[4] = { false, false, false, false };
    bool ShowLab[4] = { false, false, false, false };
    bool ShowRandomQuest = false;
    bool ShowFalse = false;

    const float secundi = 2.0f;
    sf::Clock perezdacha;
    sf::Event event;

    int labStep = 0;
    int activeLab = -1; // ВАЖНО: -1, чтобы лаба не была активна сразу при старте

    // Шрифты
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");

    // Музыка
    sf::Music clickMus;
    clickMus.openFromFile("nosehonk.mp3");
    clickMus.setLoop(false);
    clickMus.setVolume(30.f);

    sf::Music correctMus;
    correctMus.openFromFile("kidcheer.mp3");
    correctMus.setLoop(false);
    correctMus.setVolume(30.f);

    sf::Music nocorrectMus;
    nocorrectMus.openFromFile("bruh.mp3");
    nocorrectMus.setLoop(false);
    nocorrectMus.setVolume(30.f);

    // Кнопки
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

    // Тексты
    sf::Text txtTraining(L"Готовиться к лабораторной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor1(L"Лабораторная работа №1 ", font, 18);
    txtLabor1.setPosition(845.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor2(L"Лабораторная работа №2  ", font, 18);
    txtLabor2.setPosition(845.f - txtLabor2.getGlobalBounds().width / 2.f, 115.f);
    txtLabor2.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor3(L"Лабораторная работа №3  ", font, 18);
    txtLabor3.setPosition(845.f - txtLabor3.getGlobalBounds().width / 2.f, 195.f);
    txtLabor3.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtLabor4(L"Лабораторная работа №4  ", font, 18);
    txtLabor4.setPosition(845.f - txtLabor4.getGlobalBounds().width / 2.f, 275.f);
    txtLabor4.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtCounter(L"Подготовленность: " + std::to_wstring(data.ClickCounterAlows), font, 18);
    txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);
    txtCounter.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtPerezdacha(L"Пересдача", font, 34);
    txtPerezdacha.setPosition(500.f - txtPerezdacha.getGlobalBounds().width / 2.f, 210.f);
    txtPerezdacha.setFillColor(sf::Color::Red);

    sf::Text txtFalse(L"Неверный ответ!", font, 34);
    txtFalse.setPosition(500.f - txtFalse.getGlobalBounds().width / 2.f, 240.f);
    txtFalse.setFillColor(sf::Color::Red);

    sf::Text txtQuest(questData.labsOPI[RandomQuest].text, font, 16);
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

    // Главный цикл
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        // Подсветка кнопок
        btnLab1.setOutlineColor(btnLab1.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab2.setOutlineColor(btnLab2.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab3.setOutlineColor(btnLab3.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnLab4.setOutlineColor(btnLab4.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));
        btnClick.setOutlineColor(btnClick.getGlobalBounds().contains(cursorPosition) ? sf::Color::White : sf::Color(218, 165, 32));

        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowFalse = false;
        }

        // Обработка событий
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            // Ввод ответа в лабораторной
            if (activeLab != -1 && ShowLab[activeLab]) {
                auto& currentVector = questLab.krOPI[activeLab];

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
                        correctMus.play();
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
                        nocorrectMus.play();
                    } 
                }
            }

            // Клик мышью
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                // Рандомный вопрос
                if (btnClick.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse && activeLab == -1) {
                    clickMus.play();
                    ShowRandomQuest = true;
                    RandomQuest = dist(gen);
                    txtQuest.setString(questData.labsOPI[RandomQuest].text);
                    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
                }

                // Сдача лабы при наличии 5 очков
                if (data.ClickCounterOPI >= 5 && !ShowRandomQuest && !ShowFalse && activeLab == -1) {
                    int labIndex = -1;
                    if (btnLab1.getGlobalBounds().contains(cursorPosition) && !Lab[0]) labIndex = 0;
                    if (btnLab2.getGlobalBounds().contains(cursorPosition) && !Lab[1]) labIndex = 1;
                    if (btnLab3.getGlobalBounds().contains(cursorPosition) && !Lab[2]) labIndex = 2;
                    if (btnLab4.getGlobalBounds().contains(cursorPosition) && !Lab[3]) labIndex = 3;

                    if (labIndex != -1) {
                        bool canOpen = (labIndex == 0) || Lab[labIndex - 1];
                        if (canOpen && labIndex < (int)questLab.krOPI.size() && !questLab.krOPI[labIndex].empty()) {
                            data.ClickCounterOPI -= 5;
                            activeLab = labIndex;
                            labStep = 0;
                            std::shuffle(questLab.krOPI[activeLab].begin(), questLab.krOPI[activeLab].end(), gen);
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
                        if (pressedKey == questData.labsOPI[RandomQuest].correctOption) {
                            correctMus.play();
                            data.ClickCounterOPI += 1;
                            ShowRandomQuest = false;
                        }
                        else {
                            data.ClickCounterOPI -= 1;
                            ShowRandomQuest = false;
                            ShowFalse = true;
                            perezdacha.restart();
                            nocorrectMus.play();
                        }
                    }
                }
            }
        }

        if (perezdacha.getElapsedTime().asSeconds() >= 2.0f) {
            ShowFalse = false;
        }

        // Отрисовка
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterOPI));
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
            txtQuest.setString(questLab.krOPI[activeLab][labStep].text);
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
    }
}