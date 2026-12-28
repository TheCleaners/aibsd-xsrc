/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/*
 * libnuma's interface where the system has no memory policies:
 * numa_available() says so, and callers must ask it first.  The rest
 * describes one node with all processors and all memory.
 */
#pragma once
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

struct bitmask {
	unsigned long	size;		/* in bits */
	unsigned long	*maskp;
};

static inline int numa_available(void) { return -1; }
static inline int numa_max_node(void) { return 0; }
static inline int numa_num_configured_nodes(void) { return 1; }

static inline long long
numa_node_size64(int node, long long *freep)
{
	const long long page = sysconf(_SC_PAGESIZE);

	if (node != 0)
		return -1;
	if (freep != NULL)
		*freep = sysconf(_SC_AVPHYS_PAGES) * page;
	return sysconf(_SC_PHYS_PAGES) * page;
}

static inline struct bitmask *
numa_bitmask_alloc(unsigned int n)
{
	const size_t bits = 8 * sizeof(unsigned long);
	struct bitmask *b;

	if ((b = (struct bitmask *)malloc(sizeof(*b))) == NULL)
		return NULL;
	b->size = n;
	b->maskp = (unsigned long *)calloc((n + bits - 1) / bits,
	    sizeof(unsigned long));
	if (b->maskp == NULL) {
		free(b);
		return NULL;
	}
	return b;
}

static inline struct bitmask *
numa_bitmask_setbit(struct bitmask *b, unsigned int n)
{
	const size_t bits = 8 * sizeof(unsigned long);

	if (n < b->size)
		b->maskp[n / bits] |= 1UL << (n % bits);
	return b;
}

static inline void
numa_bitmask_free(struct bitmask *b)
{
	if (b != NULL) {
		free(b->maskp);
		free(b);
	}
}
