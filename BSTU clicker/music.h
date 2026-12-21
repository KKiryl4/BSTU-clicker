#pragma once
#ifndef MUSIC_H
#define MUSIC_H

#include <SFML/Audio.hpp>
#include <string>
#include <fstream>
#include <cstdio>

//---------------------------------------------------------------------------
// Пользовательская фоновая музыка: у каждого предмета — свой трек.
// Выбранный в дисциплине трек сохраняется для неё и запускается снова
// при следующем входе. «Вернуть по умолчанию» чистит трек предмета,
// и снова звучит музыка, встроенная в игру (или тишина, если её нет).
//---------------------------------------------------------------------------

//Идентификаторы дисциплин
enum SubjectId {
	SUBJ_OPI = 0,
	SUBJ_KAR,
	SUBJ_ALOWS,
	SUBJ_LINAL,
	SUBJ_OAIP,
	SUBJ_COUNT
};

struct UserMusic {

	//Трек живёт статически, поэтому звучит непрерывно внутри дисциплины
	static sf::Music& track() {
		static sf::Music m;
		return m;
	}

	//Пути выбранных файлов по предметам
	static std::wstring* paths() {
		static std::wstring p[SUBJ_COUNT];
		return p;
	}

	//Копии треков рядом с игрой (если прямое открытие не удалось)
	static std::wstring* temps() {
		static std::wstring p[SUBJ_COUNT];
		return p;
	}

	//Чей трек звучит сейчас (-1 — никого)
	static int& owner() {
		static int o = -1;
		return o;
	}

	static bool valid(int id) { return id >= 0 && id < SUBJ_COUNT; }
	static bool active(int id) { return valid(id) && !paths()[id].empty(); }
	static const std::wstring& pathOf(int id) { return paths()[id]; }

	//Имя файла без пути
	static std::wstring fileName(const std::wstring& p) {
		std::size_t pos = p.find_last_of(L"\\/");
		return (pos == std::wstring::npos) ? p : p.substr(pos + 1);
	}

	//Расширение файла (только безопасные символы, иначе .mp3)
	static std::wstring extension(const std::wstring& p) {
		std::size_t dot = p.find_last_of(L'.');
		std::size_t slash = p.find_last_of(L"\\/");
		if (dot == std::wstring::npos || (slash != std::wstring::npos && dot < slash))
			return L".mp3";
		std::wstring ext = p.substr(dot);
		if (ext.size() > 8) return L".mp3";
		for (wchar_t c : ext) {
			bool ok = (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
				(c >= L'0' && c <= L'9') || c == L'.';
			if (!ok) return L".mp3";
		}
		return ext;
	}

	//Широкий путь → UTF-8 (для sf::Music::openFromFile)
	static std::string toUtf8(const std::wstring& w) {
		std::string out;
		out.reserve(w.size() * 3);
		for (wchar_t c : w) {
			unsigned cp = static_cast<unsigned>(c);
			if (cp < 0x80) {
				out += static_cast<char>(cp);
			}
			else if (cp < 0x800) {
				out += static_cast<char>(0xC0 | (cp >> 6));
				out += static_cast<char>(0x80 | (cp & 0x3F));
			}
			else {
				out += static_cast<char>(0xE0 | (cp >> 12));
				out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
				out += static_cast<char>(0x80 | (cp & 0x3F));
			}
		}
		return out;
	}

	//Открыть сохранённый трек предмета (напрямую, затем — из копии)
	static bool openStored(int id) {
		if (!valid(id) || paths()[id].empty()) return false;
		if (track().openFromFile(toUtf8(paths()[id]))) return true;
		const std::wstring& t = temps()[id];
		if (!t.empty() && track().openFromFile(toUtf8(t))) return true;
		return false;
	}

	//Ставит трек на повтор и запускает
	static void start(int id, const std::wstring& p, const std::wstring& tmp) {
		const std::wstring old = temps()[id];
		if (!old.empty() && old != tmp) { //Подчищаем прошлую копию
			std::string narrow(old.begin(), old.end());
			std::remove(narrow.c_str());
		}
		paths()[id] = p;
		temps()[id] = tmp;
		track().setLoop(true);
		track().setVolume(30.f);
		track().play();
		owner() = id;
	}

	//Открывает свой трек для предмета: сначала напрямую, при неудаче — копия
	static bool play(int id, const std::wstring& p) {
		if (!valid(id) || p.empty()) return false;
		if (owner() != -1 && owner() != id) track().stop(); //Чужой трек

		if (track().openFromFile(toUtf8(p))) {
			start(id, p, L"");
			return true;
		}

		//Путь с кириллицей и т.п.: копируем под чистым ASCII-именем
		std::wstring tmpW = L"bstu_user_track_" + std::to_wstring(id) + extension(p);
		std::string tmp(tmpW.begin(), tmpW.end());
		{
			std::ifstream in(p, std::ios::binary);
			std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
			if (!in || !out) return false;
			out << in.rdbuf();
		}
		if (!track().openFromFile(tmp)) return false;
		start(id, p, tmpW);
		return true;
	}

	//Запустить сохранённый трек предмета (при входе в дисциплину)
	static void resume(int id) {
		if (!active(id)) return;
		if (owner() == id && track().getStatus() == sf::SoundSource::Playing) return;
		if (openStored(id)) {
			track().setLoop(true);
			track().setVolume(30.f);
			track().play();
			owner() = id;
		}
	}

	//Возврат к музыке по умолчанию для этого предмета
	static void reset(int id) {
		if (!valid(id)) return;
		if (owner() == id) {
			track().stop();
			owner() = -1;
		}
		if (!temps()[id].empty()) {
			std::string narrow(temps()[id].begin(), temps()[id].end());
			std::remove(narrow.c_str());
			temps()[id].clear();
		}
		paths()[id].clear();
	}

	//Остановить при выходе из дисциплины (в главном меню музыки нет)
	static void stop() {
		track().stop();
		owner() = -1;
	}
};

#endif // MUSIC_H
