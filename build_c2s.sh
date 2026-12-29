#!/bin/bash
# Build the c2s (Note 20 Ultra 5G) kernel with the perf and KernelSU-Next overlays.
#   git submodule update --init KernelSU-Next
#   CLANG=/path/to/clang-r416183b ./build_c2s.sh [outdir]
# Clang: github.com/LineageOS/android_prebuilts_clang_kernel_linux-x86_clang-r416183b
set -e
CLANG=$(realpath "${CLANG:?set CLANG to the clang-r416183b directory}")
cd "$(dirname "$0")"
missing=
for t in bc bison flex perl python3 clang ld.lld; do
	PATH="$CLANG/bin:$PATH" command -v $t >/dev/null || missing="$missing $t"
done
[ -z "$missing" ] || { echo "Missing tools:$missing" >&2; exit 1; }
[ -f KernelSU-Next/kernel/Kbuild ] || { echo "Run: git submodule update --init KernelSU-Next" >&2; exit 1; }
OUT=$(realpath -m "${1:-../out}")
export PATH="$CLANG/bin:$PATH" ARCH=arm64
MK="make -j$(nproc) O=$OUT LLVM=1 LLVM_IAS=1 CROSS_COMPILE=aarch64-linux-gnu- CLANG_TRIPLE=aarch64-linux-gnu- CROSS_COMPILE_ARM32=arm-linux-gnueabi- CROSS_COMPILE_COMPAT=arm-linux-gnueabi-"
$MK exynos9830_defconfig
scripts/kconfig/merge_config.sh -m -O "$OUT" "$OUT/.config" \
	arch/arm64/configs/{c2s,perf,ksu}.config
$MK olddefconfig
$MK Image dtbs
