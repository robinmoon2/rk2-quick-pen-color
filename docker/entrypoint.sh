#!/bin/bash
set -e
# Source the reMarkable SDK environment (exports $CXX, $PATH, and sysroot flags)
. /opt/x-tools/switch-arm.sh    
# Compile for the tablet
arm-remarkable-linux-gnueabihf-gcc -Wall -O2 main.c pen_handler.c -o app

echo "Build OK: $(ls -l app)"
