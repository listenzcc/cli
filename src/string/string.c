// file: src/string/string.c

#include <stdlib.h>
#include <string.h>
#include "string/string.h"

void _trim(char *s)
{
    char *end = s + strlen(s) - 1;
    while (end > s && (*end == '\n' || *end == '\0'))
        *end-- = '\0';
    while (*s == ' ')
        s++;
}

void _strcpy(char *dest, const char *src, size_t n)
{
    strncpy(dest, src, n);
    dest[n - 1] = '\0'; // Ensure null-termination
}

void _strcat(char *dest, const char *src, size_t n)
{
    strncat(dest, src, n - strlen(dest) - 1);
    dest[n - 1] = '\0'; // Ensure null-termination
}