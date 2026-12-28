/*
 * Copyright (c) 2026 The aiBSD contributors
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

/*
 * Linux has major(), minor() and makedev() here; NetBSD has them in
 * <sys/types.h>, which who includes this (nvk) includes too.
 *
 * Not for meson's check for this header, which has no PACKAGE_VERSION:
 * the code that asks first is right without it.
 */
#ifndef PACKAGE_VERSION
#error Not a header of NetBSD
#endif
