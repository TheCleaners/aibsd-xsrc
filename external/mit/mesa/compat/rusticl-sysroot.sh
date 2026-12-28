#!/bin/sh
#
# Copyright (c) 2026 The aiBSD contributors
#
# SPDX-License-Identifier: BSD-2-Clause
#
# rusticl-sysroot.sh SPIRV-TOOLS-BUILD TRANSLATOR-BUILD LIBCLC
#
# Put what Mesa's OpenCL (rusticl) is configured against, and NetBSD
# does not install, into $NETBSD_SYSROOT (a copy of a destdir, not one
# a build uses) before `vendor meson -c x86_64' of Mesa: the two
# libraries from the directories `vendor cmake -c x86_64' built for
# external/mit/spirv-tools and external/mit/spirv-llvm-translator, and
# from LIBCLC, the directory external/mit/mesa-libclc/spirv.sh worked
# in, spirv-mesa3d-.spv and spirv64-mesa3d-.spv, which Mesa compiles in.
set -e

if [ $# -ne 3 ] || [ -z "$NETBSD_SYSROOT" ]; then
	echo "usage: NETBSD_SYSROOT=dir $0 spirv-tools translator libclc" >&2
	exit 1
fi
mit=$(cd "$(dirname "$0")/../.." && pwd)
top=$NETBSD_SYSROOT/usr/X11R7

mkdir -p "$top/include/spirv-tools" "$top/include/LLVMSPIRVLib" \
    "$top/lib/pkgconfig" "$top/share/clc"
cp "$1/source/libSPIRV-Tools.a" "$1/source/opt/libSPIRV-Tools-opt.a" \
    "$1/source/link/libSPIRV-Tools-link.a" \
    "$2/lib/SPIRV/libLLVMSPIRVLib.a" "$top/lib/"
cp "$mit"/spirv-tools/dist/include/spirv-tools/*.h* \
    "$top/include/spirv-tools/"
cp "$mit"/spirv-llvm-translator/dist/include/* "$top/include/LLVMSPIRVLib/"
cp "$3/spirv-mesa3d-.spv" "$3/spirv64-mesa3d-.spv" "$top/share/clc/"

pc() {
	cat > "$top/lib/pkgconfig/$1.pc" <<EOF
prefix=/usr/X11R7
libdir=\${prefix}/lib
includedir=\${prefix}/include
libexecdir=$NETBSD_SYSROOT/usr/X11R7/share/clc

Name: $1
Description: $1, for generating Mesa's build files
Version: $2
Libs: $3
Cflags: -I\${includedir}
EOF
}
version() {
	sed -n "$1" "$2" | head -1
}
pc SPIRV-Tools "$(version 's/^v\([0-9.]*\) .*/\1/p' \
    "$mit/spirv-tools/dist/CHANGES")" \
    '-L${libdir} -lSPIRV-Tools-link -lSPIRV-Tools-opt -lSPIRV-Tools'
# Mesa wants the translator of its LLVM's major and minor version.
pc LLVMSPIRVLib "$(version \
    's/.*set *(BASE_LLVM_VERSION \([0-9.]*\)).*/\1/p' \
    "$mit/spirv-llvm-translator/dist/CMakeLists.txt")" \
    '-L${libdir} -lLLVMSPIRVLib'
pc mesa-libclc 0 ''
