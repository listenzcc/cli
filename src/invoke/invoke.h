#ifndef INVOKE_H
#define INVOKE_H

/*
 * Invoke a command with the given arguments and cd.
 * 1. CD to cd
 * 2. Execute command with args
 * Returns 0 on success, 1 on failure.
 */
int invoke_command(const char *command, const char *args, const char *cd);

#endif // INVOKE_H