#!/bin/sh

mkdir -p bin

gcc -std=c11 -Wall -Wextra -Werror demo/invoke.c src/invoke/invoke.c src/string/_string.c -I src/invoke -I src/inspect -I src/string -o bin/demo-invoke.exe