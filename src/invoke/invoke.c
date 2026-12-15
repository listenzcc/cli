// file: src/invoke/invoke.c

#include <stdio.h>
#include "inspect/inspect.h"
#include "string/string.h"
#include "const.h"

int invoke_command(const char *command, const char *args)
{
    printf("Invoking command:[%s] with arguments:[%s]\n", command, args);

    char cmdline[MAX_COMMAND_LINE_LENGTH];
    _strcpy(cmdline, command, sizeof(cmdline));
    _trim(cmdline);

    _strcat(cmdline, " ", sizeof(cmdline));
    _strcat(cmdline, args, sizeof(cmdline) + sizeof(args));

    printf("Executing command:[%s]\n", cmdline);

    return 0;
}
