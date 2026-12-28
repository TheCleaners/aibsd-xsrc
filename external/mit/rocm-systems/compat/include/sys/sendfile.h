/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/* Linux's sendfile(2) between two files, done by copying.  */
#pragma once
#include <sys/types.h>
#include <unistd.h>

static inline ssize_t
sendfile(int out, int in, off_t *offp, size_t count)
{
	char buf[65536];
	ssize_t n, w, done = 0;

	if (count > sizeof(buf))
		count = sizeof(buf);
	n = offp != NULL ? pread(in, buf, count, *offp) : read(in, buf, count);
	if (n <= 0)
		return n;
	while (done < n) {
		if ((w = write(out, buf + done, (size_t)(n - done))) < 0)
			return -1;
		done += w;
	}
	if (offp != NULL)
		*offp += n;
	return n;
}
