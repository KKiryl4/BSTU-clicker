#pragma once
#ifndef MUSICPANEL_H
#define MUSICPANEL_H

#include "theme.h"
#include "music.h"
#include "filedialog.h"
#include <initializer_list>

//---------------------------------------------------------------------------
// Кнопка «Музыка» на экране дисциплины + модальное окно выбора трека.
// Каждая дисциплина хранит свой трек (subject — SubjectId), поэтому
// можно поставить разную музыку для разных предметов.
// builtin — встроенная фоновая музыка предмета (для ОАиП, КЯР, ЛИНАЛ);
// для АЛОВС и ОПИ её нет, и «Вернуть по умолчанию» просто выключает трек.
//---------------------------------------------------------------------------
struct MusicPanel {
	int subject = 0;
	std::vector<sf::Music*> builtins; //встроенные фоновые треки предмета
	Theme::Button btn;
	bool open = false;
	std::wstring error;

	MusicPanel(int id, std::initializer_list<sf::Music*> bg,
		float x, float y, float w, float h)
		: subject(id), builtins(bg), btn(x, y, w, h, 14.f) {
		UserMusic::resume(subject); //Вход в дисциплину со своим треком
	}

	// ---------- Геометрия модального окна ----------
	static constexpr float W = 620.f;
	static constexpr float H = 440.f;

	sf::Vector2f pos() const {
		return sf::Vector2f((Theme::WIN_W - W) / 2.f, (Theme::WIN_H - H) / 2.f);
	}
	sf::FloatRect cardRect() const {
		return sf::FloatRect(pos(), sf::Vector2f(W, H));
	}
	sf::FloatRect pickRect() const {
		sf::Vector2f p = pos();
		return sf::FloatRect(p.x + 70.f, p.y + 150.f, W - 140.f, 54.f);
	}
	sf::FloatRect defRect() const {
		sf::Vector2f p = pos();
		return sf::FloatRect(p.x + 70.f, p.y + 224.f, W - 140.f, 54.f);
	}
	sf::FloatRect closeRect() const {
		sf::Vector2f p = pos();
		return sf::FloatRect(p.x + W / 2.f - 95.f, p.y + H - 64.f, 190.f, 42.f);
	}

	bool hasDefault() const { return !builtins.empty(); }

	// ---------- Кнопка на главном экране дисциплины ----------
	void drawButton(sf::RenderTarget& target, const sf::Font& font,
		const sf::Vector2f& mouse) {
		btn.draw(target, mouse);
		bool hov = btn.hit(mouse);

		sf::Text label = Theme::text(L"МУЗЫКА", font, 18,
			hov ? Theme::ACCENT : Theme::TEXT);
		Theme::center(label, btn.pos.x + btn.size.x / 2.f, btn.pos.y + 16.f);
		target.draw(label);

		std::wstring sub = UserMusic::active(subject) ? L"мой трек"
			: (hasDefault() ? L"по умолчанию" : L"выключена");
		sf::Text s = Theme::text(sub, font, 13, Theme::TEXT_DIM);
		Theme::center(s, btn.pos.x + btn.size.x / 2.f, btn.pos.y + 48.f);
		target.draw(s);
	}

	// ---------- Обработка события ----------
	// true — событие поглощено (нужно continue в цикле pollEvent).
	// canOpen — можно ли открывать кнопку (нет открытого вопроса/работы).
	bool handle(const sf::Event& ev, const sf::Vector2f& mouse,
		sf::RenderWindow& win, bool canOpen) {
		if (open) {
			if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape) {
				open = false;
				return true;
			}
			if (ev.type == sf::Event::MouseButtonPressed &&
				ev.mouseButton.button == sf::Mouse::Left) {
				if (closeRect().contains(mouse) || !cardRect().contains(mouse)) {
					open = false;
					return true;
				}
				if (pickRect().contains(mouse)) {
					std::wstring chosen = openMusicFileDialog(win.getSystemHandle());
					if (!chosen.empty()) {
						if (UserMusic::play(subject, chosen)) {
							error.clear();
							for (sf::Music* m : builtins) m->stop();
						}
						else {
							error = L"Не удалось открыть этот файл";
						}
					}
					return true;
				}
				if (defRect().contains(mouse) && UserMusic::active(subject)) {
					UserMusic::reset(subject);
					error.clear();
					if (hasDefault()) builtins.front()->play();
					return true;
				}
			}
			return true; //Пока окно открыто — глотаем всё остальное
		}
		if (canOpen && ev.type == sf::Event::MouseButtonPressed &&
			ev.mouseButton.button == sf::Mouse::Left && btn.hit(mouse)) {
			open = true;
			error.clear();
			return true;
		}
		return false;
	}

	// ---------- Модальное окно поверх экрана дисциплины ----------
	void drawModal(sf::RenderTarget& target, const sf::Font& font,
		const sf::Vector2f& mouse) const {
		//Экран «уходит» назад
		sf::RectangleShape dim(sf::Vector2f(Theme::WIN_W, Theme::WIN_H));
		dim.setFillColor(sf::Color(5, 8, 18, 200));
		target.draw(dim);

		sf::Vector2f p = pos();
		Theme::glow(target, p.x + W / 2.f, p.y + H / 2.f, W * 0.8f,
			sf::Color(56, 104, 190, 55));
		Theme::roundRect(target, p.x, p.y, W, H, 22.f,
			Theme::mix(Theme::PANEL, sf::Color(255, 255, 255), 0.07f),
			Theme::mix(Theme::PANEL, Theme::BG_BOTTOM, 0.35f),
			Theme::PANEL_BORDER, 1.5f, true);
		Theme::snowflake(target, p.x + 44.f, p.y + 40.f, 13.f, Theme::SNOW, 120.f);
		Theme::snowflake(target, p.x + W - 44.f, p.y + 40.f, 13.f, Theme::SNOW, 120.f);

		sf::Text head = Theme::text(L"МУЗЫКА НА ФОНЕ", font, 16, Theme::ACCENT);
		Theme::center(head, p.x + W / 2.f, p.y + 32.f);
		target.draw(head);

		Theme::roundRect(target, p.x + 46.f, p.y + 74.f, W - 92.f, 1.5f, 1.f,
			sf::Color(255, 255, 255, 45), sf::Color(255, 255, 255, 45),
			sf::Color::Transparent, 0.f, false);

		//Текущее состояние: свой трек, ошибка или музыка по умолчанию
		std::wstring state;
		if (!error.empty()) state = error;
		else if (UserMusic::active(subject))
			state = L"Сейчас играет: " + UserMusic::fileName(UserMusic::pathOf(subject));
		else
			state = hasDefault() ? L"Сейчас: музыка по умолчанию" : L"Сейчас: музыка выключена";
		sf::Text st = Theme::text(state, font, 15,
			error.empty() ? Theme::TEXT_DIM : Theme::BAD);
		Theme::center(st, p.x + W / 2.f, p.y + 110.f);
		target.draw(st);

		auto drawBtn = [&](const sf::FloatRect& r, const std::wstring& lbl, bool enabled) {
			Theme::Button b(r.left, r.top, r.width, r.height, 14.f);
			b.enabled = enabled;
			b.draw(target, mouse);
			bool hov = enabled && r.contains(mouse);
			sf::Text t = Theme::text(lbl, font, 17,
				!enabled ? Theme::TEXT_DIM : (hov ? Theme::ACCENT : Theme::TEXT));
			Theme::center(t, r.left + r.width / 2.f, r.top + 16.f);
			target.draw(t);
		};

		//Свой файл
		drawBtn(pickRect(), L"Выбрать свой файл…", true);

		//Вернуть встроенную музыку
		drawBtn(defRect(), L"Вернуть по умолчанию", UserMusic::active(subject));

		sf::Text hint = Theme::text(L"Esc — закрыть окно", font, 13, Theme::TEXT_DIM);
		Theme::center(hint, p.x + W / 2.f, p.y + H - 96.f);
		target.draw(hint);

		//Закрыть
		drawBtn(closeRect(), L"Закрыть", true);
	}
};

#endif // MUSICPANEL_H
