// file: demo/inspect.c

#include <stdio.h>
#include "inspect.h"

#define PATH_BUFFER_SIZE 260

int main(void)
{
    char exe_path[PATH_BUFFER_SIZE];
    char cwd_path[PATH_BUFFER_SIZE];

    if (!fetch_exe_and_cwd(exe_path, sizeof(exe_path),
                           cwd_path, sizeof(cwd_path)))
    {
        fprintf(stderr, "Failed to get executable path or working directory.\n");
        return 1;
    }

    fprintf(stdout, "Executable path : %s\n", exe_path);
    fprintf(stdout, "Working directory: %s\n", cwd_path);

    return 0;
}