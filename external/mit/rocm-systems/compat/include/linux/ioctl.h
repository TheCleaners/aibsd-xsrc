/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/* The ioctl macros of <sys/ioccom.h> encode as Linux's on x86 do.  */
#pragma once
#include <sys/types.h>
#include <sys/ioctl.h>

#define	_IOC_SIZESHIFT		IOCPARM_SHIFT
#define	_IOC_SIZE(cmd)		IOCPARM_LEN(cmd)
#define	_IOC_TYPE(cmd)		IOCGROUP(cmd)
#define	_IOC_NR(cmd)		((cmd) & 0xff)
