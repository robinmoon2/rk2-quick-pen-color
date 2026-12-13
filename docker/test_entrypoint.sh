#!/bin/bash
set -e
# Native build for the PC (no switch-arm.sh), so the program can run in the container.
# Runs from /project, where the whole repo is mounted.
gcc -Wall -Isrc src/main.c src/pen_handler.c -o /tmp/app

# Display the recordings given as arguments, or all of them by default.
if [ $# -eq 0 ]; then
    set -- tests/*.bin
fi
/tmp/app "$@"
