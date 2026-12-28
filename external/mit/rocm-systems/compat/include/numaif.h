/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once
#include <errno.h>

#define	MPOL_DEFAULT	0
#define	MPOL_PREFERRED	1
#define	MPOL_BIND	2

/* There are no memory policies: only the default one can be set.  */
static inline long
mbind(void *addr, unsigned long len, int mode, const unsigned long *mask,
    unsigned long maxnode, unsigned flags)
{
	(void)addr; (void)len; (void)mask; (void)maxnode; (void)flags;
	if (mode == MPOL_DEFAULT)
		return 0;
	errno = ENOSYS;
	return -1;
}
