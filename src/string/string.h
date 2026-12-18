#ifndef STRING_H
#define STRING_H

/*
 * Trim whitespace \n \0 from the beginning and end of a string.
 */
void _trim(char *s);

// Stop using this, since std has it.
/*
 * Copy a string from src to dest with a maximum length of n.
 * Ensures that dest is null-terminated.
 */
void _strcpy(char *dest, const char *src, size_t n);

// Stop using this, since std has it.
/*
 * Concatenate a string from src to dest with a maximum length of n.
 * Ensures that dest is null-terminated.
 */
void _strcat(char *dest, const char *src, size_t n);

#endif // STRING_H
