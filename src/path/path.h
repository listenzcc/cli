// file: src/path/path.h

#ifndef PATH_H
#define PATH_H

#include <stdbool.h>

/*
 * path_join(seg1, seg2, ..., NULL)
 * 返回 malloc 分配的字符串，调用者 free；失败返回 NULL。
 */
char *path_join(const char *first, ...);

/*
 * Guess if the path is full path.
 * It is the full path if it is like.
 *  - check the 1st char is /: /--------
 *  - check the 2nd char is :: C:-------
 */
bool path_is_full_path(const char *path);

#endif // PATH_H