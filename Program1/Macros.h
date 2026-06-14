#pragma once
#include <windows.h>

#define LAUNCH_PROCESS_NOW(lpAppName, lpCmdLine, pStartupInfo, pProcessInfo) \
    CreateProcess(                                                           \
        lpAppName, lpCmdLine, NULL, NULL, FALSE,                             \
        0,                                                                   \
        NULL, NULL, pStartupInfo, pProcessInfo                               \
    )

#define LAUNCH_PROCESS_SUSPENDED(lpAppName, lpCmdLine, pStartupInfo, pProcessInfo) \
    CreateProcess(                                                                 \
        lpAppName, lpCmdLine, NULL, NULL, FALSE,                                   \
        CREATE_SUSPENDED,                                                          \
        NULL, NULL, pStartupInfo, pProcessInfo                                     \
    )