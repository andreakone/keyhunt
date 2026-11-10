#!/usr/bin/env bash
#
# Helper script to build Keyhunt natively on Android Termux (ARM64 / AArch64)
#
set -e
echo "[+] Checking Termux build environment..."
if ! command -v make >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1; then
    echo "[!] Compilers not found. Installing build-essential / clang..."
    if command -v pkg >/dev/null 2>&1; then
        pkg update -y && pkg install -y make clang git
    else
        echo "[!] 'pkg' not found. Ensure make, g++, and gcc are installed."
    fi
fi

echo "[+] Compiling Keyhunt for Termux (ARM64 NEON optimization)..."
make clean
make termux -j$(nproc 2>/dev/null || echo 4)
echo "[+] Build complete! Run './keyhunt -h' to get started."
