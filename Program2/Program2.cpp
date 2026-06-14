#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <tchar.h>
#include <clocale> 

void AnalyzeAscii(const std::wstring& filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return;

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::string line;
    int lineCount = 0;
    std::wcout << L"\n--- Аналіз ASCII файлу: " << filePath << L" ---" << std::endl;
    std::wcout << L"Розмір файлу: " << size << L" байт" << std::endl;

    while (std::getline(file, line)) {
        lineCount++;
        std::wcout << L"Рядок " << lineCount << L" -> Довжина: " << line.length() << L" символів" << std::endl;
    }
    std::wcout << L"Всього рядків у ASCII файлі: " << lineCount << std::endl;
}

void AnalyzeUnicode(const std::wstring& filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return;

    std::streamsize size = file.tellg();
    file.seekg(2, std::ios::beg);

    std::vector<char> buffer((size_t)size - 2);
    file.read(buffer.data(), size - 2);
    file.close();

    std::wstring content(reinterpret_cast<wchar_t*>(buffer.data()), buffer.size() / sizeof(wchar_t));

    std::wcout << L"\n--- Аналіз UNICODE файлу: " << filePath << L" ---" << std::endl;
    std::wcout << L"Розмір файлу: " << size << L" байт (включаючи 2 байти маркеру BOM)" << std::endl;

    int lineCount = 0;
    std::wstring currentLine = L"";

    for (wchar_t ch : content) {
        if (ch == L'\n') {
            lineCount++;
            std::wcout << L"Рядок " << lineCount << L" -> Довжина: " << currentLine.length() << L" символів" << std::endl;
            currentLine.clear();
        }
        else if (ch != L'\r') {
            currentLine += ch;
        }
    }
    if (!currentLine.empty() || (!content.empty() && content.back() == L'\n')) {
        lineCount++;
        std::wcout << L"Рядок " << lineCount << L" -> Довжина: " << currentLine.length() << L" символів" << std::endl;
    }
    std::wcout << L"Всього рядків у UNICODE файлі: " << lineCount << std::endl;
}

void ProcessFile(const std::wstring& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::wcout << L"Помилка: Не вдалося знайти або відкрити файл за шляхом: " << path << std::endl;
        return;
    }

    unsigned char bom[2] = { 0 };
    file.read(reinterpret_cast<char*>(bom), 2);
    file.close();

    if (bom[0] == 0xFF && bom[1] == 0xFE) {
        AnalyzeUnicode(path);
    }
    else {
        AnalyzeAscii(path);
    }
}

int main() {
    _wsetlocale(LC_ALL, L"Ukrainian");

    if (SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS)) {
        std::wcout << L"[Програма 2] Успішно встановлено знижений пріоритет (Нижче середнього)." << std::endl;
    }
    else {
        std::wcout << L"[Програма 2] Помилка встановлення пріоритету. Код: " << GetLastError() << std::endl;
    }

    ProcessFile(L"C:\\LabData\\file_ascii.txt");
    ProcessFile(L"C:\\LabData\\file_unicode.txt");

    std::wcout << L"\n=====================================================================" << std::endl;
    std::wcout << L"Аналіз текстових структур завершено." << std::endl;
    std::wcout << L"Програма штучно зупинена. Зараз можна знайти її в Диспетчері завдань," << std::endl;
    std::wcout << L"Можна побачити пріорітет (\"Ниже среднего\")." << std::endl;
    std::wcout << L"Натисніть [Enter] у цьому вікні для виходу..." << std::endl;


    std::cin.get();
    return 0;
}