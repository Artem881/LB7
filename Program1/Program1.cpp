#include <windows.h>
#include <iostream>
#include <fstream>
#include <tchar.h>
#include <clocale> 
#include "Macros.h"

int _tmain() {
    _wsetlocale(LC_ALL, L"Ukrainian");

    CreateDirectory(_T("C:\\LabData"), NULL);

    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    TCHAR notepadPath[] = _T("C:\\Windows\\System32\\notepad.exe");

    std::wcout << L"[Програма 1] Запуск текстового редактора Блокнот..." << std::endl;
    if (LAUNCH_PROCESS_NOW(NULL, notepadPath, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        std::wcout << L"[Програма 1] Блокнот закрито користувачем." << std::endl;
    }
    else {
        std::wcout << L"[Програма 1] Не вдалося запустити Блокнот. Помилка: " << GetLastError() << std::endl;
    }

    std::ofstream asciiFile("C:\\LabData\\file_ascii.txt");
    if (asciiFile.is_open()) {
        asciiFile << "Hello World from ASCII!\nThis is the second line.\nShort line.";
        asciiFile.close();
        std::wcout << L"[Програма 1] Файл ASCII успішно створено." << std::endl;
    }

    std::ofstream unicodeFile("C:\\LabData\\file_unicode.txt", std::ios::binary);
    if (unicodeFile.is_open()) {
        unsigned char bom[2] = { 0xFF, 0xFE };
        unicodeFile.write((char*)bom, 2);
        const wchar_t* text = L"Привіт Світ з UNICODE!\nЦе другий рядок тексту.\nКороткий рядок.";
        unicodeFile.write((char*)text, wcslen(text) * sizeof(wchar_t));
        unicodeFile.close();
        std::wcout << L"[Програма 1] Файл UNICODE успішно створено." << std::endl;
    }

    return 0;
}