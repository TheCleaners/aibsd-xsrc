/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/*
 * For Mesa's util/futex.c, which makes Linux's futex system call:
 * NetBSD's __futex(2) has the same operations and, before the last
 * argument, one more.
 */
#ifndef MESA_COMPAT_LINUX_FUTEX_H
#define MESA_COMPAT_LINUX_FUTEX_H

#include <sys/futex.h>
#include <sys/syscall.h>

#include <unistd.h>

#define SYS_futex	SYS___futex
#define syscall(n, addr, op, val, timeout, addr2, val3)			\
	syscall(n, addr, op, val, timeout, addr2, 0, val3)

#endif /* MESA_COMPAT_LINUX_FUTEX_H */
