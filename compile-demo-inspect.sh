#!/bin/bash

mkdir -p bin

gcc -std=c11 -Wall -Wextra -Werror demo/inspect.c src/inspect/inspect.c -I src/inspect -o bin/demo-inspect.exe

