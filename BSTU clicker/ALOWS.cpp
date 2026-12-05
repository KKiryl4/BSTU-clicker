#include "moduls.h"
void runALOWS(sf::RenderWindow& window, GameData& data) {

    //Каждый блок содержит однотипный код который пишется по одному и тому же шаблону


    //Переменные для работы//

    float radius = 110.f; //Радиус для кнопки
    bool ShowQuestLab[6] = { false, false, false, false, false, false }; //Массив для вывода вопросов
    bool ShowRandomQuest = false; //Переменная отвечающая за вывод рандомного тест вопроса при нажатии
    bool ShowPerezdacha = false; //Вывод пересдачи лабы или экзамена
    const float secundi = 2.0f; //Время показа сообщения о пересдаче
    sf::Clock perezdacha; //Создание таймера для подсчета времени вывода сообщения о пересдаче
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

    sf::RectangleShape btnRandQuest(sf::Vector2f(270.f, 190.f));
    btnRandQuest.setPosition(500.f - btnRandQuest.getGlobalBounds().width / 2.f, 160.f);    
    btnRandQuest.setFillColor(sf::Color(28, 115, 82));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(70, 185, 135));

    sf::RectangleShape btnPerezdacha(sf::Vector2f(320.f, 160.f));
    btnPerezdacha.setPosition(500.f - btnPerezdacha.getGlobalBounds().width / 2.f, 160.f);
    btnPerezdacha.setFillColor(sf::Color(28, 115, 82));
    btnPerezdacha.setOutlineThickness(3.f);
    btnPerezdacha.setOutlineColor(sf::Color(70, 185, 135));


    //Блок для создание текста//
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 140, 35));
    
    sf::Text txtLabor1(L"Контрольная работа №1 ", font, 18);                               
    txtLabor1.setPosition(845.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor2(L"Контрольная работа №2  ", font, 18);                             
    txtLabor2.setPosition(845.f - txtLabor2.getGlobalBounds().width / 2.f, 115.f);
    txtLabor2.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor3(L"Контрольная работа №3  ", font, 18);                              
    txtLabor3.setPosition(845.f - txtLabor3.getGlobalBounds().width / 2.f, 195.f);
    txtLabor3.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtLabor4(L"Контрольная работа №4  ", font, 18);                              
    txtLabor4.setPosition(845.f - txtLabor4.getGlobalBounds().width / 2.f, 275.f);
    txtLabor4.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtCounter(L"Процент подготовленности: " + std::to_wstring(data.ClickCounterAlows) + L"%", font, 18);
    txtCounter.setPosition(500.f - txtCounter.getGlobalBounds().width / 2.f, 60.f);
    txtCounter.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtPerezdacha(L"Пересдача", font, 34);
    txtPerezdacha.setPosition(500.f - txtPerezdacha.getGlobalBounds().width / 2.f, 210.f);
    txtPerezdacha.setFillColor(sf::Color::Red);

    sf::Text txtRandQuest1(
        LR"(Переведите 9 в двоичную 
систему счисления  

    1. 1010 
    2. 1011
    3. 1001
    4. 0111)", font, 18);
    txtRandQuest1.setPosition(500.f - txtRandQuest1.getGlobalBounds().width / 2.f, 160.f);
    txtRandQuest1.setFillColor(sf::Color(255, 140, 35));

    sf::Text txtRandQuest2(
        LR"(Чему равен двоичный код 
1011 в десятичной системе 
счисления

    1. 11
    2. 13
    3. 9
    4. 10)", font, 18);
    txtRandQuest2.setPosition(500.f - txtRandQuest2.getGlobalBounds().width / 2.f, 160.f);
    txtRandQuest2.setFillColor(sf::Color(255, 140, 35));

    //////////////
   

    std::vector<FloatingText> floatingTexts;
    
    
    //Главный цикл//
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Переменная которая записывает всю информацию про курсор

        //Блок создания границ при наведении//
        if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
            btnLab1.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab1.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab2.getGlobalBounds().contains(cursorPosition)) {
            btnLab2.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab2.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab3.getGlobalBounds().contains(cursorPosition)) {
            btnLab3.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab3.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnLab4.getGlobalBounds().contains(cursorPosition)) {
            btnLab4.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnLab4.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (btnClick.getGlobalBounds().contains(cursorPosition)) {
            btnClick.setOutlineColor(sf::Color(255, 140, 35));
        }
        else {
            btnClick.setOutlineColor(sf::Color(70, 185, 135));
        }
        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowPerezdacha = false;
        }

        //////////////
        

        //Блок обработки действий(всякие нажатия на клавиатуру или мышку)//
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) { //Все действия связанные с нажатием левой кнопки мыши
                if (btnClick.getGlobalBounds().contains(cursorPosition)) {
                        ShowRandomQuest = true;
                }
                if (data.ClickCounterAlows == 3) { //Возможность сдать любую лабу при достижении 3 кликов
                    if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
                        ShowQuestLab[1] = true;
                        data.ClickCounterAlows = 0;
                    }
                    if (btnLab2.getGlobalBounds().contains(cursorPosition)) {
                        ShowQuestLab[2] = true;
                        data.ClickCounterAlows = 0;
                    }
                    if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
                        ShowQuestLab[3] = true;
                        data.ClickCounterAlows = 0;
                    }
                    if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
                        ShowQuestLab[4] = true;
                        data.ClickCounterAlows = 0;
                    }
                    if (btnLab1.getGlobalBounds().contains(cursorPosition)) {
                        ShowQuestLab[5] = true;
                        data.ClickCounterAlows = 0;
                    }
                }
            }
            if (!ShowRandomQuest) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    return;
                }
            }
            if (ShowQuestLab[1]) {
                
            }
            if (ShowQuestLab[2]) {

            }
            if (ShowQuestLab[3]) {

            }
            if (ShowQuestLab[4]) {

            }
            if (ShowRandomQuest) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Num3) {
                    data.ClickCounterAlows += 1;
                    ShowRandomQuest = false;
                }
            }
        }

        /////////////
        

        //Блок работы с выводом в окно//
        txtCounter.setString(L"Подготовленность: " + std::to_wstring(data.ClickCounterAlows));

        window.clear(sf::Color(16, 26, 24));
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
        if (ShowRandomQuest) {
            window.clear(sf::Color(16, 26, 24));
            window.draw(btnRandQuest);
            window.draw(txtRandQuest2);
        }
        window.display();

        //////////////
    }
}