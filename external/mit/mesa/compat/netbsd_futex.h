/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/*
 * Mesa's util/futex.h for NetBSD, included before every source file.
 * It takes that header's include guard, because the header itself
 * says which systems have futexes and NetBSD is not among them; then
 * simple_mtx is a lock without system calls when nobody waits, and
 * anv, which needs futexes, builds.
 */
#ifndef UTIL_FUTEX_H
#define UTIL_FUTEX_H

#ifndef __ASSEMBLER__

#include <stdint.h>
#include <time.h>

#define UTIL_FUTEX_SUPPORTED 1

#ifdef __cplusplus
extern "C" {
#endif

int futex_wake(uint32_t *, int32_t);
int futex_wait(uint32_t *, int32_t, const struct timespec *);

#ifdef __cplusplus
}
#endif

#endif /* __ASSEMBLER__ */
#endif /* UTIL_FUTEX_H */
