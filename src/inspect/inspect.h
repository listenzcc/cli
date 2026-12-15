#ifndef INSPECT_H
#define INSPECT_H

/* 成功返回 1；参数无效或 Windows API 调用失败时返回 0。 */
int fetch_exe_and_cwd(char *exe_path, int exe_size,
                      char *cwd_path, int cwd_size);

#endif