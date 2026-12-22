#!/bin/sh
# usage: build-kexecboot.sh <name> [configure args...]
# Fresh copy of the vanilla source + patches/kexecboot/*.patch, klibc static build.
# Output: kexecboot/kexecboot-<name> (stripped). Default CFLAGS -Os.
set -e
D=$(cd "$(dirname "$0")" && pwd)
N=$1; shift
export PATH=$D/../kernel-build/armv5-eabi--musl--bleeding-edge-2025.08-1/bin:$PATH
rm -rf "$D/kb-$N"; cp -r "$D/kexecboot" "$D/kb-$N"; cd "$D/kb-$N"
for p in "$D"/../patches/kexecboot/*.patch; do patch -p1 -s < "$p"; done
# splash (splash/splash.conf): generated header + shared drawing code
. "$D/splash/splash.conf"
cp "$D/splash/splash.h" res/splash.h
{ echo "#define SPLASH_THEME ${THEME:-1}"
  echo "#define SPLASH_MODEL \"$MODEL\""
  echo "#define SPLASH_CODENAME \"$CODENAME\""
  KV=${KEXECBOOT_VERSION:-$(sed -n 's/^AC_INIT(\[kexecboot\], \[\([^]]*\)\].*/\1/p' configure.ac)}
  echo "#define SPLASH_KEXECBOOT_VERSION \"$KV\""
  [ -n "$KERNEL_VERSION" ] && echo "#define SPLASH_KERNEL_VERSION \"$KERNEL_VERSION\""
  true; } > res/splash-config.h
./autogen.sh >/dev/null 2>&1 || true
./configure --host=arm-buildroot-linux-musleabi CC="$D/klgcc" CFLAGS="-Os -ffunction-sections -fdata-sections" LDFLAGS="-Wl,--gc-sections" "$@" >/dev/null 2>&1
make -j8 >../kb-$N.log 2>&1
arm-buildroot-linux-musleabi-strip -s -R .comment -R .note.gnu.build-id -R .ARM.attributes -o "$D/kexecboot-$N" src/kexecboot
echo "kexecboot-$N: $(stat -c %s "$D/kexecboot-$N") xz=$(xz -9e -c "$D/kexecboot-$N" | wc -c)"
