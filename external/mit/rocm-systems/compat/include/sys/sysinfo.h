/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/* What ROCm uses of <sys/sysinfo.h>: processor counts and memory size.  */
#pragma once
#include <string.h>
#include <unistd.h>

struct sysinfo {
	unsigned long	totalram;	/* in mem_unit bytes */
	unsigned long	freeram;
	unsigned int	mem_unit;
};

static inline int
sysinfo(struct sysinfo *si)
{
	const long total = sysconf(_SC_PHYS_PAGES);
	const long avail = sysconf(_SC_AVPHYS_PAGES);

	memset(si, 0, sizeof(*si));
	if (total == -1)
		return -1;
	si->totalram = (unsigned long)total;
	si->freeram = avail == -1 ? 0 : (unsigned long)avail;
	si->mem_unit = (unsigned int)sysconf(_SC_PAGESIZE);
	return 0;
}

static inline int
get_nprocs(void)
{
	return (int)sysconf(_SC_NPROCESSORS_ONLN);
}

static inline int
get_nprocs_conf(void)
{
	return (int)sysconf(_SC_NPROCESSORS_CONF);
}
