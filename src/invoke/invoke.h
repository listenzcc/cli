#ifndef INVOKE_H
#define INVOKE_H

/*
 * Invoke a command with the given arguments.
 * Returns 0 on success, 1 on failure.
 */
int invoke_command(const char *command, const char *args);

#endif // INVOKE_H