// file: demo/invoke.c

/*
 * cli usage with command | args:
 *     - bin/demo-invoke.exe [command] [args]
 *     - cd is current directory
 *
 * cli usage without command | args:
 *     - bin/demo-invoke.exe
 *     - It finds invoke.ini file in the current directory
 *     - It reads [command] | [args] | [cd] from invoke.ini
 *     - CD to [cd] and run [command] with [args]
 *     - If not [cd], the "." is used
 *
 * click usage is the same as cli usage without command | args
 *
 * example invoke.ini file
 * [invoke.exe]
 * command=dir
 * args=/d
 * cd=C:/Windows
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "invoke/invoke.h"
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

#define WITHOUT_ARGS 1
#define WITH_ARGS 2
#define INIT_FILE_NAME "invoke.ini"
#define MAX_LINE 1024

// 读取配置 (ANSI 读取)
static int read_config(const char *path, const char *key, char *out, size_t out_size)
{
    FILE *fp = fopen(path, "r");
    if (!fp)
        return -1;

    char line[MAX_LINE];
    int found = 0;
    size_t key_len = strlen(key);

    while (fgets(line, sizeof(line), fp))
    {
        _trim(line);
        if (line[0] == '\0' || line[0] == '#')
            continue;
        if (strncmp(line, key, key_len) == 0)
        {
            char *p = line + key_len;
            while (*p == ' ' || *p == '\t')
                p++;
            if (*p == '=')
            {
                p++;
                while (*p == ' ' || *p == '\t')
                    p++;
                strncpy(out, p, out_size - 1);
                out[out_size - 1] = '\0';
                _trim(out);
                found = 1;
                break;
            }
        }
    }
    fclose(fp);
    return found ? 0 : -1;
}

/*
 * Main function to invoke a command with optional arguments.
 */
int main(int argc, char *argv[])
{
    int mode = (argc < 2) ? WITHOUT_ARGS : WITH_ARGS;

    char command[MAX_COMMAND_LINE_LENGTH] = {0},
         args[MAX_COMMAND_LINE_LENGTH] = {0},
         cd[PATH_BUFFER_SIZE] = ".",
         exe_path[PATH_BUFFER_SIZE] = {0},
         cwd_path[PATH_BUFFER_SIZE] = {0};

    fetch_exe_and_cwd(exe_path, sizeof(exe_path), cwd_path, sizeof(cwd_path));
    printf(" * Inspect cwd_path: %s, exe_path: %s\n", cwd_path, exe_path);
    char cmdline[MAX_COMMAND_LINE_LENGTH];

    if (mode == WITH_ARGS)
    {
        printf(" * Invoking command with arguments...\n");

        // cd
        _strcpy(cd, cwd_path, sizeof(cd));

        // command
        _strcpy(command, argv[1], sizeof(command));

        char *_args = NULL;
        // args
        for (int i = 2; i < argc; ++i)
        {
            if (_args == NULL)
            {
                _args = argv[i];
            }
            else
            {
                // Concatenate arguments with spaces
                size_t new_len = strlen(_args) + strlen(argv[i]) + 2; // +1 for space, +1 for null terminator
                char *new_arg_str = (char *)malloc(new_len);
                if (new_arg_str == NULL)
                {
                    fprintf(stderr, "Memory allocation failed\n");
                    return 1;
                }
                snprintf(new_arg_str, new_len, "%s %s", args, argv[i]);
                _args = new_arg_str;
            }
        }
        _strcpy(args, _args ? _args : "", sizeof(args));
    }
    else
    {
        printf(" * Invoking command without arguments...\n");

        // Get ini file path
        char ini_file_path[PATH_BUFFER_SIZE];
        _strcpy(ini_file_path, cwd_path, sizeof(ini_file_path));
        _strcat(ini_file_path, "\\", sizeof(ini_file_path));
        _strcat(ini_file_path, INIT_FILE_NAME, sizeof(ini_file_path));

        printf(" * Reading configuration from: %s\n", ini_file_path);

        read_config(ini_file_path, "command", command, sizeof(command));
        read_config(ini_file_path, "args", args, sizeof(args));
        read_config(ini_file_path, "cd", cd, sizeof(cd));
    }

    printf(" * Executing command: [%s] with arguments: [%s] in directory: [%s]\n", command, args, cd);

    // Make cmdline and execute it
    // If the machine is Windows, use the Windows-specific command line execution
    win_mk_cmdline(cmdline, sizeof(cmdline), command, args, cd);
    return win_execute_cmdline(cmdline);
}