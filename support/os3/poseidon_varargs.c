/* SPDX-License-Identifier: APL-1.1 */
#include "poseidon.library.h"

#include <stdarg.h>

LONG psdGetAttrs(ULONG type, APTR psdstruct, Tag tag1, ...)
{
    return psdGetAttrsA(type, psdstruct, (struct TagItem *)&tag1);
}

LONG psdSetAttrs(ULONG type, APTR psdstruct, Tag tag1, ...)
{
    return psdSetAttrsA(type, psdstruct, (struct TagItem *)&tag1);
}

struct PsdErrorMsg *psdAddErrorMsg(UWORD level, STRPTR origin, STRPTR fmtstr, ...)
{
    struct PsdErrorMsg *result;
    va_list args;

    va_start(args, fmtstr);
    result = psdAddErrorMsgA(level, origin, fmtstr, (RAWARG)args);
    va_end(args);

    return result;
}

void psdSafeRawDoFmt(STRPTR buf, ULONG len, STRPTR fmtstr, ...)
{
    va_list args;

    va_start(args, fmtstr);
    psdSafeRawDoFmtA(buf, len, fmtstr, (RAWARG)args);
    va_end(args);
}

struct PsdDevice *psdFindDevice(struct PsdDevice *pd, Tag tag1, ...)
{
    return psdFindDeviceA(pd, (struct TagItem *)&tag1);
}

struct PsdAppBinding *psdClaimAppBinding(Tag tag1, ...)
{
    return psdClaimAppBindingA((struct TagItem *)&tag1);
}

struct PsdInterface *psdFindInterface(struct PsdDevice *pd, struct PsdInterface *pif,
                                      Tag tag1, ...)
{
    return psdFindInterfaceA(pd, pif, (struct TagItem *)&tag1);
}

struct PsdEndpoint *psdFindEndpoint(struct PsdInterface *pif, struct PsdEndpoint *pep,
                                    Tag tag1, ...)
{
    return psdFindEndpointA(pif, pep, (struct TagItem *)&tag1);
}

STRPTR psdCopyStrFmt(CONST_STRPTR fmtstr, ...)
{
    STRPTR result;
    va_list args;

    va_start(args, fmtstr);
    result = psdCopyStrFmtA(fmtstr, (RAWARG)args);
    va_end(args);

    return result;
}

struct PsdPipeStream *psdOpenStream(struct PsdEndpoint *pep, Tag tag1, ...)
{
    return psdOpenStreamA(pep, (struct TagItem *)&tag1);
}

struct PsdAppBinding *psdHubClaimAppBinding(Tag tag1, ...)
{
    return psdHubClaimAppBindingA((struct TagItem *)&tag1);
}

struct PsdDescriptor *psdFindDescriptor(struct PsdDevice *pd, struct PsdDescriptor *pdd,
                                        Tag tag1, ...)
{
    return psdFindDescriptorA(pd, pdd, (struct TagItem *)&tag1);
}

IPTR psdDoHubMethod(struct PsdDevice *pd, ULONG methodid, IPTR methoddata1, ...)
{
    return psdDoHubMethodA(pd, methodid, (APTR)&methoddata1);
}

struct PsdRTIsoHandler *psdAllocRTIsoHandler(struct PsdEndpoint *pep, Tag tag1, ...)
{
    return psdAllocRTIsoHandlerA(pep, (struct TagItem *)&tag1);
}
