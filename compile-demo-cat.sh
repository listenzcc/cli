#!/bin/sh
# file: compile-demo-invoke.sh

args=(
    # filename
    demo-cat.exe
    # directory
    bin
    # includes
    -I src
    -I const
    # files
    demo/cat.c
    src/invoke/invoke.c
    src/inspect/inspect.c
    src/string/string.c
    src/path/path.c
)

./build.sh ${args[@]}

# Finish
