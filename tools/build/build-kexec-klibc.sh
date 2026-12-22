#!/bin/sh
# usage: build-kexec-klibc.sh "<CFLAGS>" "<LDFLAGS>" <outfile>
# Fresh unpack + klibc build of kexec-tools 2.0.32 (needs klibc-inst/ and klgcc).
set -e
D=$(cd "$(dirname "$0")" && pwd)
export PATH=$D/../kernel-build/armv5-eabi--musl--bleeding-edge-2025.08-1/bin:$PATH
rm -rf "$D/kexec-klibc"; mkdir "$D/kexec-klibc"; cd "$D/kexec-klibc"
tar xf "$D/dl/kexec-tools-2.0.32.tar.xz" --strip-components=1
./configure --host=arm-buildroot-linux-musleabi CC="$D/klgcc" --without-zlib --without-zstd --without-lzma --without-xen --without-booke CFLAGS="$1" LDFLAGS="$2" >configure.log 2>&1
printf 'int ifdown(void)\n{\n\treturn 0;\n}\n' > kexec/ifdown.c
make -j8 >make.log 2>&1
arm-buildroot-linux-musleabi-strip -s -R .comment -R .note.gnu.build-id -R .ARM.attributes -o "$3" build/sbin/kexec
echo "$3: $(stat -c %s "$3") xz=$(xz -9e -c "$3" | wc -c)"
