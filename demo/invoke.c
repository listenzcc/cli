// file: demo/invoke.c

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "invoke/invoke.h"
#include "inspect/inspect.h"

/*
 * Main function to invoke a command with optional arguments.
 */
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <command> [args]\n", argv[0]);
        return 1;
    }

    const char *command = argv[1];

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

    return invoke_command(command, arg_str);
}