/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_AROS_DEBUG_H
#define POSEIDON_OS3_AROS_DEBUG_H

#include <proto/debug.h>

#ifndef D
#if defined(DEBUG) && DEBUG
#define D(x) x
#else
#define D(x)
#endif
#endif

#ifndef bug
#define bug KPrintF
#endif

#endif /* POSEIDON_OS3_AROS_DEBUG_H */
