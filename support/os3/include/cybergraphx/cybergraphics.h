/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_CYBERGRAPHX_CYBERGRAPHICS_H
#define POSEIDON_OS3_CYBERGRAPHX_CYBERGRAPHICS_H

#include_next <cybergraphx/cybergraphics.h>

/*
 * AROS exposes additional 32-bit RECTFMT names. The OS3 CyberGraphX SDK in the
 * sacredbanana image has the older RGBA name, which matches the 4-byte buffer
 * shape used by the imported ps3eye utility closely enough for OS3 builds.
 */
#ifndef RECTFMT_RGB032
#define RECTFMT_RGB032 RECTFMT_RGBA
#endif

#endif /* POSEIDON_OS3_CYBERGRAPHX_CYBERGRAPHICS_H */
