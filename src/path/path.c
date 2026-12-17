#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <const.h>
#include <path/path.h>

/*
 * path_join(seg1, seg2, ..., NULL)
 * 返回 malloc 分配的字符串，调用者 free；失败返回 NULL。
 */
char *path_join(const char *first, ...)
{
    va_list ap;
    const char *s;
    size_t len;
    size_t total = 1; /* '\0' */
    size_t count = 0;
    char *out;
    char *dst;
    int first_seg;

    /* 第一遍：算长度 */
    va_start(ap, first);
    s = first;
    while (s != NULL)
    {
        len = strlen(s);

        if (len != 0)
        {
            total += len + 1;
            ++count;
        }

        s = va_arg(ap, const char *);
    }
    va_end(ap);

    if (count == 0)
        return strdup("");
    total -= 1; /* 最后一段不要尾随分隔符 */
    total += 1; /* 补 '\0' */

    out = malloc(total);
    if (!out)
        return NULL;

    /* 第二遍：拼接 */
    dst = out;
    first_seg = 1;
    va_start(ap, first);
    s = first;
    while (s != NULL)
    {
        len = strlen(s);
        if (len != 0)
        {
            if (!first_seg)
                *dst++ = PATH_SEP;
            memcpy(dst, s, len);
            dst += len;
            first_seg = 0;
        }
        s = va_arg(ap, const char *);
    }
    va_end(ap);
    *dst = '\0';
    return out;
}

/*
 * Guess if the path is full path.
 * It is the full path if it is like.
 *  - check the 1st char is /: /--------
 *  - check the 2nd char is :: C:-------
 */
bool path_is_full_path(const char *path)
{
    if (path == NULL || path[0] == '\0')
        return false;

    /* /-------- */
    if (path[0] == '/')
        return true;

    /* C:------- (盘符) */
    if (((path[0] >= 'A' && path[0] <= 'Z') ||
         (path[0] >= 'a' && path[0] <= 'z')) &&
        path[1] == ':')
        return true;

    /* \\server\share (可选) */
    /* if (path[0] == '\\' && path[1] == '\\') return true; */

    return false;
}