#!/bin/sh
# file: compile-demo-inspect.sh

# Output
output_dir=bin
target_name=demo-inspect.exe

# Input
files="
demo/inspect.c
src/inspect/inspect.c
"

# Options
optional_args="-std=c11 -Wall -Wextra -Werror"
compile_args="-I src -I const"

# Automation
mkdir -p $output_dir
rm -fv $output_dir/$target_name

echo "
----------------------------------------
Running: gcc
$optional_args
$files
$compile_args
-o $output_dir/$target_name
----------------------------------------
"

gcc $optional_args $files $compile_args -o $output_dir/$target_name

echo "Compiled successfully: $output_dir/$target_name"

# Finish
