#!/usr/bin/env bash
set -euo pipefail

make iso
qemu-system-x86_64 \
  -m 256M \
  -cpu qemu64 \
  -machine pc \
  -no-reboot -no-shutdown \
  -serial stdio \
  -display none \
  -S -s \
  -cdrom build/baremetal.iso
