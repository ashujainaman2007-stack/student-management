#!/bin/bash
echo "========================================="
echo "   Student Management System - Builder   "
echo "========================================="

g++ -std=c++17 -O2 -Iinclude \
    src/main.cpp \
    src/Student.cpp \
    src/FileManager.cpp \
    src/ConsoleUI.cpp \
    -o sms

if [ $? -eq 0 ]; then
    echo ""
    echo "✔ Build successful! Running the app..."
    echo ""
    ./sms
else
    echo ""
    echo "✘ Build failed. Make sure g++ is installed."
fi
