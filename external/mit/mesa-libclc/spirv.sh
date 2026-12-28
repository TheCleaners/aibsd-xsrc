#!/bin/sh
#
# Copyright (c) 2026 The aiBSD contributors
#
# SPDX-License-Identifier: BSD-2-Clause
#
# spirv.sh BUILDDIR
#
# Make libclc's SPIR-V for Mesa's OpenCL from dist/ here:
# BUILDDIR/spirv-mesa3d-.spv and BUILDDIR/spirv64-mesa3d-.spv, the names
# Mesa looks for.  Run when Mesa's build files are generated, see
# ../mesa/compat/rusticl-sysroot.sh.
#
# The compiler is the tree's clang in $NETBSD_TOOLDIR, the translator to
# SPIR-V that of ../spirv-llvm-translator, built here for this host.
# llvm-link and the libraries of the translator are the host's LLVM in
# $LLVM_PREFIX, of the same major version as the tree's.  Needs cmake
# and ninja.
set -e

if [ $# -ne 1 ] || [ -z "$NETBSD_TOOLDIR" ]; then
	echo "usage: NETBSD_TOOLDIR=dir [LLVM_PREFIX=dir] [JOBS=n]" \
	    "$0 builddir" >&2
	exit 1
fi
mit=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$1"
out=$(cd "$1" && pwd)
llvm=${LLVM_PREFIX:-/usr/lib/llvm-23}
jobs=${JOBS:-$(getconf _NPROCESSORS_ONLN)}

clang=
for f in "$NETBSD_TOOLDIR"/bin/*-clang; do
	[ -x "$f" ] && clang=$f
done
if [ -z "$clang" ]; then
	echo "$0: no clang in $NETBSD_TOOLDIR/bin" >&2
	exit 1
fi
major() {
	"$@" --version | sed -n 's/.*version \([0-9]*\)\..*/\1/p' | head -1
}
if [ "$(major "$clang")" != "$(major "$llvm/bin/llvm-link")" ]; then
	echo "$0: $clang and $llvm are of different major versions" >&2
	exit 1
fi

# The translator asks git for a revision; not that of this tree.
GIT_CEILING_DIRECTORIES=$(dirname "$mit"):$mit
export GIT_CEILING_DIRECTORIES

cmake -G Ninja -S "$mit/spirv-llvm-translator/dist" -B "$out/translator" \
    -DCMAKE_BUILD_TYPE=Release -DLLVM_SPIRV_BUILD_EXTERNAL=YES \
    -DCMAKE_PREFIX_PATH="$llvm" -DLLVM_SPIRV_INCLUDE_TESTS=OFF \
    -DLLVM_EXTERNAL_SPIRV_HEADERS_SOURCE_DIR="$mit/spirv-headers/dist" \
    -DCCACHE_ALLOWED=OFF
ninja -C "$out/translator" -j "$jobs" llvm-spirv

# clang knows the two targets by other names than Mesa.
for t in spirv32:spirv spirv64:spirv64; do
	triple=${t%:*}-unknown-unknown
	cmake -G Ninja -S "$mit/mesa-libclc/dist" -B "$out/${t%:*}" \
	    -DLLVM_DEFAULT_TARGET_TRIPLE=$triple \
	    -DCMAKE_PREFIX_PATH="$llvm" \
	    -DCMAKE_C_COMPILER="$clang" -DCMAKE_CXX_COMPILER="$clang++" \
	    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
	    -DCMAKE_AR="$llvm/bin/llvm-ar" \
	    -DCMAKE_RANLIB="$llvm/bin/llvm-ranlib" \
	    -DLLVM_SPIRV="$out/translator/tools/llvm-spirv/llvm-spirv"
	ninja -C "$out/${t%:*}" -j "$jobs"
	cp "$out/${t%:*}/$triple/libclc.spv" "$out/${t#*:}-mesa3d-.spv"
done
