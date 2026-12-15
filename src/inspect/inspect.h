#ifndef INSPECT_H
#define INSPECT_H

/*
 * 将 exe_path 和 cwd_path 分别填充为当前可执行文件的完整路径和当前工作目录。
 * 成功返回 0；参数无效或 Windows API 调用失败时返回 1。
 */
int fetch_exe_and_cwd(char *exe_path, int exe_size,
                      char *cwd_path, int cwd_size);

#endif // INSPECT_H