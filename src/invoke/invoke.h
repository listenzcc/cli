#ifndef INVOKE_H
#define INVOKE_H

/*
 * Execute a command line in the Windows environment.
 * Returns 0 on success, 1 on failure.
 */
int win_execute_cmdline(const char *cmdline);

/*
 * Create a Windows command line for executing a command in the specified directory.
 * Returns 0 on success, 1 on failure.
 */
void win_mk_cmdline(char *cmdline, size_t cmdline_size, const char *command, const char *args, const char *cd);

#endif // INVOKE_H