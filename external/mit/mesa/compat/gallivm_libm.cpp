/*
 * Copyright (c) 2026 The aiBSD contributors
 * SPDX-License-Identifier: BSD-2-Clause
 */

/*
 * Linked into libgallium: the C math library functions that shaders
 * compiled by gallivm call resolve to the ones libgallium is linked
 * with.
 *
 * Code LLVM generates for some intrinsics calls libm: on 16-bit floats
 * llvm.sin and llvm.cos become calls to sinf and cosf, and without
 * SSE4.1 llvm.floor and its kin become calls to floorf and the like.
 * gallivm's JIT (MCJIT) resolves them through LLVM's search of the
 * process (sys::DynamicLibrary::SearchForAddressOfSymbol), whose
 * global symbols need not include libm: a program that does not use
 * it itself has it only as a dependency of libgallium, loaded with
 * RTLD_LOCAL, and its shaders then called a null pointer.  That search
 * looks first at the symbols registered with AddSymbol; register these
 * when libgallium is loaded.
 */

#include <math.h>
#include <stdint.h>

#include <llvm/ADT/StringRef.h>
#include <llvm/Support/DynamicLibrary.h>

namespace {

typedef float (*f1)(float);
typedef float (*f3)(float, float, float);
typedef double (*d1)(double);
typedef double (*d3)(double, double, double);

#define	LIBM(type, s)	{ #s, (void *)(uintptr_t)static_cast<type>(::s) }

const struct {
	const char *name;
	void *addr;
} libm[] = {
	LIBM(f1, sinf), LIBM(f1, cosf), LIBM(f1, exp2f), LIBM(f1, log2f),
	LIBM(f1, ceilf), LIBM(f1, floorf), LIBM(f1, truncf),
	LIBM(f1, rintf), LIBM(f1, nearbyintf), LIBM(f3, fmaf),
	LIBM(d1, sin), LIBM(d1, cos), LIBM(d1, exp2), LIBM(d1, log2),
	LIBM(d1, ceil), LIBM(d1, floor), LIBM(d1, trunc),
	LIBM(d1, rint), LIBM(d1, nearbyint), LIBM(d3, fma),
};

#undef	LIBM

struct register_libm {
	register_libm() {
		for (const auto &s : libm)
			llvm::sys::DynamicLibrary::AddSymbol(s.name, s.addr);
	}
} registered;

}  // namespace
