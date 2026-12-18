#include "moduls.h"
void runLINAL(sf::RenderWindow& window, GameData& data) {

    //Каждый блок содержит однотипный код который пишется по одному и тому же шаблону



    //Переменные для работы//
    QuestLINAL questData; //Подключаю вопросы из gamedata
    QuestLINALkr questLab;
    static std::mt19937 gen(std::random_device{}()); //Создание генератора рандомных чисел для вопросов
    std::uniform_int_distribution<> dist(0, questData.linal.size() - 1);
    int RandomQuest = 0; //Переменная для вывода рандомного вопроса
    float radius = 110.f; //Радиус для кнопки
    bool Lab[4] = { false, false, false, false };
    bool ShowQuestLab[6] = { false, false, false, false, false, false }; //Массив для вывода вопросов
    bool ShowLab[4] = { false, false, false, false }; //Массив для вывода лабораторной
    bool ShowRandomQuest = false; //Переменная отвечающая за вывод рандомного тест вопроса при нажатии
    bool ShowPerezdacha = false; //Вывод пересдачи лабы или экзамена
    bool ShowFalse = false; //Вывод сообщения о неправильном ответе
    const float secundi = 2.0f; //Время показа сообщения о пересдаче
    sf::Clock perezdacha; //Создание таймера для подсчета времени вывода сообщения о пересдаче
    sf::Event event; //Переменная для обработки действий пользователя
    int labStep = 0;
    int activeLab = 0;

    //////////////

    sf::Music clickMus; //Переменная для музыки
    clickMus.openFromFile("nosehonk.mp3");
    clickMus.setLoop(false); //Музыка играет по кругу
    clickMus.setVolume(30.f); //Громкость от 0 до 100

    sf::Music correctMus; //Переменная для музыки
    correctMus.openFromFile("kidcheer.mp3");
    correctMus.setLoop(false); //Музыка играет по кругу
    correctMus.setVolume(30.f); //Громкость от 0 до 100

    sf::Music nocorrectMus; //Переменная для музыки
    nocorrectMus.openFromFile("bruh.mp3");
    nocorrectMus.setLoop(false); //Музыка играет по кругу
    nocorrectMus.setVolume(30.f); //Громкость от 0 до 100

    sf::Music backgroundMus;
    backgroundMus.openFromFile("ArabianLinal.mp3");
    backgroundMus.setLoop(true); // Музыка играет по кругу
    backgroundMus.setVolume(20.f); // Фоновая громкость
    backgroundMus.play(); // Запуск фоновой музыки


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
    btnLab1.setPosition(842.f - btnLab1.getGlobalBounds().width / 2.f, 8.f);
    btnLab1.setFillColor(sf::Color(35, 110, 65));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(842.f - btnLab2.getGlobalBounds().width / 2.f, 90.f);
    btnLab2.setFillColor(sf::Color(35, 110, 65));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(842.f - btnLab3.getGlobalBounds().width / 2.f, 172.f);
    btnLab3.setFillColor(sf::Color(35, 110, 65));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(842.f - btnLab4.getGlobalBounds().width / 2.f, 252.f);
    btnLab4.setFillColor(sf::Color(35, 110, 65));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(500.f - btnRandQuest.getGlobalBounds().width / 2.f, 160.f);
    btnRandQuest.setFillColor(sf::Color(35, 110, 65));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(218, 165, 32));

    sf::RectangleShape btnPerezdacha(sf::Vector2f(320.f, 160.f));
    btnPerezdacha.setPosition(500.f - btnPerezdacha.getGlobalBounds().width / 2.f, 160.f);
    btnPerezdacha.setFillColor(sf::Color(35, 110, 65));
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

    sf::Text txtCounter(L"Процент подготовленности: " + std::to_wstring(data.ClickCounterLINAL) + L"%", font, 18);
    txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);
    txtCounter.setFillColor(sf::Color(255, 255, 255));

    sf::Text txtPerezdacha(L"Пересдача", font, 34);
    txtPerezdacha.setPosition(500.f - txtPerezdacha.getGlobalBounds().width / 2.f, 210.f);
    txtPerezdacha.setFillColor(sf::Color::Red);

    sf::Text txtFalse(L"Неверный ответ!", font, 34);
    txtFalse.setPosition(500.f - txtFalse.getGlobalBounds().width / 2.f, 240.f);
    txtFalse.setFillColor(sf::Color::Red);

    sf::Text txtQuest(questData.linal[RandomQuest].text, font, 16);
    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
    txtQuest.setFillColor(sf::Color(255, 255, 255));

    std::string userInput = "";
    sf::Text txtInput;
    txtInput.setFont(font);
    txtInput.setCharacterSize(20);
    txtInput.setFillColor(sf::Color(255, 255, 255));
    txtInput.setPosition(425.f, 458.f);

    sf::Text txtSDAL(L"(Сдано)", font, 14);
    txtSDAL.setPosition(845.f - txtSDAL.getGlobalBounds().width / 2.f, 55.f);
    txtSDAL.setFillColor(sf::Color(255, 255, 255));

    //////////////


    //Главный цикл//
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Переменная которая записывает всю информацию про курсор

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
        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowPerezdacha = false;
        }

        //////////////


        //Блок обработки действий(всякие нажатия на клавиатуру или мышку)//
        while (window.pollEvent(event)) {

            if (activeLab != -1) {
                auto& currentVector = questLab.krLINAL[activeLab];

                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode >= '0' && event.text.unicode <= '9' && userInput.size() < 9) {
                        userInput += static_cast<char>(event.text.unicode);
                    }
                    else if (event.text.unicode == '\b' && !userInput.empty()) {
                        userInput.pop_back();
                    }
                    txtInput.setString(userInput);
                }

                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && !userInput.empty()) {
                    int answer = std::stoi(userInput);

                    if (answer == currentVector[labStep].correctOption) {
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
                        nocorrectMus.play();
                    }
                }
            }


            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) { //Все действия связанные с нажатием левой кнопки мыши
                if (btnClick.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse) {
                    clickMus.play();
                    ShowRandomQuest = true;
                    RandomQuest = dist(gen);
                    txtQuest.setString(questData.linal[RandomQuest].text);
                    txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);

                }
                if (data.ClickCounterLINAL >= 5) { //Возможность сдать любую лабу при достижении 5 кликов
                    if (btnLab1.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse && Lab[0] == false) {
                        ShowLab[0] = true;
                        activeLab = 0;
                        labStep = 0;
                        userInput = "";
                        txtInput.setString("");
                        data.ClickCounterLINAL -= 5;
                    }
                    if (btnLab2.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse) {
                        data.ClickCounterLINAL -= 5;
                        activeLab = 1;
                        labStep = 0;
                        userInput = "";
                        txtInput.setString("");
                        ShowLab[1] = true;
                    }
                    if (btnLab3.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse) {
                        data.ClickCounterLINAL -= 5;
                        activeLab = 2;
                        labStep = 0;
                        userInput = "";
                        txtInput.setString("");
                        ShowLab[2] = true;
                    }
                    if (btnLab4.getGlobalBounds().contains(cursorPosition) && !ShowRandomQuest && !ShowFalse) {
                        data.ClickCounterLINAL -= 5;
                        activeLab = 3;
                        labStep = 0;
                        userInput = "";
                        txtInput.setString("");
                        ShowLab[3] = true;
                    }
                }
            }
            if (!ShowRandomQuest && !ShowLab[0] && !ShowLab[1] && !ShowLab[2] && !ShowLab[3]) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    return;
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
                        if (pressedKey == questData.linal[RandomQuest].correctOption) {
                            data.ClickCounterLINAL += 1;
                            ShowRandomQuest = false;
                        }
                        else {
                            data.ClickCounterLINAL -= 1;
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

        /////////////


        //Блок работы с выводом в окно//
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterLINAL));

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
            window.draw(btnRandQuest);
            txtQuest.setString(questLab.krLINAL[activeLab][labStep].text);
            txtQuest.setPosition(500.f - txtQuest.getGlobalBounds().width / 2.f, 170.f);
            window.draw(txtQuest);
            window.draw(inputBox);
            window.draw(txtInput);
        }
        if (!ShowLab[0] && !ShowLab[1] && !ShowLab[2] && !ShowLab[3] && !ShowRandomQuest && !ShowFalse) {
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