#pragma once
#ifndef FILEDIALOG_H
#define FILEDIALOG_H

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <string>

//---------------------------------------------------------------------------
// Системный диалог выбора музыкального файла (Windows).
// Возвращает полный путь к файлу или пустую строку, если отменено.
//---------------------------------------------------------------------------
inline std::wstring openMusicFileDialog(HWND owner) {
	wchar_t file[MAX_PATH] = L"";

	OPENFILENAMEW ofn{};
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = owner;
	ofn.lpstrFile = file;
	ofn.nMaxFile = MAX_PATH;
	ofn.lpstrFilter =
		L"Музыка (*.mp3;*.ogg;*.wav;*.flac)\0*.mp3;*.ogg;*.wav;*.flac\0"
		L"Все файлы (*.*)\0*.*\0";
	ofn.nFilterIndex = 1;
	ofn.lpstrTitle = L"Выберите фоновую музыку";
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

	if (GetOpenFileNameW(&ofn) && file[0] != L'\0') return file;
	return L"";
}

#endif // FILEDIALOG_H
