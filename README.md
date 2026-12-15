# cli

用于 C 语言命令行程序练习的工程。当前示例 `inspect` 演示如何调用 `src` 中的模块，获取并打印可执行文件路径和当前工作目录。

## 环境

- Windows 11
- MSYS2 UCRT64
- GCC 12.2.0
- CMake 3.16 或更高版本

在 MSYS2 UCRT64 终端中确认工具可用：

```bash
gcc --version
cmake --version
```

如果提示找不到 CMake，可在 UCRT64 终端中安装：

```bash
pacman -S mingw-w64-ucrt-x86_64-cmake
```

## 工程结构

```text
cli/
├── CMakeLists.txt
├── README.md
├── demo/
│   └── inspect.c
└── src/
    └── inspect/
        ├── inspect.c
        └── inspect.h
```

职责划分：

- `demo/inspect.c`：命令行入口，准备缓冲区、调用模块、处理结果并打印。
- `src/inspect/inspect.c`：功能实现，调用 Windows API 获取路径。
- `src/inspect/inspect.h`：对外接口声明。
- `CMakeLists.txt`：构建规则，将上述 C 文件编译、链接为 `inspect` 程序。

## 构建与运行

打开 **MSYS2 UCRT64 终端**，进入工程目录：

```bash
PROJECT_ROOT="$CLI_PROJECT_ROOT"
cd "$PROJECT_ROOT"
```

### 1. 配置

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
```

这条命令读取 `CMakeLists.txt`，在 `build` 目录中生成 Makefile、CMake 缓存和依赖信息。

`CMakeLists.txt` 本身不会生成 `build` 目录中的内容，需要先执行配置命令。

### 2. 构建

```bash
cmake --build build
```

CMake 调用底层构建工具编译源文件，并链接为：

```text
build/inspect.exe
```

### 3. 运行

```bash
./build/inspect.exe
```

输出示例：

```text
Executable path : $PROJECT_ROOT\build\inspect.exe
Working directory: $PROJECT_ROOT
```

修改源代码后，重新执行 `cmake --build build` 即可。修改 `CMakeLists.txt` 后，需要重新执行配置命令。

## 结构约定

- 每个练习作为一个独立可执行目标，入口放在 `demo/`，通用实现放在 `src/<模块名>/`。
- 模块头文件只暴露必要接口，平台相关代码尽量集中在实现文件中。
- 新增可执行目标时，在 `CMakeLists.txt` 中注册源文件和头文件目录。
- 保持 `-Wall -Wextra -Wpedantic` 警告检查通过。
