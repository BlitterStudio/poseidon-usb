/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_DEVICES_INPUTEVENT_H
#define POSEIDON_OS3_DEVICES_INPUTEVENT_H

#include_next <devices/inputevent.h>

/*
 * AROS defines NewMouse extensions here. Some OS3 NDKs omit them even though
 * Poseidon bootmouse uses them when NewMouse wheel support is enabled.
 */
#ifndef IECLASS_NEWMOUSE
#define IECLASS_NEWMOUSE 22
#endif

#ifndef IECODE_NOBUTTON
#define IECODE_NOBUTTON 0xff
#endif

#ifndef IEQUALIFIER_RELATIVEMOUSE
#define IEQUALIFIER_RELATIVEMOUSE (1 << 15)
#endif

#endif /* POSEIDON_OS3_DEVICES_INPUTEVENT_H */
