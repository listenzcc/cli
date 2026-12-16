// file: demo/invoke.c

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "invoke/invoke.h"
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

/*
 * Main function to invoke a command with optional arguments.
 */
int main(int argc, char *argv[])
{
    // Return 1 if not any command and args
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <command> [args]\n", argv[0]);
        return 1;
    }

    // Inspect
    char exe_path[PATH_BUFFER_SIZE],
        cwd_path[PATH_BUFFER_SIZE],
        cd[PATH_BUFFER_SIZE];

    fetch_exe_and_cwd(exe_path, sizeof(exe_path), cwd_path, sizeof(cwd_path));
    _strcpy(cd, cwd_path, sizeof(cd));

    // Get command
    const char *command = argv[1];

    // Get args
    char *arg_str = NULL;
    for (int i = 2; i < argc; ++i)
    {
        if (arg_str == NULL)
        {
            arg_str = argv[i];
        }
        else
        {
            // Concatenate arguments with spaces
            size_t new_len = strlen(arg_str) + strlen(argv[i]) + 2; // +1 for space, +1 for null terminator
            char *new_arg_str = (char *)malloc(new_len);
            if (new_arg_str == NULL)
            {
                fprintf(stderr, "Memory allocation failed\n");
                return 1;
            }
            snprintf(new_arg_str, new_len, "%s %s", arg_str, argv[i]);
            arg_str = new_arg_str;
        }
    }

    return invoke_command(command, arg_str, cd);
}