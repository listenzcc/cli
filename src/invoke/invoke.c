// file: src/invoke/invoke.c

#include <stdio.h>
#include <windows.h>
#include "inspect/inspect.h"
#include "invoke/invoke.h"
#include "string/string.h"
#include "const.h"

int win_execute_cmdline(const char *cmdline)
{
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    const BOOL inherit_handles = TRUE; // Set to TRUE if you want the child process to inherit handles from the parent process.

    if (!CreateProcessA(NULL, (LPSTR)cmdline, NULL, NULL, inherit_handles, 0, NULL, NULL, &si, &pi))
    {
        char msg[512];
        snprintf(msg, sizeof(msg), "启动 cmd 失败，错误码 %lu", GetLastError());
        MessageBoxA(NULL, msg, "错误", MB_ICONERROR);
        return 1;
    }

    // Wait for the command to finish executing
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}

void win_mk_cmdline(char *cmdline, size_t cmdline_size, const char *command, const char *args, const char *cd)
{
    snprintf(cmdline, cmdline_size, "cmd.exe /c cd /d \"%s\" && cd && echo %s %s && %s %s", cd, command, args, command, args);
    _trim(cmdline);
}