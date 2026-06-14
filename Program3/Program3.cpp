#include <windows.h>
#include <iostream>
#include <tchar.h>
#include <tlhelp32.h>
#include <string>
#include <clocale>

#define LAUNCH_PROCESS_NOW(lpAppName, lpCmdLine, pStartupInfo, pProcessInfo) \
    CreateProcess(                                                           \
        lpAppName, lpCmdLine, NULL, NULL, FALSE,                             \
        0,                                                                   \
        NULL, NULL, pStartupInfo, pProcessInfo                               \
    )

void PrintProcessModules(DWORD processID) {
    HANDLE hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processID);

    if (hModuleSnap == INVALID_HANDLE_VALUE) {
        std::wcout << L"  [Доступ до списку DLL обмежено системою]" << std::endl;
        return;
    }

    MODULEENTRY32 me32;
    me32.dwSize = sizeof(MODULEENTRY32);

    if (Module32First(hModuleSnap, &me32)) {
        std::wcout << L"  Завантажені DLL-бібліотеки:" << std::endl;
        int dllCount = 0;
        do {
            std::wstring modName(me32.szModule);
            if (modName.size() > 4 && modName.substr(modName.size() - 4) == L".dll") {
                std::wcout << L"    -> " << me32.szModule << std::endl;
                dllCount++;
            }
        } while (Module32Next(hModuleSnap, &me32)); 

        if (dllCount == 0) {
            std::wcout << L"    [Динамічних бібліотек .dll не виявлено]" << std::endl;
        }
    }

    CloseHandle(hModuleSnap);
}

void ListSystemProcesses() {
    HANDLE hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hProcessSnap == INVALID_HANDLE_VALUE) {
        std::wcout << L"Помилка: Не вдалося створити знімок системних процесів." << std::endl;
        return;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hProcessSnap, &pe32)) {
        std::wcout << L"Помилка: Не вдалося зчитати дані першого процесу." << std::endl;
        CloseHandle(hProcessSnap);
        return;
    }

    std::wcout << L"\n======================= СИСТЕМНИЙ МОНІТОР ПРОЦЕСІВ =======================" << std::endl;

    do {
        std::wcout << L"\nНазва процесу: " << pe32.szExeFile << std::endl;
        std::wcout << L"  Ідентифікатор (PID): " << pe32.th32ProcessID << std::endl;
        std::wcout << L"  Кількість активних потоків: " << pe32.cntThreads << std::endl;

        PrintProcessModules(pe32.th32ProcessID);

    } while (Process32Next(hProcessSnap, &pe32)); 

    CloseHandle(hProcessSnap);
    std::wcout << L"\n==========================================================================" << std::endl;
}

int _tmain() {
    _wsetlocale(LC_ALL, L"Ukrainian");

    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    TCHAR prog1[] = _T("Program1.exe");

    std::wcout << L"[Диспетчер] Запуск першої програми (Program1.exe)..." << std::endl;

    if (LAUNCH_PROCESS_NOW(NULL, prog1, &si, &pi)) {
        std::wcout << L"[Диспетчер] Program1 успішно запущена. Очікування завершення її роботи..." << std::endl;

        WaitForSingleObject(pi.hProcess, INFINITE);

        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        std::wcout << L"[Диспетчер] Програма 1 повністю завершила роботу.\n" << std::endl;
    }
    else {
        std::wcout << L"[Диспетчер] Помилка: Не вдалося знайти або запустити файл \"Program1.exe\"." << std::endl;
        std::wcout << L"Переконайтеся, що ви скомпілювали Program1 і поклали її поруч із цим файлом." << std::endl;
    }

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    TCHAR prog2[] = _T("Program2.exe");

    std::wcout << L"[Диспетчер] Запуск другої програми (Program2.exe)..." << std::endl;

    if (LAUNCH_PROCESS_NOW(NULL, prog2, &si, &pi)) {
        std::wcout << L"[Диспетчер] Program2 успішно запущена. Очікування виконання аналізу файлів..." << std::endl;

        WaitForSingleObject(pi.hProcess, INFINITE);

        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        std::wcout << L"[Диспетчер] Програма 2 повністю завершила роботу.\n" << std::endl;
    }
    else {
        std::wcout << L"[Диспетчер] Помилка: Не вдалося знайти або запустити файл \"Program2.exe\"." << std::endl;
    }

    std::wcout << L"[Диспетчер] Перехід до сканування операційної системи..." << std::endl;
    ListSystemProcesses();

    std::wcout << L"\nРоботу головного диспетчера завершено." << std::endl;
    std::wcout << L"Зараз ви можете прокрутити консоль вгору та подивится." << std::endl;
    std::wcout << L"Після завершення натисніть [Enter] для виходу з програми...";

    std::cin.get();
    return 0;
}