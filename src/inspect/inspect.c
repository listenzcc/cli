// file: src/inspect/inspect.c

#include <windows.h>
#include "inspect.h"

int fetch_exe_and_cwd(char *exe_path, int exe_size,
                      char *cwd_path, int cwd_size)
{
    DWORD exe_len;
    DWORD cwd_len;

    if (exe_path == NULL || cwd_path == NULL || exe_size <= 0 || cwd_size <= 0) {
        return 0;
    }

    exe_path[0] = '\0';
    cwd_path[0] = '\0';

    /* 获取当前进程 EXE 的完整路径。 */
    exe_len = GetModuleFileNameA(NULL, exe_path, (DWORD)exe_size);

    /* 获取进程启动时的当前工作目录。 */
    cwd_len = GetCurrentDirectoryA((DWORD)cwd_size, cwd_path);

    if (exe_len == 0 || cwd_len == 0) {
        return 0;
    }

    /* 返回值等于缓冲区大小时，说明路径可能被截断。 */
    if ((size_t)exe_len >= (size_t)exe_size ||
        (size_t)cwd_len >= (size_t)cwd_size) {
        exe_path[0] = '\0';
        cwd_path[0] = '\0';
        return 0;
    }

    return 1;
}
