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
PATCH_VBMETA_FLAG=auto;

# import functions/variables and setup patching - see for reference (DO NOT REMOVE)
. tools/ak3-core.sh;

# Kernel-only flash (preserves existing boot/recovery ramdisk and stock DTB byte-for-byte)
split_boot;
flash_boot;
## end boot install
