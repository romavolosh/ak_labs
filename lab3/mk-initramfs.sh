#!/bin/sh
set -e
ROOT=/tmp/initramfs
rm -rf "$ROOT"
mkdir -p "$ROOT/bin" "$ROOT/proc" "$ROOT/sys" "$ROOT/dev" "$ROOT/root" "$ROOT/modules"
cp /bin/busybox "$ROOT/bin/busybox"
chmod 755 "$ROOT/bin/busybox"
cp /init "$ROOT/init"
chmod 755 "$ROOT/init"
mkdir -p "$ROOT/etc"
printf '%s\n' 'root:x:0:0:root:/root:/bin/sh' > "$ROOT/etc/passwd"
if [ -d /modules ]; then
	cp -a /modules/. "$ROOT/modules/"
fi
cd "$ROOT"
find . -print0 | cpio --null -o -H newc | gzip -9 > /out/initramfs.cpio.gz
echo INITRAMFS_OK
ls -l /out/initramfs.cpio.gz
