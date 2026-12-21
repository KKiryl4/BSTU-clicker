#pragma once
#ifndef THEME_H
#define THEME_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

//---------------------------------------------------------------------------
// Единая тема оформления BSTU LIFE v2
// Все цвета, скруглённые кнопки, панели, прогресс-бары и фон берутся отсюда,
// чтобы главный экран и дисциплины выглядели одинаково и аккуратно.
//---------------------------------------------------------------------------
namespace Theme {

	// ---------- Палитра ----------
	const sf::Color BG_TOP(8, 12, 26);                 // верх фона
	const sf::Color BG_BOTTOM(22, 29, 54);             // низ фона
	const sf::Color GLOW_COOL(56, 104, 190, 70);       // холодное свечение (сверху слева)
	const sf::Color GLOW_WARM(240, 196, 64, 45);       // тёплое свечение (снизу справа)

	const sf::Color PANEL(27, 36, 64, 242);            // панель / карточка
	const sf::Color PANEL_BORDER(96, 122, 182, 150);   // обводка панели

	const sf::Color BTN_TOP(38, 64, 118);              // кнопка (верх)
	const sf::Color BTN_BOTTOM(24, 42, 84);            // кнопка (низ)
	const sf::Color BTN_HOVER_TOP(62, 102, 174);       // кнопка при наведении (верх)
	const sf::Color BTN_HOVER_BOTTOM(40, 70, 130);     // кнопка при наведении (низ)

	const sf::Color BTN_DARK_TOP(30, 42, 78);          // приглушённая кнопка (верх)
	const sf::Color BTN_DARK_BOTTOM(20, 29, 56);       // приглушённая кнопка (низ)

	const sf::Color ACCENT(240, 196, 64);              // золото БГТУ
	const sf::Color ACCENT_SOFT(240, 196, 64, 70);     // золото, полупрозрачное
	const sf::Color TEXT(240, 243, 250);               // основной текст
	const sf::Color TEXT_DIM(166, 179, 206);           // второстепенный текст
	const sf::Color OK(74, 201, 140);                  // успех
	const sf::Color OK_SOFT(74, 201, 140, 60);
	const sf::Color BAD(242, 108, 120);                // ошибка
	const sf::Color BAD_SOFT(242, 108, 120, 60);

	// ---------- Новогодняя палитра ----------
	const sf::Color XMAS_RED(214, 62, 70);             // ёлочный красный
	const sf::Color XMAS_GREEN(46, 148, 92);           // ёлочный зелёный
	const sf::Color XMAS_BLUE(96, 150, 235);           // игрушечный синий
	const sf::Color XMAS_GOLD(246, 200, 70);           // золото гирлянды
	const sf::Color SNOW(232, 242, 255);               // снег

	const sf::Color INPUT_BG(16, 23, 44, 245);         // поле ввода
	const sf::Color TRACK(255, 255, 255, 26);          // дорожка прогресса

	const float WIN_W = 1000.f;
	const float WIN_H = 800.f;

	// ---------- Цветовые утилиты ----------
	inline sf::Color mix(const sf::Color& a, const sf::Color& b, float t) {
		t = std::clamp(t, 0.f, 1.f);
		return sf::Color(
			static_cast<sf::Uint8>(a.r + (b.r - a.r) * t),
			static_cast<sf::Uint8>(a.g + (b.g - a.g) * t),
			static_cast<sf::Uint8>(a.b + (b.b - a.b) * t),
			static_cast<sf::Uint8>(a.a + (b.a - a.a) * t));
	}

	inline sf::Color lighten(const sf::Color& c, float k) {
		return mix(c, sf::Color(255, 255, 255), k);
	}

	// ---------- Текст ----------
	inline sf::Text text(const std::wstring& str, const sf::Font& font,
		unsigned size, const sf::Color& color = TEXT) {
		sf::Text t(str, font, size);
		t.setFillColor(color);
		t.setLetterSpacing(1.05f);
		return t;
	}

	// Центрирование текста по горизонтали относительно точки cx.
	// Используем локальные границы, иначе при повторном вызове текст «уезжает».
	inline void center(sf::Text& t, float cx, float y) {
		sf::FloatRect lb = t.getLocalBounds();
		t.setPosition(cx - lb.width / 2.f - lb.left, y);
	}

	// ---------- Геометрия скруглённого прямоугольника ----------
	inline std::vector<sf::Vector2f> roundPoints(float w, float h, float r) {
		r = std::clamp(r, 0.f, std::min(w, h) / 2.f);
		const int seg = 12;
		std::vector<sf::Vector2f> pts;
		auto arc = [&](float cx, float cy, float a0, float a1) {
			for (int i = 0; i <= seg; ++i) {
				float a = a0 + (a1 - a0) * (static_cast<float>(i) / seg);
				pts.push_back(sf::Vector2f(cx + std::cos(a) * r, cy + std::sin(a) * r));
			}
		};
		const float PI = 3.14159265358979f;
		pts.push_back(sf::Vector2f(r, 0.f));
		arc(w - r, r, -PI / 2.f, 0.f);          // верхний правый угол
		arc(w - r, h - r, 0.f, PI / 2.f);       // нижний правый угол
		arc(r, h - r, PI / 2.f, PI);            // нижний левый угол
		arc(r, r, PI, 3.f * PI / 2.f);          // верхний левый угол
		return pts;
	}

	// Заливка вертикальным градиентом (веерная триангуляция; отсечения граней
	// в SFML 2.x нет, поэтому порядок обхода вершин не важен).
	inline sf::VertexArray gradientFill(float w, float h, float r,
		const sf::Color& top, const sf::Color& bottom) {
		std::vector<sf::Vector2f> pts = roundPoints(w, h, r);
		sf::VertexArray v(sf::TrianglesFan, pts.size() + 1);
		v[0].position = sf::Vector2f(w / 2.f, h / 2.f);
		v[0].color = mix(top, bottom, 0.5f);
		for (std::size_t i = 0; i < pts.size(); ++i) {
			v[i + 1].position = pts[i];
			v[i + 1].color = mix(top, bottom, std::clamp(pts[i].y / std::max(h, 1.f), 0.f, 1.f));
		}
		return v;
	}

	// Основной рисователь: тень + рамка + градиентная заливка.
	inline void roundRect(sf::RenderTarget& target, float x, float y, float sw, float sh,
		float r, const sf::Color& top, const sf::Color& bottom,
		const sf::Color& border = sf::Color::Transparent, float thickness = 0.f,
		bool shadow = true) {
		if (shadow) {
			sf::ConvexShape s;
			std::vector<sf::Vector2f> p = roundPoints(sw, sh, r);
			s.setPointCount(p.size());
			for (std::size_t i = 0; i < p.size(); ++i) s.setPoint(i, p[i]);
			s.setFillColor(sf::Color(0, 0, 0, 110));
			s.setPosition(x + 3.f, y + 6.f);
			target.draw(s);
		}
		if (thickness > 0.f && border.a > 0) {
			sf::ConvexShape b;
			std::vector<sf::Vector2f> p = roundPoints(sw + 2.f * thickness,
				sh + 2.f * thickness, r + thickness);
			b.setPointCount(p.size());
			for (std::size_t i = 0; i < p.size(); ++i) b.setPoint(i, p[i]);
			b.setFillColor(border);
			b.setPosition(x - thickness, y - thickness);
			target.draw(b);
		}
		sf::VertexArray fill = gradientFill(sw, sh, r, top, bottom);
		sf::Transform t;
		t.translate(x, y);
		target.draw(fill, t);
	}

	// ---------- Свечения ----------
	inline const sf::Texture& glowTexture() {
		static sf::Texture tex = [] {
			const int N = 128;
			sf::Image img;
			img.create(N, N, sf::Color::Transparent);
			for (int y = 0; y < N; ++y) {
				for (int x = 0; x < N; ++x) {
					float dx = (x - N / 2.f) / (N / 2.f);
					float dy = (y - N / 2.f) / (N / 2.f);
					float d = std::sqrt(dx * dx + dy * dy);
					float a = std::max(0.f, 1.f - d);
					a = a * a * a; // мягкое затухание к краям
					img.setPixel(x, y, sf::Color(255, 255, 255,
						static_cast<sf::Uint8>(a * 255.f)));
				}
			}
			sf::Texture t;
			t.loadFromImage(img);
			return t;
		}();
		return tex;
	}

	inline void glow(sf::RenderTarget& target, float cx, float cy, float r, const sf::Color& c) {
		sf::Sprite s(glowTexture());
		s.setOrigin(64.f, 64.f);
		s.setPosition(cx, cy);
		s.setScale(r / 64.f, r / 64.f);
		s.setColor(c);
		target.draw(s);
	}

	// ---------- Фон окна ----------
	inline void begin(sf::RenderTarget& target) {
		target.clear(sf::Color::Transparent);

		sf::VertexArray v(sf::Quads, 4);
		v[0].position = sf::Vector2f(0.f, 0.f);
		v[1].position = sf::Vector2f(WIN_W, 0.f);
		v[2].position = sf::Vector2f(WIN_W, WIN_H);
		v[3].position = sf::Vector2f(0.f, WIN_H);
		v[0].color = BG_TOP;
		v[1].color = BG_TOP;
		v[2].color = BG_BOTTOM;
		v[3].color = BG_BOTTOM;
		target.draw(v);

		glow(target, 60.f, 40.f, 460.f, GLOW_COOL);
		glow(target, 950.f, 780.f, 420.f, GLOW_WARM);
	}

	// ---------- Снегопад (мягкие хлопья) ----------
	struct Snowfield {
		struct Flake { float x, y, r, speed, drift, alpha; };
		std::vector<Flake> flakes;
		sf::Clock clk;
		float last = 0.f;

		explicit Snowfield(int n = 75) {
			flakes.reserve(n);
			for (int i = 0; i < n; ++i) {
				Flake f;
				f.x = static_cast<float>(std::rand() % 1000);
				f.y = static_cast<float>(std::rand() % 800);
				f.r = 2.5f + static_cast<float>(std::rand() % 45) / 10.f;
				f.speed = 22.f + static_cast<float>(std::rand() % 500) / 10.f;
				f.drift = (static_cast<float>(std::rand() % 200) - 100) / 100.f;
				f.alpha = 80.f + static_cast<float>(std::rand() % 140);
				flakes.push_back(f);
			}
		}

		void tick(sf::RenderTarget& target) {
			float t = clk.getElapsedTime().asSeconds();
			float dt = std::min(t - last, 0.05f);
			last = t;
			for (auto& f : flakes) {
				f.y += f.speed * dt;
				f.x += (f.drift * 24.f + std::sin(t * 0.7f + f.y * 0.01f) * 8.f) * dt;
				if (f.y > WIN_H + 10.f) {
					f.y = -10.f;
					f.x = static_cast<float>(std::rand() % 1000);
				}
				if (f.x < -10.f) f.x = WIN_W + 10.f;
				else if (f.x > WIN_W + 10.f) f.x = -10.f;

				sf::Sprite s(glowTexture());
				s.setOrigin(64.f, 64.f);
				s.setPosition(f.x, f.y);
				s.setScale(f.r * 1.7f / 64.f, f.r * 1.7f / 64.f);
				s.setColor(sf::Color(SNOW.r, SNOW.g, SNOW.b,
					static_cast<sf::Uint8>(f.alpha)));
				target.draw(s);
			}
		}
	};

	// ---------- Гирлянда с мерцающими лампочками ----------
	inline float garlandY(float u, float y0, float sag, int swags) {
		return y0 + sag * std::fabs(std::sin(3.14159265f * u * swags));
	}

	inline void garland(sf::RenderTarget& target, float x0, float x1, float y0,
		float sag, int swags = 3) {
		static sf::Clock clk;
		float t = clk.getElapsedTime().asSeconds();
		const sf::Color cols[4] = { XMAS_RED, XMAS_GOLD, XMAS_GREEN, XMAS_BLUE };

		//Провод
		sf::VertexArray wire(sf::LineStrip, 61);
		for (int i = 0; i <= 60; ++i) {
			float u = i / 60.f;
			wire[i].position = sf::Vector2f(x0 + (x1 - x0) * u,
				garlandY(u, y0, sag, swags));
			wire[i].color = sf::Color(130, 150, 180, 200);
		}
		target.draw(wire);

		//Лампочки
		int idx = 0;
		for (float x = x0 + 30.f; x <= x1 - 10.f; x += 54.f, ++idx) {
			float u = (x - x0) / (x1 - x0);
			float y = garlandY(u, y0, sag, swags);
			float tw = 0.55f + 0.45f * std::sin(t * 3.f + idx * 1.9f);
			const sf::Color& c = cols[idx % 4];

			glow(target, x, y + 9.f, 28.f,
				sf::Color(c.r, c.g, c.b, static_cast<sf::Uint8>(100 * tw)));

			sf::RectangleShape sock(sf::Vector2f(5.f, 5.f));
			sock.setOrigin(2.5f, 0.f);
			sock.setPosition(x, y + 1.f);
			sock.setFillColor(sf::Color(78, 92, 120));
			target.draw(sock);

			sf::CircleShape bulb(4.5f);
			bulb.setOrigin(4.5f, 4.5f);
			bulb.setPosition(x, y + 9.f);
			bulb.setFillColor(mix(c, sf::Color::White, 0.2f + 0.35f * tw));
			bulb.setOutlineThickness(1.f);
			bulb.setOutlineColor(sf::Color(255, 255, 255,
				static_cast<sf::Uint8>(60 + 90 * tw)));
			target.draw(bulb);
		}
	}

	// ---------- Снежинка ----------
	inline void snowflake(sf::RenderTarget& target, float cx, float cy, float r,
		const sf::Color& c, float alpha = 255.f) {
		sf::Color col = c;
		col.a = static_cast<sf::Uint8>(std::clamp(alpha, 0.f, 255.f));

		glow(target, cx, cy, r * 2.4f,
			sf::Color(col.r, col.g, col.b, static_cast<sf::Uint8>(col.a * 0.35f)));

		sf::VertexArray v(sf::Lines, 36);
		int k = 0;
		const float PI = 3.14159265f;
		auto put = [&](float x1, float y1, float x2, float y2) {
			v[k].position = sf::Vector2f(cx + x1, cy + y1); v[k].color = col; ++k;
			v[k].position = sf::Vector2f(cx + x2, cy + y2); v[k].color = col; ++k;
		};
		for (int i = 0; i < 6; ++i) {
			float a = i * PI / 3.f;
			put(0.f, 0.f, std::cos(a) * r, std::sin(a) * r);
			float bx = std::cos(a) * r * 0.55f, by = std::sin(a) * r * 0.55f;
			float bl = r * 0.38f;
			put(bx, by, bx + std::cos(a + 0.85f) * bl, by + std::sin(a + 0.85f) * bl);
			put(bx, by, bx + std::cos(a - 0.85f) * bl, by + std::sin(a - 0.85f) * bl);
		}
		target.draw(v);
		target.draw(v, sf::Transform().translate(1.f, 1.f)); //утолщение штриха
	}

	// ---------- Новогодний фон: ночь, снег, гирлянда ----------
	inline void festive(sf::RenderTarget& target, float sag = 9.f) {
		begin(target);
		static Snowfield snow;
		snow.tick(target);
		garland(target, -20.f, 1020.f, 1.f, sag, 3);
	}

	// ---------- Кнопка ----------
	struct Button {
		sf::Vector2f pos = { 0.f, 0.f };
		sf::Vector2f size = { 100.f, 50.f };
		float radius = 14.f;
		bool enabled = true;

		Button() = default;
		Button(float x, float y, float w, float h, float r = 14.f)
			: pos(x, y), size(w, h), radius(r) {}

		sf::FloatRect bounds() const { return sf::FloatRect(pos, size); }
		bool hit(const sf::Vector2f& p) const { return bounds().contains(p); }

		// Рисует кнопку; при наведении курсора — подсветка и золотое свечение.
		void draw(sf::RenderTarget& target, const sf::Vector2f& mouse,
			const sf::Color& top = BTN_TOP, const sf::Color& bottom = BTN_BOTTOM,
			const sf::Color& border = ACCENT, float thickness = 2.f) const {
			bool hov = enabled && hit(mouse);
			if (hov) {
				glow(target, pos.x + size.x / 2.f, pos.y + size.y / 2.f,
					std::max(size.x, size.y) * 0.9f, ACCENT_SOFT);
			}
			sf::Color t = enabled ? top : BTN_DARK_TOP;
			sf::Color b = enabled ? bottom : BTN_DARK_BOTTOM;
			sf::Color bd = enabled ? border : sf::Color(120, 132, 160, 140);
			if (hov) {
				t = BTN_HOVER_TOP;
				b = BTN_HOVER_BOTTOM;
			}
			roundRect(target, pos.x, pos.y, size.x, size.y, radius, t, b, bd, thickness, true);
		}
	};

	// ---------- Панель ----------
	inline void panel(sf::RenderTarget& target, float x, float y, float pw, float ph, float r = 16.f) {
		roundRect(target, x, y, pw, ph, r,
			mix(PANEL, sf::Color(255, 255, 255), 0.05f),
			mix(PANEL, BG_BOTTOM, 0.45f),
			PANEL_BORDER, 1.5f, true);
	}

	// Центральная карточка (вопрос / лабораторная)
	inline sf::Vector2f cardPos(float w, float h) {
		return sf::Vector2f((WIN_W - w) / 2.f, (WIN_H - h) / 2.f - 10.f);
	}

	inline void card(sf::RenderTarget& target, float cw = 720.f, float ch = 400.f) {
		sf::Vector2f p = cardPos(cw, ch);
		glow(target, p.x + cw / 2.f, p.y + ch / 2.f, cw * 0.75f, sf::Color(56, 104, 190, 45));
		roundRect(target, p.x, p.y, cw, ch, 22.f,
			mix(PANEL, sf::Color(255, 255, 255), 0.06f),
			mix(PANEL, BG_BOTTOM, 0.4f),
			PANEL_BORDER, 1.5f, true);
		//Новогодние снежинки по углам карточки
		snowflake(target, p.x + 42.f, p.y + 34.f, 13.f, SNOW, 110.f);
		snowflake(target, p.x + cw - 42.f, p.y + 34.f, 13.f, SNOW, 110.f);
	}

	// ---------- Прогресс-бар ----------
	inline void progress(sf::RenderTarget& target, float x, float y, float pw, float ph,
		float ratio, const sf::Color& fillTop = ACCENT,
		const sf::Color& fillBottom = mix(ACCENT, sf::Color(198, 138, 18), 0.55f)) {
		ratio = std::clamp(ratio, 0.f, 1.f);
		float r = ph / 2.f;
		roundRect(target, x, y, pw, ph, r, TRACK, TRACK,
			sf::Color(255, 255, 255, 30), 1.f, false);
		if (ratio > 0.004f) {
			float fw = std::max(ph, pw * ratio);
			roundRect(target, x, y, fw, ph, r, fillTop, fillBottom,
				sf::Color(255, 255, 255, 55), 1.f, false);
		}
	}

	// ---------- Плашка-статус (например, «СДАНО») ----------
	inline void badge(sf::RenderTarget& target, float cx, float y, const std::wstring& label,
		const sf::Font& font, const sf::Color& c) {
		sf::Text t = text(label, font, 13, sf::Color(24, 32, 40));
		sf::FloatRect b = t.getGlobalBounds();
		float pw = b.width + 24.f;
		float ph = 24.f;
		roundRect(target, cx - pw / 2.f, y, pw, ph, ph / 2.f,
			lighten(c, 0.25f), mix(c, sf::Color::Black, 0.2f),
			sf::Color(255, 255, 255, 90), 1.f, false);
		t.setPosition(cx - b.width / 2.f - b.left, y + (ph - b.height) / 2.f - 1.f);
		target.draw(t);
	}

	// ---------- Панель прогресса дисциплины ----------
	// Крупный счётчик очков, полоса подготовленности и статусы работ.
	inline void statsPanel(sf::RenderTarget& target, const sf::Font& font,
		int value, int done, int total, const std::wstring& kind) {
		panel(target, 40.f, 96.f, 616.f, 354.f, 18.f);

		sf::Text t = text(L"ПРОГРЕСС ДИСЦИПЛИНЫ", font, 14, ACCENT);
		center(t, 348.f, 116.f);
		target.draw(t);

		//Новогодняя снежинка в углу панели
		snowflake(target, 612.f, 132.f, 13.f, SNOW, 100.f);

		sf::Text big = text(std::to_wstring(value), font, 46, ACCENT);
		big.setPosition(76.f, 150.f);
		target.draw(big);

		sf::Text unit = text(L"очков подготовленности", font, 15, TEXT_DIM);
		unit.setPosition(154.f, 180.f);
		target.draw(unit);

		progress(target, 76.f, 234.f, 340.f, 12.f, static_cast<float>(value) / 25.f);

		sf::Text d = text(kind + L" сдано: " + std::to_wstring(done) +
			L" из " + std::to_wstring(total), font, 15, TEXT);
		d.setPosition(76.f, 268.f);
		target.draw(d);

		for (int i = 0; i < total; ++i) {
			float dx = 82.f + i * 44.f;
			sf::CircleShape dot(8.f);
			dot.setPosition(dx, 304.f);
			dot.setFillColor(i < done ? OK : sf::Color(255, 255, 255, 45));
			dot.setOutlineThickness(2.f);
			dot.setOutlineColor(sf::Color(255, 255, 255, 80));
			target.draw(dot);

			sf::Text n = text(std::to_wstring(i + 1), font, 12, TEXT_DIM);
			center(n, dx + 8.f, 330.f);
			target.draw(n);
		}
	}

	// ---------- Пункт легенды ----------
	inline void legendItem(sf::RenderTarget& target, const sf::Font& font,
		float x, float y, const sf::Color& c, const std::wstring& label) {
		sf::CircleShape dot(7.f);
		dot.setPosition(x, y + 3.f);
		dot.setFillColor(c);
		dot.setOutlineThickness(1.5f);
		dot.setOutlineColor(sf::Color(255, 255, 255, 80));
		target.draw(dot);

		sf::Text t = text(label, font, 13, TEXT_DIM);
		t.setPosition(x + 26.f, y);
		target.draw(t);
	}

	// ---------- Окно-справка «Как играть» ----------
	// Модальное окно внутри уже открытого окна: рисуется поверх экрана
	// дисциплины и закрывается по Esc, кнопке «Закрыть» или клику мимо карточки.
	struct HelpWindow {
		float w = 620.f;
		float h = 560.f;

		sf::Vector2f pos() const {
			return sf::Vector2f((WIN_W - w) / 2.f, (WIN_H - h) / 2.f);
		}

		//Карточка справки
		bool cardHit(const sf::Vector2f& p) const {
			return sf::FloatRect(pos(), sf::Vector2f(w, h)).contains(p);
		}

		//Кнопка «Закрыть» внизу карточки
		sf::FloatRect closeRect() const {
			sf::Vector2f p = pos();
			return sf::FloatRect(p.x + w / 2.f - 95.f, p.y + h - 64.f, 190.f, 42.f);
		}

		bool closeHit(const sf::Vector2f& p) const {
			return closeRect().contains(p);
		}

		//Рисует затемнение фона и карточку поверх текущего экрана
		void draw(sf::RenderTarget& target, const sf::Font& font,
			const std::wstring& title, const std::wstring& body,
			const sf::Vector2f& mouse) const {
			//Экран «уходит» назад
			sf::RectangleShape dim(sf::Vector2f(WIN_W, WIN_H));
			dim.setFillColor(sf::Color(5, 8, 18, 200));
			target.draw(dim);

			sf::Vector2f p = pos();
			glow(target, p.x + w / 2.f, p.y + h / 2.f, w * 0.8f,
				sf::Color(56, 104, 190, 55));
			roundRect(target, p.x, p.y, w, h, 22.f,
				mix(PANEL, sf::Color(255, 255, 255), 0.07f),
				mix(PANEL, BG_BOTTOM, 0.35f),
				PANEL_BORDER, 1.5f, true);
			snowflake(target, p.x + 44.f, p.y + 40.f, 13.f, SNOW, 120.f);
			snowflake(target, p.x + w - 44.f, p.y + 40.f, 13.f, SNOW, 120.f);

			sf::Text head = text(title, font, 16, ACCENT);
			center(head, p.x + w / 2.f, p.y + 32.f);
			target.draw(head);

			roundRect(target, p.x + 46.f, p.y + 74.f, w - 92.f, 1.5f, 1.f,
				sf::Color(255, 255, 255, 45), sf::Color(255, 255, 255, 45),
				sf::Color::Transparent, 0.f, false);

			sf::Text txt = text(body, font, 15, TEXT);
			txt.setLineSpacing(1.5f);
			txt.setPosition(p.x + 46.f, p.y + 102.f);
			target.draw(txt);

			sf::Text hint = text(L"Esc — закрыть окно", font, 13, TEXT_DIM);
			center(hint, p.x + w / 2.f, p.y + h - 96.f);
			target.draw(hint);

			sf::FloatRect cb = closeRect();
			Button closeBtn(cb.left, cb.top, cb.width, cb.height, 12.f);
			closeBtn.draw(target, mouse);
			sf::Text label = text(L"Закрыть", font, 15, TEXT);
			center(label, cb.left + cb.width / 2.f, cb.top + 11.f);
			target.draw(label);
		}
	};

} // namespace Theme

#endif // THEME_H
