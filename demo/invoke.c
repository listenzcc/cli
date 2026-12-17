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
#include <limits.h>
#include <windows.h>
#include "invoke/invoke.h"
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

#define WITHOUT_ARGS 1
#define WITH_ARGS 2
#define INIT_FILE_NAME "invoke.ini"

static char *decode_config(const unsigned char *data, size_t size)
{
    if (size > INT_MAX)
        return NULL;

    /* Prefer UTF-8; treat non-UTF-8 input as GBK, then match the ANSI APIs below. */
    UINT codepage = CP_UTF8;
    DWORD decode_flags = MB_ERR_INVALID_CHARS;

    if (size >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF)
    {
        data += 3;
        size -= 3;
    }
    else if (size > 0 &&
             MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (LPCCH)data,
                                 (int)size, NULL, 0) == 0)
    {
        codepage = 936;
        decode_flags = 0;
    }

    if (memchr(data, '\0', size) != NULL)
        return NULL;

    int wide_size = size == 0 ? 0 : MultiByteToWideChar(codepage, decode_flags, (LPCCH)data, (int)size, NULL, 0);
    if (size > 0 && wide_size == 0)
        return NULL;

    WCHAR *wide = (WCHAR *)malloc(((size_t)wide_size + 1) * sizeof(*wide));
    if (!wide)
        return NULL;

    if (wide_size > 0 &&
        MultiByteToWideChar(codepage, decode_flags, (LPCCH)data, (int)size,
                            wide, wide_size) != wide_size)
    {
        free(wide);
        return NULL;
    }
    wide[wide_size] = L'\0';

    BOOL acp_is_utf8 = GetACP() == CP_UTF8;
    DWORD encode_flags = acp_is_utf8 ? 0 : WC_NO_BEST_FIT_CHARS;
    int ansi_size = wide_size == 0 ? 0 : WideCharToMultiByte(CP_ACP, encode_flags, wide, wide_size, NULL, 0, NULL, NULL);
    if (wide_size > 0 && ansi_size == 0)
    {
        free(wide);
        return NULL;
    }

    char *ansi = (char *)malloc((size_t)ansi_size + 1);
    if (!ansi)
    {
        free(wide);
        return NULL;
    }

    BOOL used_default = FALSE;
    int converted_size = wide_size == 0 ? 0 : WideCharToMultiByte(CP_ACP, encode_flags, wide, wide_size, ansi, ansi_size, NULL, acp_is_utf8 ? NULL : &used_default);
    free(wide);

    if (converted_size != ansi_size || used_default)
    {
        free(ansi);
        return NULL;
    }

    ansi[ansi_size] = '\0';
    return ansi;
}

static int read_file(const char *path, const char *key, char *out, size_t out_size)
{
    if (!out || out_size == 0)
        return -1;

    FILE *fp = fopen(path, "rb");
    if (!fp)
        return -1;

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        return -1;
    }
    long file_size = ftell(fp);
    if (file_size < 0 || file_size > INT_MAX || fseek(fp, 0, SEEK_SET) != 0)
    {
        fclose(fp);
        return -1;
    }

    unsigned char *data = (unsigned char *)malloc((size_t)file_size + 1);
    if (!data)
    {
        fclose(fp);
        return -1;
    }
    size_t bytes_read = fread(data, 1, (size_t)file_size, fp);
    fclose(fp);
    if (bytes_read != (size_t)file_size)
    {
        free(data);
        return -1;
    }

    char *contents = decode_config(data, bytes_read);
    free(data);
    if (!contents)
        return -1;

    int found = 0;
    size_t key_len = strlen(key);
    char *line = contents;

    while (*line)
    {
        char *end = line;
        while (*end && *end != '\r' && *end != '\n')
            end++;
        if (*end)
        {
            *end++ = '\0';
            while (*end == '\r' || *end == '\n')
                end++;
        }

        if (line[0] == '\0' || line[0] == '#')
        {
            line = end;
            continue;
        }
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
                size_t value_len = strlen(p);
                if (value_len >= out_size)
                    value_len = out_size - 1;
                memcpy(out, p, value_len);
                out[value_len] = '\0';
                found = 1;
                break;
            }
        }
        line = end;
    }
    free(contents);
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

        read_file(ini_file_path, "command", command, sizeof(command));
        read_file(ini_file_path, "args", args, sizeof(args));
        read_file(ini_file_path, "cd", cd, sizeof(cd));
    }

    printf(" * Executing command: [%s] with arguments: [%s] in directory: [%s]\n", command, args, cd);

    // Make cmdline and execute it
    // If the machine is Windows, use the Windows-specific command line execution
    win_mk_cmdline(cmdline, sizeof(cmdline), command, args, cd);
    return win_execute_cmdline(cmdline);
}