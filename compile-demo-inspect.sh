#!/bin/sh
# file: compile-demo-inspect.sh

args=(
    # filename
    demo-inspect.exe
    # directory
    bin
    # includes
    -I src
    -I const
    # files
    demo/inspect.c
    src/inspect/inspect.c
)

./build.sh ${args[@]}

# Finish