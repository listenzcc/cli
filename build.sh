#!/usr/bin/env bash
set -euo pipefail

target_name="$1"; output_dir="$2"; shift 2
files=("$@")

cflags=(-std=c11 -Wall -Wextra -Werror)

mkdir -p "$output_dir"
rm -fv "$output_dir/$target_name"

echo "
----------------------------------------
Running: gcc
${cflags[@]}
${files[@]}
-o $output_dir/$target_name
----------------------------------------
"

gcc "${cflags[@]}" "${files[@]}" \
    -o "$output_dir/$target_name" \
    && echo "Compiled successfully: $output_dir/$target_name"