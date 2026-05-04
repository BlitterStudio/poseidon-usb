/* SPDX-License-Identifier: APL-1.1 */
#define MUIMASTER_BASE_NAME mui_base

#include <exec/types.h>
#include <exec/libraries.h>
#include <intuition/classes.h>
#include <libraries/mui.h>
#include <proto/muimaster.h>
#include <stdarg.h>

Object *__stdargs POSEIDON_OS3_MUI_NewObject(struct Library *mui_base,
                                             CONST_STRPTR classname,
                                             Tag tag1, ...)
{
    return MUI_NewObjectA(classname, (struct TagItem *)&tag1);
}

Object *__stdargs POSEIDON_OS3_MUI_MakeObject(struct Library *mui_base,
                                              LONG type,
                                              ULONG param1, ...)
{
    return MUI_MakeObjectA(type, &param1);
}

LONG __stdargs POSEIDON_OS3_MUI_Request(struct Library *mui_base,
                                        Object *app,
                                        Object *win,
                                        ULONG flags,
                                        CONST_STRPTR title,
                                        CONST_STRPTR gadgets,
                                        CONST_STRPTR format, ...)
{
    LONG result;
    va_list params;

    va_start(params, format);
    result = MUI_RequestA(app, win, flags, title, gadgets, format, (APTR)params);
    va_end(params);

    return result;
}
