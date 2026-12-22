#!/bin/sh
# usage: build-ubiattach.sh  -> kexecboot/ubiattach-klibc (static klibc, stripped)
set -e
D=$(cd "$(dirname "$0")" && pwd)
export PATH=$D/../kernel-build/armv5-eabi--musl--bleeding-edge-2025.08-1/bin:$PATH
# KHDIR=<dir> selects the kernel UAPI headers for ubiattach.c (default: khdr, 7.3.8; khdr-739: 7.3.9)
"$D/klgcc" -c -Os -ffunction-sections -fdata-sections -I"${KHDIR:-$D/khdr}/include" -o "$D/ubiattach.o" "$D/tools/ubiattach.c"
"$D/klgcc" -Wl,--gc-sections -o "$D/ubiattach.elf" "$D/ubiattach.o"
rm -f "$D/ubiattach.o"
arm-buildroot-linux-musleabi-strip -s -R .comment -R .note.gnu.build-id -R .ARM.attributes -o "$D/ubiattach-klibc" "$D/ubiattach.elf"
rm -f "$D/ubiattach.elf"
echo "ubiattach-klibc: $(stat -c %s "$D/ubiattach-klibc") xz=$(xz -9e -c "$D/ubiattach-klibc" | wc -c)"
