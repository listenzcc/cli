#!/bin/sh
# file: compile-demo-invoke.sh

args=(
    # filename
    demo-invoke.exe
    # directory
    bin
    # includes
    -I src
    -I const
    # files
    demo/invoke.c
    src/invoke/invoke.c
    src/inspect/inspect.c
    src/string/string.c
)

./build.sh ${args[@]}

# Finish
