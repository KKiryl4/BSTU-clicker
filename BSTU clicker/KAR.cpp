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
    else if (!UserMusic::active(SUBJ_KAR)) { //Свой трек пользователя играет вместо фоновой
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
    float radius = 90.f; //Радиус для кнопки
    bool ShowLab[4] = { false, false, false, false }; //Массив для вывода контрольной
    bool ShowRandomQuest = false; //Вывод рандомного вопроса при нажатии
    bool ShowFalse = false; //Вывод сообщения о неправильном ответе
    const float secundi = 2.0f; //Время показа сообщения о неверном ответе
    sf::Clock perezdacha; //Таймер для сообщения о неверном ответе
    sf::Event event; //Переменная для обработки действий пользователя
    QuestKARlab questLabData; //Вопросы для четырех контрольных работ из gamedata
    auto& questLab = questLabData.labs;
    bool Lab[4] = { false, false, false, false }; //Сданные контрольные работы
    int labStep = 0; //Шаг внутри контрольной работы
    int activeLab = -1; //Номер открытой работы (-1 — не открыта)
    //////////////

    //Звуки//
    sf::Music clickMus; //Звук нажатия на кнопку
    clickMus.openFromFile("nosehonk.mp3");
    clickMus.setLoop(false);
    clickMus.setVolume(30.f);

    sf::Music correctMus; //Звук верного ответа
    correctMus.openFromFile("kidcheer.mp3");
    correctMus.setLoop(false);
    correctMus.setVolume(30.f);

    sf::Music nocorrectMus; //Звук неверного ответа
    nocorrectMus.openFromFile("bruh.mp3");
    nocorrectMus.setLoop(false);
    nocorrectMus.setVolume(30.f);
    //////////////

    //Загрузка шрифтов//
    sf::Font font;
    font.loadFromFile("Montserrat.ttf");
    //////////////

    //Блок для создание кнопок//
    sf::CircleShape btnClick(radius); //Круглая кнопка «Учиться»
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(150.f, 650.f);
    btnClick.setFillColor(sf::Color(28, 115, 82));
    btnClick.setPosition(540.f, 300.f);
    btnClick.setFillColor(Theme::mix(Theme::BTN_TOP, Theme::BTN_BOTTOM, 0.35f));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(sf::Color(70, 185, 135));
    btnClick.setOutlineColor(Theme::ACCENT);

    sf::RectangleShape btnLab1(sf::Vector2f(300.f, 70.f));
    btnLab1.setPosition(692.f, 8.f);
    btnLab1.setFillColor(sf::Color(28, 115, 82));
    btnLab1.setOutlineThickness(3.f);
    btnLab1.setOutlineColor(sf::Color(70, 185, 135));
    Theme::Button btnLab1(692.f, 160.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab2(692.f, 268.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab3(692.f, 376.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab4(692.f, 484.f, 288.f, 70.f, 14.f);
    //////////////

    sf::RectangleShape btnLab2(sf::Vector2f(300.f, 70.f));
    btnLab2.setPosition(692.f, 90.f);
    btnLab2.setFillColor(sf::Color(28, 115, 82));
    btnLab2.setOutlineThickness(3.f);
    btnLab2.setOutlineColor(sf::Color(70, 185, 135));
    //Блок для создание текста//
    sf::Text txtTitle = Theme::text(L"КЯР", font, 24, Theme::ACCENT);
    txtTitle.setPosition(40.f, 24.f);

    sf::RectangleShape btnLab3(sf::Vector2f(300.f, 70.f));
    btnLab3.setPosition(692.f, 172.f);
    btnLab3.setFillColor(sf::Color(28, 115, 82));
    btnLab3.setOutlineThickness(3.f);
    btnLab3.setOutlineColor(sf::Color(70, 185, 135));
    sf::Text txtEsc = Theme::text(L"Esc — назад", font, 14, Theme::TEXT_DIM);
    txtEsc.setPosition(960.f - txtEsc.getGlobalBounds().width, 32.f);

    sf::RectangleShape btnLab4(sf::Vector2f(300.f, 70.f));
    btnLab4.setPosition(692.f, 254.f);
    btnLab4.setFillColor(sf::Color(28, 115, 82));
    btnLab4.setOutlineThickness(3.f);
    btnLab4.setOutlineColor(sf::Color(70, 185, 135));
    sf::Text txtPanelTitle = Theme::text(L"КОНТРОЛЬНЫЕ РАБОТЫ", font, 14, Theme::ACCENT);
    Theme::center(txtPanelTitle, 836.f, 124.f);

    sf::RectangleShape btnRandQuest(sf::Vector2f(680.f, 360.f));
    btnRandQuest.setPosition(160.f, 160.f);
    btnRandQuest.setFillColor(sf::Color(28, 115, 82));
    btnRandQuest.setOutlineThickness(3.f);
    btnRandQuest.setOutlineColor(sf::Color(70, 185, 135));
    //////////////
    sf::Text txtClickLabel = Theme::text(L"УЧИТЬСЯ", font, 20, Theme::ACCENT);
    Theme::center(txtClickLabel, 540.f, 286.f);

    //Блок для создание текста//
    sf::Text txtTraining(L"Готовиться к контрольной", font, 18);
    txtTraining.setPosition(150.f - txtTraining.getGlobalBounds().width / 2.f, 500.f);
    txtTraining.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtClickSub = Theme::text(L"случайный вопрос", font, 12, Theme::TEXT_DIM);
    Theme::center(txtClickSub, 540.f, 316.f);

    sf::Text txtLabor1(L"Контрольная работа №1", font, 18);
    txtLabor1.setPosition(842.f - txtLabor1.getGlobalBounds().width / 2.f, 30.f);
    txtLabor1.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtInfoTitle = Theme::text(L"КАК ИГРАТЬ", font, 14, Theme::ACCENT);
    Theme::center(txtInfoTitle, 348.f, 492.f);

    sf::Text txtLabor2(L"Контрольная работа №2", font, 18);
    txtLabor2.setPosition(842.f - txtLabor2.getGlobalBounds().width / 2.f, 112.f);
    txtLabor2.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtInfo = Theme::text(
        L"«Учиться» — тестовый вопрос,\n"
        L"+1 к подготовленности за ответ\n"
        L"\n"
        L"5 очков — открытие\n"
        L"контрольной работы\n"
        L"\n"
        L"Ответы вводятся с клавиатуры,\n"
        L"Enter — подтвердить ответ\n"
        L"\n"
        L"Контрольная работа открывается за 5 очков\n"
        L"подготовленности.",
        font, 14, Theme::TEXT);
    txtInfo.setLineSpacing(1.35f);
    txtInfo.setPosition(76.f, 530.f);

    sf::Text txtLabor3(L"Контрольная работа №3", font, 18);
    txtLabor3.setPosition(842.f - txtLabor3.getGlobalBounds().width / 2.f, 194.f);
    txtLabor3.setFillColor(sf::Color(255, 140, 35));
    //Справка «Как играть» — открывается отдельным окном поверх дисциплины
    Theme::Button btnHelp(76.f, 560.f, 544.f, 74.f, 14.f);
    Theme::HelpWindow helpWin;
    bool ShowHelp = false; //Вывод окна справки

    sf::Text txtLabor4(L"Контрольная работа №4", font, 18);
    txtLabor4.setPosition(842.f - txtLabor4.getGlobalBounds().width / 2.f, 276.f);
    txtLabor4.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtHelpLabel = Theme::text(L"ОТКРЫТЬ СПРАВКУ", font, 18, Theme::TEXT);
    sf::Text txtHelpSub = Theme::text(L"подробные правила игры", font, 13, Theme::TEXT_DIM);

    //Кнопка музыки: свой трек для этого предмета
    MusicPanel musicPanel(SUBJ_KAR, { &music }, 76.f, 656.f, 544.f, 74.f);

    sf::Text txtLabor[4];
    txtLabor[0] = Theme::text(L"Контрольная работа №1", font, 16, Theme::TEXT);
    txtLabor[1] = Theme::text(L"Контрольная работа №2", font, 16, Theme::TEXT);
    txtLabor[2] = Theme::text(L"Контрольная работа №3", font, 16, Theme::TEXT);
    txtLabor[3] = Theme::text(L"Контрольная работа №4", font, 16, Theme::TEXT);

    sf::Text txtFalse = Theme::text(L"Неверный ответ!", font, 32, Theme::BAD);
    sf::Text txtFalseSub = Theme::text(L"Подготовленность уменьшилась на 1", font, 15, Theme::TEXT_DIM);

    sf::Text txtCounter("", font, 18);
    txtCounter.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtQuest(questData.kar[RandomQuest].text, font, 17);
    txtQuest.setFillColor(Theme::TEXT);

    sf::String userInput = ""; //Ответ, введённый в контрольной
    sf::Text txtInput;
    txtInput.setFont(font);
    txtInput.setCharacterSize(24);
    txtInput.setFillColor(Theme::TEXT);

    sf::Text txtQuest("", font, 16);
    txtQuest.setFillColor(sf::Color(255, 140, 35));
    sf::Text txtPlaceholder = Theme::text(L"Введите ответ...", font, 20, Theme::TEXT_DIM);

    sf::Text txtBack(L"Контрольная работа\n\nEsc - назад", font, 24);
    txtBack.setPosition(500.f - txtBack.getGlobalBounds().width / 2.f, 300.f);
    txtBack.setFillColor(sf::Color(255, 140, 35));
    auto wrap = [](const sf::String& s, std::size_t limit) { //Перенос длинных вопросов по словам
        sf::String out, line;
        std::size_t i = 0;
        const std::size_t n = s.getSize();
        while (i < n) {
            if (s[i] == L'\n') { out += line; out += L'\n'; line = L""; ++i; continue; }
            if (s[i] == L' ') { ++i; continue; }
            std::size_t j = i;
            while (j < n && s[j] != L' ' && s[j] != L'\n') ++j;
            sf::String word = s.substring(i, j - i);
            if (!line.isEmpty() && line.getSize() + 1 + word.getSize() > limit) {
                out += line; out += L'\n'; line = word;
            }
            else {
                if (!line.isEmpty()) line += L' ';
                line += word;
            }
            i = j;
        }
        out += line;
        return out;
    };
    //////////////

    //Главный цикл//
    while (window.isOpen()) {
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Позиция курсора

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
        //////////////

        //Блок обработки действий//
        while (window.pollEvent(event)) {
        //////////////

        //Блок обработки действий(всякие нажатия на клавиатуру или мышку)//
        while (window.pollEvent(event)) {
            //Ввод ответа в открытой работе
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
                    event.key.code == sf::Keyboard::Enter && !userInput.isEmpty()) {

                    auto toLower = [](sf::String s) { //Регистронезависимое сравнение
                        for (std::size_t i = 0; i < s.getSize(); ++i) {
                            sf::Uint32 ch = s[i];
                            if (ch >= 'A' && ch <= 'Z') ch += 32;
                            else if (ch >= 0x0410 && ch <= 0x042F) ch += 32;
                            else if (ch == 0x0401) ch = 0x0451;
                            s[i] = ch;
                        }
                        return s;
                    };

                    if (toLower(userInput) == toLower(currentVector[labStep].correctOption)) {
                        userInput = "";
                        txtInput.setString("");
                        correctMus.play();
                        labStep++;
                        if (labStep >= (int)currentVector.size()) { //Все вопросы работы пройдены
                            ShowLab[activeLab] = false;
                            Lab[activeLab] = true;
                            activeLab = -1;
                            labStep = 0;
                        }
                    }
                    else { //Неверный ответ — работа закрывается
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
            if (ShowHelp) { //Пока открыта справка — закрываем её и игнорируем всё остальное
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    ShowHelp = false;
                }
                else if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left &&
                    (helpWin.closeHit(cursorPosition) || !helpWin.cardHit(cursorPosition))) {
                    ShowHelp = false;
                }
                continue;
            }
            if (musicPanel.handle(event, cursorPosition, window,
                    !ShowRandomQuest && !ShowFalse &&
                    !ShowLab[0] && !ShowLab[1] && !ShowLab[2] && !ShowLab[3])) {
                continue;
            }
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) { //Все действия связанные с нажатием левой кнопки мыши
                if (!ShowRandomQuest && !ShowFalse && !ShowLab[0] && !ShowLab[1] && !ShowLab[2] && !ShowLab[3]) {
                    if (btnHelp.hit(cursorPosition)) {
                        ShowHelp = true;
                    }
                    if (btnClick.getGlobalBounds().contains(cursorPosition)) {
                        clickMus.play();
                        ShowRandomQuest = true;
                        RandomQuest = dist(gen);
                        txtQuest.setString(questData.kar[RandomQuest].text);
                    }
                    if (data.ClickCounterKAR >= 5) { //Лабораторные открываются по порядку: №2 после №1
                        if (btnLab1.hit(cursorPosition) && Lab[0] == false) {
                            ShowLab[0] = true;
                            activeLab = 0;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterKAR -= 5;
                        }
                        if (btnLab2.hit(cursorPosition) && Lab[0] && Lab[1] == false) {
                            ShowLab[1] = true;
                            activeLab = 1;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterKAR -= 5;
                        }
                        if (btnLab3.hit(cursorPosition) && Lab[1] && Lab[2] == false) {
                            ShowLab[2] = true;
                            activeLab = 2;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterKAR -= 5;
                        }
                        if (btnLab4.hit(cursorPosition) && Lab[2] && Lab[3] == false) {
                            ShowLab[3] = true;
                            activeLab = 3;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterKAR -= 5;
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
                    activeLab = -1;
                    labStep = 0;
                    userInput = "";
                    txtInput.setString("");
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
                            correctMus.play();
                            data.ClickCounterKAR += 1;
                            ShowRandomQuest = false;
                        }
                        else {
                            data.ClickCounterKAR -= 1;
                            ShowRandomQuest = false;
                            ShowFalse = true;
                            perezdacha.restart();
                            nocorrectMus.play();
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
        Theme::festive(window);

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
        //Шапка экрана
        window.draw(txtTitle);
        window.draw(txtEsc);

        if (ShowFalse) {
            window.clear(sf::Color(16, 26, 24));
            window.draw(btnRandQuest);
            //Окно с ошибкой
            const float cw = 560.f, ch = 300.f;
            sf::Vector2f cp = Theme::cardPos(cw, ch);
            Theme::card(window, cw, ch);
            sf::Text head = Theme::text(L"ОШИБКА", font, 14, Theme::BAD);
            Theme::center(head, 500.f, cp.y + 34.f);
            window.draw(head);
            Theme::center(txtFalse, 500.f, cp.y + 120.f);
            window.draw(txtFalse);
            Theme::center(txtFalseSub, 500.f, cp.y + 176.f);
            window.draw(txtFalseSub);
            sf::Text again = Theme::text(L"Нажмите на кнопку «Учиться», чтобы попробовать снова",
                font, 13, Theme::TEXT_DIM);
            Theme::center(again, 500.f, cp.y + ch - 54.f);
            window.draw(again);
        }
        if (ShowRandomQuest) {
            window.clear(sf::Color(16, 26, 24));
            window.draw(btnRandQuest);
        else if (ShowRandomQuest) {
            //Окно тестового вопроса
            const float cw = 720.f, ch = 460.f;
            sf::Vector2f cp = Theme::cardPos(cw, ch);
            Theme::card(window, cw, ch);
            sf::Text head = Theme::text(L"ТЕСТОВЫЙ ВОПРОС", font, 14, Theme::ACCENT);
            Theme::center(head, 500.f, cp.y + 32.f);
            window.draw(head);
            Theme::roundRect(window, cp.x + 40.f, cp.y + 62.f, cw - 80.f, 1.5f, 1.f,
                sf::Color(255, 255, 255, 35), sf::Color(255, 255, 255, 35),
                sf::Color::Transparent, 0.f, false);
            txtQuest.setPosition(cp.x + 40.f, cp.y + 88.f);
            window.draw(txtQuest);
            sf::Text hint = Theme::text(L"Ответ: клавиши  1 · 2 · 3 · 4", font, 14, Theme::TEXT_DIM);
            Theme::center(hint, 500.f, cp.y + ch - 52.f);
            window.draw(hint);
        }
        else if (activeLab != -1 && ShowLab[activeLab]) {
            //Окно контрольной работы
            const float cw = 720.f, ch = 460.f;
            sf::Vector2f cp = Theme::cardPos(cw, ch);
            Theme::card(window, cw, ch);

            sf::Text head = Theme::text(L"КОНТРОЛЬНАЯ РАБОТА №" +
                std::to_wstring(activeLab + 1), font, 14, Theme::ACCENT);
            Theme::center(head, 500.f, cp.y + 32.f);
            window.draw(head);
            Theme::roundRect(window, cp.x + 40.f, cp.y + 62.f, cw - 80.f, 1.5f, 1.f,
                sf::Color(255, 255, 255, 35), sf::Color(255, 255, 255, 35),
                sf::Color::Transparent, 0.f, false);

            txtQuest.setString(wrap(questLab[activeLab][labStep].text, 60));
            txtQuest.setPosition(cp.x + 40.f, cp.y + 96.f);
            window.draw(txtQuest);

            //Поле ввода ответа
            float inY = cp.y + ch - 170.f;
            Theme::roundRect(window, cp.x + 40.f, inY, cw - 80.f, 56.f, 14.f,
                Theme::INPUT_BG, Theme::mix(Theme::INPUT_BG, sf::Color::Black, 0.35f),
                Theme::ACCENT, 2.f, true);
            if (userInput.isEmpty()) {
                txtPlaceholder.setPosition(cp.x + 62.f, inY + 15.f);
                window.draw(txtPlaceholder);
            }
            else {
                txtInput.setPosition(cp.x + 62.f, inY + 13.f);
                window.draw(txtInput);
            }

            sf::Text hint = Theme::text(L"Enter — ответить  ·  Backspace — стереть  ·  ответ — текст",
                font, 13, Theme::TEXT_DIM);
            Theme::center(hint, 500.f, inY + 76.f);
            window.draw(hint);
        }
        else {
            //Главный экран дисциплины
            int doneCount = (Lab[0] ? 1 : 0) + (Lab[1] ? 1 : 0) +
                            (Lab[2] ? 1 : 0) + (Lab[3] ? 1 : 0);
            Theme::statsPanel(window, font, data.ClickCounterKAR, doneCount, 4, L"Контрольных");

            bool clickHover = btnClick.getGlobalBounds().contains(cursorPosition);
            if (clickHover) {
                Theme::glow(window, 540.f, 300.f, 230.f, Theme::ACCENT_SOFT);
            }
            btnClick.setOutlineColor(clickHover ? sf::Color(255, 255, 255) : Theme::ACCENT);
            window.draw(btnClick);

            sf::CircleShape inner(radius - 16.f); //Внутреннее кольцо кнопки
            inner.setOrigin(radius - 16.f, radius - 16.f);
            inner.setPosition(540.f, 300.f);
            inner.setFillColor(sf::Color::Transparent);
            inner.setOutlineThickness(2.f);
            inner.setOutlineColor(sf::Color(255, 255, 255, 45));
            window.draw(inner);

            window.draw(txtClickLabel);
            window.draw(txtClickSub);

            //Панель справки: кнопка открытия отдельного окна с правилами
            Theme::panel(window, 40.f, 470.f, 616.f, 310.f, 18.f);
            window.draw(txtInfoTitle);

            btnHelp.draw(window, cursorPosition);
            Theme::center(txtHelpLabel, 348.f, 576.f);
            window.draw(txtHelpLabel);
            Theme::center(txtHelpSub, 348.f, 608.f);
            window.draw(txtHelpSub);

            //Кнопка музыки этого предмета
            musicPanel.drawButton(window, font, cursorPosition);

            Theme::panel(window, 676.f, 96.f, 320.f, 684.f, 18.f);
            window.draw(txtPanelTitle);

            Theme::Button* labBtns[4] = { &btnLab1, &btnLab2, &btnLab3, &btnLab4 };
            bool canLab = data.ClickCounterKAR >= 5;
            for (int i = 0; i < 4; i++) {
                bool prevOk = (i == 0) || Lab[i - 1]; //Порядок: №2 только после №1
                labBtns[i]->enabled = (canLab && prevOk) || Lab[i];
                labBtns[i]->draw(window, cursorPosition);
                Theme::center(txtLabor[i],
                    labBtns[i]->pos.x + labBtns[i]->size.x / 2.f,
                    labBtns[i]->pos.y + 14.f);
                window.draw(txtLabor[i]);

                float cx = labBtns[i]->pos.x + labBtns[i]->size.x / 2.f;
                float sy = labBtns[i]->pos.y + 44.f;
                if (Lab[i]) {
                    Theme::badge(window, cx, sy, L"СДАНО", font, Theme::OK);
                }
                else if (!prevOk) {
                    sf::Text lock = Theme::text(L"сдайте №" + std::to_wstring(i),
                        font, 12, sf::Color(255, 196, 96));
                    Theme::center(lock, cx, sy + 5.f);
                    window.draw(lock);
                }
                else if (canLab) {
                    sf::Text cost = Theme::text(L"стоимость: 5 очков", font, 12, Theme::TEXT_DIM);
                    Theme::center(cost, cx, sy + 5.f);
                    window.draw(cost);
                }
                else {
                    sf::Text need = Theme::text(L"нужно 5 очков", font, 12, Theme::TEXT_DIM);
                    Theme::center(need, cx, sy + 5.f);
                    window.draw(need);
                }
            }

            //Выход в панели работ
            sf::Text escNote = Theme::text(L"Esc — вернуться в главное меню",
                font, 13, Theme::TEXT_DIM);
            Theme::center(escNote, 836.f, 740.f);
            window.draw(escNote);
        }

        //Окно справки поверх экрана дисциплины
        if (ShowHelp) {
            helpWin.draw(window, font, L"КАК ИГРАТЬ",
                static_cast<std::wstring>(txtInfo.getString()), cursorPosition);
        }
        if (ShowLab[0] || ShowLab[1] || ShowLab[2] || ShowLab[3]) {
            window.clear(sf::Color(16, 26, 24));
            window.draw(txtBack);

        //Окно музыки поверх экрана дисциплины
        if (musicPanel.open) {
            musicPanel.drawModal(window, font, cursorPosition);
        }

        window.display();

        //////////////
    }
}
