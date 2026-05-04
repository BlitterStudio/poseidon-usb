/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_PROTO_MUIMASTER_H
#define POSEIDON_OS3_PROTO_MUIMASTER_H

#include_next <proto/muimaster.h>

#if defined(POSEIDON_OS3_CLASS_STARTUP)

#undef MUI_MakeObject
#define MUI_MakeObject(___type, ...) \
    POSEIDON_OS3_MUI_MakeObject(MUIMasterBase, (___type), __VA_ARGS__)

#undef MUI_Request
#define MUI_Request(___app, ___win, ___flags, ___title, ___gadgets, ___format, ...) \
    POSEIDON_OS3_MUI_Request(MUIMasterBase, (___app), (___win), (___flags), \
                             (___title), (___gadgets), (___format), __VA_ARGS__)

#endif

#endif
