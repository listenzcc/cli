// file: src/invoke/invoke.c

#include <stdio.h>
#include <windows.h>
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

int invoke_command(const char *command, const char *args, const char *cd)
{
    printf("Invoking command:[%s] with arguments:[%s] on [%s]\n", command, args, cd);

    char cmdline[MAX_COMMAND_LINE_LENGTH];
    snprintf(cmdline, sizeof(cmdline), "cmd.exe /c cd /d \"%s\" && cd && %s %s", cd, command, args);
    _trim(cmdline);

    printf("Executing command:[%s]\n", cmdline);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcessA(NULL, cmdline, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
    {
        char msg[512];
        snprintf(msg, sizeof(msg), "启动 cmd 失败，错误码 %lu", GetLastError());
        MessageBoxA(NULL, msg, "错误", MB_ICONERROR);
        return 1;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}
