// file: demo/cat.c

/*
 * Read file and print it on the window
 */

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

static char *decode_data(const unsigned char *data, size_t size)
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

    printf(" * codepage is [%d]\n", codepage);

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

static int read_file(const char *path)
{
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

    char *contents = decode_data(data, bytes_read);
    free(data);
    if (!contents)
        return -1;

    char *line = contents;
    printf("\n");
    printf(line);

    int i = 0, j = 1;
    for (;; ++i)
    {
        if (line[i] == '\n')
            ++j;

        if (line[i] == '\0')
            break;
    }
    printf("\n");
    printf(" * Read [%d] chars.\n", i);
    printf(" * Read [%d] lines.\n", j);

    // while (*line)
    // {
    //     fprintf(stdout, line);
    //     char *end = line;
    //     while (*end && *end != '\r' && *end != '\n')
    //         end++;
    //     if (*end)
    //     {
    //         *end++ = '\0';
    //         while (*end == '\r' || *end == '\n')
    //             end++;
    //     }

    //     line = end;
    // }

    free(contents);
    return 0;
}

/*
 * Main function to cat the file
 */
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf(" * Usage: .exe [file] \n");
        return 1;
    }

    char exe_path[PATH_BUFFER_SIZE] = {0},
         cwd_path[PATH_BUFFER_SIZE] = {0},
         filepath[PATH_BUFFER_SIZE] = {0};

    fetch_exe_and_cwd(exe_path, sizeof(exe_path), cwd_path, sizeof(cwd_path));
    printf(" * Inspect cwd_path: %s, exe_path: %s\n", cwd_path, exe_path);

    snprintf(filepath, sizeof(filepath), "%s\\%s", cwd_path, argv[1]);
    printf(" * Reading [%s]\n", filepath);
    read_file(filepath);

    return 0;
}
