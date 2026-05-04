/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_PROTO_AROSX_H
#define POSEIDON_OS3_PROTO_AROSX_H

#include <exec/types.h>
#include <exec/ports.h>

#include "include/arosx.h"

struct AROSXBase;

extern struct Library *AROSXBase;

struct AROSX_EventHook *AROSX_AddEventHandler(struct MsgPort *mp,
                                              ULONG msgmask,
                                              struct AROSXBase *base);
void AROSX_RemEventHandler(struct AROSX_EventHook *eh,
                           struct AROSXBase *base);

#define AROSX_AddEventHandler(mp, msgmask) \
    AROSX_AddEventHandler((mp), (msgmask), (struct AROSXBase *)AROSXBase)
#define AROSX_RemEventHandler(eh) \
    AROSX_RemEventHandler((eh), (struct AROSXBase *)AROSXBase)

#endif /* POSEIDON_OS3_PROTO_AROSX_H */
