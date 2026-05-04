/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_PROTO_DEBUG_H
#define POSEIDON_OS3_PROTO_DEBUG_H

/*
 * AROS builds expose <proto/debug.h>. The OS3 NDK used by the sacredbanana
 * image does not, but the imported sources include it even for non-debug
 * builds. Keep the prototypes here so optional debug code can still compile.
 */
void KPrintF(const char *fmt, ...);
void bug(const char *fmt, ...);

#endif /* POSEIDON_OS3_PROTO_DEBUG_H */
