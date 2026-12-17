// file: const/const.h

#ifndef CONST_H
#define CONST_H

// LIMITS
#define PATH_BUFFER_SIZE 260
#define MAX_COMMAND_LINE_LENGTH 4096

// PATH
#if defined(_WIN32) || defined(_WIN64) || defined(__CYGWIN__)
#define PATH_SEP '\\'
#elif defined(__unix__) || defined(__unix) || defined(__APPLE__) || defined(__MACH__)
#define PATH_SEP '/'
#else
#error "Unsupported platform"
#endif

#endif // CONST_H