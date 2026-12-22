#!/bin/sh
# usage: splash.sh preview            render splash/preview/<theme>.png for all themes
#        splash.sh theme <1-3>        choose the colour theme (1 phosphor, 2 amber, 3 bw)
#        splash.sh kexecboot <ver>    set the kexecboot version text ("" = automatic)
#        splash.sh kernel <ver>       set the kernel version text ("" = automatic, uname -r)
#        splash.sh model <text>       set the model line ("" = automatic from the device tree)
#        splash.sh codename <text>    set the codename ("" = automatic)
#        splash.sh show               print the settings
# Rebuild with build-kexecboot.sh afterwards.
set -e
D=$(cd "$(dirname "$0")" && pwd)
C=$D/splash.conf
setkey() { sed -i "s|^$1=.*|$1=$2|" "$C"; }
. "$C"
case "$1" in
preview)
	K=${KEXECBOOT_VERSION:-$(sed -n 's/^AC_INIT(\[kexecboot\], \[\([^]]*\)\].*/\1/p' "$D/../kexecboot/configure.ac")}
	V=${KERNEL_VERSION:-7.3.8-kexecboot-021}
	mkdir -p "$D/preview"; rm -f "$D"/preview/*.png
	gcc -O1 -I"$D" -I"$D/../kexecboot" -o "$D/preview.bin" "$D/preview.c"
	i=0
	for n in phosphor amber bw; do
		i=$((i+1))
		"$D/preview.bin" $i "${MODEL:-Sharp Zaurus SL-C3100/C3200}" "${CODENAME:-Borzoi / Terrier}" "$K" "$V" "$D/preview/$n.ppm"
		magick "$D/preview/$n.ppm" "$D/preview/$n.png"
		rm -f "$D/preview/$n.ppm"
	done
	rm -f "$D/preview.bin"
	ls "$D"/preview/*.png ;;
theme) setkey THEME "$2" ;;
model) setkey MODEL "$2" ;;
codename) setkey CODENAME "$2" ;;
kexecboot) setkey KEXECBOOT_VERSION "$2" ;;
kernel) setkey KERNEL_VERSION "$2" ;;
show) cat "$C" ;;
*) sed -n 2,8p "$0"; exit 1 ;;
esac
