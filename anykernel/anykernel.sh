### AnyKernel3 Ramdisk Mod Script
## osm0sis @ xda-developers
## Configured for Acer One 8 T4-82L (MT8766 / MT6761) - Astryx Kernel

### AnyKernel setup
properties() { '
kernel.string=Astryx-Beta Kernel (Linux 4.19.325) for Acer One 8 T4-82L
do.devicecheck=1
do.modules=0
do.systemless=1
do.cleanup=1
do.cleanuponabort=0
device.name1=t482l
device.name2=AcerOne8T4-82L
device.name3=AcerOne8T4-82Lxiii
device.name4=tb8766p1_64_bsp
supported.versions=12 - 15
supported.patchlevels=
supported.vendorpatchlevels=
'; }

### AnyKernel install
BLOCK=/dev/block/by-name/boot;
IS_SLOT_DEVICE=1;
RAMDISK_COMPRESSION=auto;
PATCH_VBMETA_FLAG=0;
NO_MAGISK_CHECK=1;

# import functions/variables and setup patching - see for reference (DO NOT REMOVE)
. tools/ak3-core.sh;

# Fast kernel-only swap: keep OrangeFox LZMA ramdisk + stock DTB compressed as-is (~2s vs ~55s)
ui_print " " "Fast-flashing kernel to $BLOCK...";
if [ ! -e "$BLOCK" ]; then
  abort "Target boot block $BLOCK not found!";
fi;
mkdir -p "$SPLITIMG";
dd if="$BLOCK" of="$AKHOME/boot.img" bs=1048576 2>/dev/null || abort "Failed reading $BLOCK";
cd "$SPLITIMG";
magiskboot unpack -n -h "$AKHOME/boot.img" || abort "Failed unpacking boot image";
cp -f "$AKHOME/Image.gz" "$SPLITIMG/kernel" || abort "Failed copying Image.gz";
magiskboot repack -n "$AKHOME/boot.img" "$AKHOME/boot-new.img" || abort "Failed repacking boot image";

if [ "$(wc -c < "$AKHOME/boot-new.img")" -gt "$(wc -c < "$AKHOME/boot.img")" ]; then
  abort "New boot image exceeds partition size!";
fi;

blockdev --setrw "$BLOCK" 2>/dev/null;
cat "$AKHOME/boot-new.img" /dev/zero > "$BLOCK" 2>/dev/null || true;
sync;
ui_print "Done!";
## end boot install
