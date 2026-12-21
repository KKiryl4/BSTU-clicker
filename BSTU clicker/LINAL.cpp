#include "moduls.h"
void runLINAL(sf::RenderWindow& window, GameData& data) {

    //Каждый блок содержит однотипный код который пишется по одному и тому же шаблону

    //Переменные для работы//
    QuestLINAL questData; //Подключаю вопросы из gamedata
    QuestLINALkr questLab;
    static std::mt19937 gen(std::random_device{}()); //Создание генератора рандомных чисел для вопросов
    std::uniform_int_distribution<> dist(0, questData.linal.size() - 1);
    int RandomQuest = 0; //Переменная для вывода рандомного вопроса
    float radius = 90.f; //Радиус для кнопки
    bool ShowQuestLab[6] = { false, false, false, false, false, false }; //Массив для вывода вопросов
    bool ShowLab[4] = { false, false, false, false }; //Массив для вывода лабораторной
    bool ShowRandomQuest = false; //Переменная отвечающая за вывод рандомного тест вопроса при нажатии
    bool ShowFalse = false; //Вывод сообщения о неправильном ответе
    const float secundi = 2.0f; //Время показа сообщения о пересдаче
    sf::Clock perezdacha; //Создание таймера для подсчета времени вывода сообщения о пересдаче
    sf::Event event; //Переменная для обработки действий пользователя
    QuestLINALkr questLab; //Вопросы для четырех контрольных работ из gamedata
    bool Lab[4] = { false, false, false, false }; //Сданные контрольные работы
    int labStep = 0; //Шаг внутри контрольной работы
    int activeLab = -1; //Номер открытой работы (-1 — не открыта)

    //////////////

    //Блок музыки//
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
    backgroundMus.setLoop(true); //Музыка играет по кругу
    backgroundMus.setVolume(20.f); //Фоновая громкость
    if (!UserMusic::active(SUBJ_LINAL)) backgroundMus.play(); //Свой трек пользователя играет вместо фоновой
    //////////////


    //Загрузка шрифтов//

    sf::Font font;
    font.loadFromFile("Montserrat.ttf");

    //////////////


    //Блок для создание кнопок//

    sf::CircleShape btnClick(radius); //Круглая кнопка «Учиться»
    btnClick.setOrigin(radius, radius);
    btnClick.setPosition(540.f, 300.f);
    btnClick.setFillColor(Theme::mix(Theme::BTN_TOP, Theme::BTN_BOTTOM, 0.35f));
    btnClick.setOutlineThickness(4.f);
    btnClick.setOutlineColor(Theme::ACCENT);

    Theme::Button btnLab1(692.f, 160.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab2(692.f, 268.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab3(692.f, 376.f, 288.f, 70.f, 14.f);
    Theme::Button btnLab4(692.f, 484.f, 288.f, 70.f, 14.f);

    //Блок для создание текста//
    sf::Text txtTitle = Theme::text(L"ЛИНАЛ", font, 24, Theme::ACCENT);
    txtTitle.setPosition(40.f, 24.f);

    sf::Text txtEsc = Theme::text(L"Esc — назад", font, 14, Theme::TEXT_DIM);
    txtEsc.setPosition(960.f - txtEsc.getGlobalBounds().width, 32.f);

    sf::Text txtPanelTitle = Theme::text(L"КОНТРОЛЬНЫЕ РАБОТЫ", font, 14, Theme::ACCENT);
    Theme::center(txtPanelTitle, 836.f, 124.f);

    sf::Text txtClickLabel = Theme::text(L"УЧИТЬСЯ", font, 20, Theme::ACCENT);
    Theme::center(txtClickLabel, 540.f, 286.f);

    sf::Text txtClickSub = Theme::text(L"случайный вопрос", font, 12, Theme::TEXT_DIM);
    Theme::center(txtClickSub, 540.f, 316.f);

    sf::Text txtInfoTitle = Theme::text(L"КАК ИГРАТЬ", font, 14, Theme::ACCENT);
    Theme::center(txtInfoTitle, 348.f, 492.f);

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

    //Справка «Как играть» — открывается отдельным окном поверх дисциплины
    Theme::Button btnHelp(76.f, 560.f, 544.f, 74.f, 14.f);
    Theme::HelpWindow helpWin;
    bool ShowHelp = false; //Вывод окна справки

    sf::Text txtHelpLabel = Theme::text(L"ОТКРЫТЬ СПРАВКУ", font, 18, Theme::TEXT);
    sf::Text txtHelpSub = Theme::text(L"подробные правила игры", font, 13, Theme::TEXT_DIM);

    //Кнопка музыки: свой трек для этого предмета
    MusicPanel musicPanel(SUBJ_LINAL, { &backgroundMus }, 76.f, 656.f, 544.f, 74.f);

    sf::Text txtLabor[4];
    txtLabor[0] = Theme::text(L"Контрольная работа №1", font, 16, Theme::TEXT);
    txtLabor[1] = Theme::text(L"Контрольная работа №2", font, 16, Theme::TEXT);
    txtLabor[2] = Theme::text(L"Контрольная работа №3", font, 16, Theme::TEXT);
    txtLabor[3] = Theme::text(L"Контрольная работа №4", font, 16, Theme::TEXT);

    sf::Text txtFalse = Theme::text(L"Неверный ответ!", font, 32, Theme::BAD);
    sf::Text txtFalseSub = Theme::text(L"Подготовленность уменьшилась на 1", font, 15, Theme::TEXT_DIM);

    sf::Text txtQuest(questData.linal[RandomQuest].text, font, 17);
    txtQuest.setFillColor(Theme::TEXT);

    std::string userInput = ""; //Ответ, введённый в контрольной (только цифры)
    sf::Text txtInput;
    txtInput.setFont(font);
    txtInput.setCharacterSize(24);
    txtInput.setFillColor(Theme::TEXT);

    sf::Text txtPlaceholder = Theme::text(L"Введите ответ...", font, 20, Theme::TEXT_DIM);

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
        sf::Vector2f cursorPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window)); //Позиция курсора

        //////////////


        //Блок обработки действий(всякие нажатия на клавиатуру или мышку)//
        while (window.pollEvent(event)) {
            //Ввод ответа в открытой работе
            if (activeLab != -1 && ShowLab[activeLab]) {
                auto& currentVector = questLab.krLINAL[activeLab];

                if (event.type == sf::Event::TextEntered) {
                    //Ответы числовые (в т.ч. отрицательные) — вводим только цифры и минус
                    if (((event.text.unicode >= '0' && event.text.unicode <= '9') ||
                        (event.text.unicode == '-' && userInput.empty())) && userInput.size() < 9) {
                        userInput += static_cast<char>(event.text.unicode);
                    }
                    else if (event.text.unicode == '\b' && !userInput.empty()) {
                        userInput.pop_back();
                    }
                    txtInput.setString(userInput);
                }

                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Enter &&
                    !userInput.empty() && userInput != "-") {

                    int answer = std::stoi(userInput);

                    if (answer == currentVector[labStep].correctOption) {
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
                        txtQuest.setString(questData.linal[RandomQuest].text);
                    }
                    if (data.ClickCounterLINAL >= 5) { //Возможность сдать любую лабу при достижении 5 кликов
                        if (btnLab1.hit(cursorPosition) && !Lab[0]) {
                            ShowLab[0] = true;
                            activeLab = 0;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterLINAL -= 5;
                        }
                        if (btnLab2.hit(cursorPosition) && !Lab[1]) {
                            ShowLab[1] = true;
                            activeLab = 1;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterLINAL -= 5;
                        }
                        if (btnLab3.hit(cursorPosition) && !Lab[2]) {
                            ShowLab[2] = true;
                            activeLab = 2;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterLINAL -= 5;
                        }
                        if (btnLab4.hit(cursorPosition) && !Lab[3]) {
                            ShowLab[3] = true;
                            activeLab = 3;
                            labStep = 0;
                            userInput = "";
                            txtInput.setString("");
                            data.ClickCounterLINAL -= 5;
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
                        if (pressedKey == questData.linal[RandomQuest].correctOption) {
                            correctMus.play();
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
        if (perezdacha.getElapsedTime().asSeconds() >= secundi) {
            ShowFalse = false;
        }

        /////////////


        //Блок работы с выводом в окно//
        Theme::festive(window);

        //Шапка экрана
        window.draw(txtTitle);
        window.draw(txtEsc);

        if (ShowFalse) {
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
            //Окно контрольной работы (длинные вопросы — увеличенное окно)
            const float cw = 740.f, ch = 540.f;
            sf::Vector2f cp = Theme::cardPos(cw, ch);
            Theme::card(window, cw, ch);

            sf::Text head = Theme::text(L"КОНТРОЛЬНАЯ РАБОТА №" +
                std::to_wstring(activeLab + 1), font, 14, Theme::ACCENT);
            Theme::center(head, 500.f, cp.y + 32.f);
            window.draw(head);
            Theme::roundRect(window, cp.x + 40.f, cp.y + 62.f, cw - 80.f, 1.5f, 1.f,
                sf::Color(255, 255, 255, 35), sf::Color(255, 255, 255, 35),
                sf::Color::Transparent, 0.f, false);

            txtQuest.setString(wrap(questLab.krLINAL[activeLab][labStep].text, 60));
            txtQuest.setPosition(cp.x + 40.f, cp.y + 88.f);
            window.draw(txtQuest);

            //Поле ввода ответа
            float inY = cp.y + ch - 150.f;
            Theme::roundRect(window, cp.x + 40.f, inY, cw - 80.f, 56.f, 14.f,
                Theme::INPUT_BG, Theme::mix(Theme::INPUT_BG, sf::Color::Black, 0.35f),
                Theme::ACCENT, 2.f, true);
            if (userInput.empty()) {
                txtPlaceholder.setPosition(cp.x + 62.f, inY + 15.f);
                window.draw(txtPlaceholder);
            }
            else {
                txtInput.setPosition(cp.x + 62.f, inY + 13.f);
                window.draw(txtInput);
            }

            sf::Text hint = Theme::text(L"Enter — ответить  ·  Backspace — стереть  ·  ответ — число",
                font, 13, Theme::TEXT_DIM);
            Theme::center(hint, 500.f, inY + 76.f);
            window.draw(hint);
        }
        else {
            //Главный экран дисциплины
            int doneCount = (Lab[0] ? 1 : 0) + (Lab[1] ? 1 : 0) +
                            (Lab[2] ? 1 : 0) + (Lab[3] ? 1 : 0);
            Theme::statsPanel(window, font, data.ClickCounterLINAL, doneCount, 4, L"Контрольных");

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
            bool canLab = data.ClickCounterLINAL >= 5;
            for (int i = 0; i < 4; i++) {
                labBtns[i]->enabled = canLab || Lab[i];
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

        //Окно музыки поверх экрана дисциплины
        if (musicPanel.open) {
            musicPanel.drawModal(window, font, cursorPosition);
        }

        window.display();

        //////////////
    }
}
