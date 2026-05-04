/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_COMPAT_H
#define POSEIDON_OS3_COMPAT_H

#include <exec/types.h>
#include <exec/lists.h>
#include <exec/pm.h>
#include <dos/dostags.h>
#include <stdarg.h>

struct ExecBase;
extern struct ExecBase *SysBase;

/*
 * The AROS headers use pointer-sized aliases that are not present in the
 * AmigaOS 3 NDK shipped by the sacredbanana m68k image.
 */
#ifndef IPTR
#define IPTR LONG
#endif

#ifndef SIPTR
#define SIPTR LONG
#endif

#ifndef AROS_BIG_ENDIAN
#define AROS_BIG_ENDIAN 1
#endif

#ifndef AROS_STACKSIZE
#define AROS_STACKSIZE 0x4000
#endif

#ifndef AROS_WORSTALIGN
#define AROS_WORSTALIGN 4
#endif

#ifndef PKCTRL_IPTR
#define PKCTRL_IPTR PKCTRL_ULONG
#endif

#ifndef AROS_BSTR_MEMSIZE4LEN
#define AROS_BSTR_MEMSIZE4LEN(length) ((length) + 2)
#endif

#ifndef __typedef_RAWARG
#define __typedef_RAWARG
typedef APTR RAWARG;
#endif

#ifndef __typedef_VOID_FUNC
#define __typedef_VOID_FUNC
typedef void (*VOID_FUNC)();
#endif

#ifndef AROS_BE2WORD
#define AROS_BE2WORD(value) (value)
#endif

#ifndef AROS_WORD2BE
#define AROS_WORD2BE(value) (value)
#endif

#ifndef AROS_BE2LONG
#define AROS_BE2LONG(value) (value)
#endif

#ifndef AROS_LONG2BE
#define AROS_LONG2BE(value) (value)
#endif

static inline UWORD POSEIDON_OS3_SwapWord(UWORD value)
{
    return (UWORD)(((value & 0x00ffU) << 8) | ((value & 0xff00U) >> 8));
}

static inline ULONG POSEIDON_OS3_SwapLong(ULONG value)
{
    return ((value & 0x000000ffUL) << 24) |
           ((value & 0x0000ff00UL) << 8) |
           ((value & 0x00ff0000UL) >> 8) |
           ((value & 0xff000000UL) >> 24);
}

#ifndef AROS_LE2WORD
#define AROS_LE2WORD(value) POSEIDON_OS3_SwapWord((UWORD)(value))
#endif

#ifndef AROS_WORD2LE
#define AROS_WORD2LE(value) POSEIDON_OS3_SwapWord((UWORD)(value))
#endif

#ifndef AROS_LE2LONG
#define AROS_LE2LONG(value) POSEIDON_OS3_SwapLong((ULONG)(value))
#endif

#ifndef AROS_LONG2LE
#define AROS_LONG2LE(value) POSEIDON_OS3_SwapLong((ULONG)(value))
#endif

#ifndef __packed
#define __packed __attribute__((packed))
#endif

#ifndef __unused
#define __unused __attribute__((unused))
#endif

#ifndef __stackparm
#define __stackparm __attribute__((__stkparm__))
#endif

#ifndef MEMF_SEM_PROTECTED
#define MEMF_SEM_PROTECTED 0
#endif

#ifndef NEWLIST
static inline void POSEIDON_OS3_NewList(struct List *list)
{
    list->lh_Head = (struct Node *)&list->lh_Tail;
    list->lh_Tail = NULL;
    list->lh_TailPred = (struct Node *)&list->lh_Head;
}
#define NEWLIST POSEIDON_OS3_NewList
#endif

#ifndef ForeachNode
#define ForeachNode(list, node) \
    for((node) = (APTR)((struct List *)(list))->lh_Head; \
        ((struct Node *)(node))->ln_Succ; \
        (node) = (APTR)((struct Node *)(node))->ln_Succ)
#endif

#ifndef ForeachNodeSafe
#define ForeachNodeSafe(list, node, next) \
    for((node) = (APTR)((struct List *)(list))->lh_Head; \
        ((struct Node *)(node))->ln_Succ && \
            (((next) = (APTR)((struct Node *)(node))->ln_Succ), TRUE); \
        (node) = (APTR)(next))
#endif

#ifndef BNULL
#define BNULL ((BPTR)0)
#endif

#ifndef POSEIDON_OS3_STRINGIFY
#define POSEIDON_OS3_STRINGIFY1(x) #x
#define POSEIDON_OS3_STRINGIFY(x) POSEIDON_OS3_STRINGIFY1(x)
#endif

/*
 * AROS sources use uppercase register tokens in asmcall macros. m68k GCC wants
 * lowercase register names in __asm("...") annotations.
 */
#ifndef A0
#define A0 a0
#endif
#ifndef A1
#define A1 a1
#endif
#ifndef A2
#define A2 a2
#endif
#ifndef A3
#define A3 a3
#endif
#ifndef A4
#define A4 a4
#endif
#ifndef A5
#define A5 a5
#endif
#ifndef A6
#define A6 a6
#endif
#ifndef D0
#define D0 d0
#endif
#ifndef D1
#define D1 d1
#endif
#ifndef D2
#define D2 d2
#endif
#ifndef D3
#define D3 d3
#endif
#ifndef D4
#define D4 d4
#endif
#ifndef D5
#define D5 d5
#endif
#ifndef D6
#define D6 d6
#endif
#ifndef D7
#define D7 d7
#endif

#ifndef __AROS_UFHA
#define __AROS_UFHA(type, name, reg) \
    register type name __asm(POSEIDON_OS3_STRINGIFY(reg))
#endif

#ifndef __AROS_UFPA
#define __AROS_UFPA(type, name, reg) type
#endif

#ifndef AROS_UFHA
#define AROS_UFHA(type, name, reg) type, name, reg
#endif

#ifndef AROS_UFPA
#define AROS_UFPA(type, name, reg) type, name, reg
#endif

#ifndef AROS_USERFUNC_INIT
#define AROS_USERFUNC_INIT {
#endif

#ifndef AROS_USERFUNC_EXIT
#define AROS_USERFUNC_EXIT }}
#endif

#ifndef AROS_SLOWSTACKFORMAT_PRE_USING
#define AROS_SLOWSTACKFORMAT_PRE_USING(last, format) { \
    va_list _list; \
    RAWARG _data = (RAWARG)(&(last) + 1); \
    va_start(_list, last);
#endif

#ifndef AROS_SLOWSTACKFORMAT_PRE
#define AROS_SLOWSTACKFORMAT_PRE(format) AROS_SLOWSTACKFORMAT_PRE_USING(format, format)
#endif

#ifndef AROS_SLOWSTACKFORMAT_ARG
#define AROS_SLOWSTACKFORMAT_ARG(format) _data
#endif

#ifndef AROS_SLOWSTACKFORMAT_POST
#define AROS_SLOWSTACKFORMAT_POST(format) \
    va_end(_list); \
    }
#endif

#ifndef AROS_UFP0
#define AROS_UFP0(ret, name) ret name(void)
#endif
#ifndef AROS_UFH0
#define AROS_UFH0(ret, name) ret name(void) {
#endif
#ifndef AROS_UFP1
#define AROS_UFP1(ret, name, a1) ret name(__AROS_UFHA(a1))
#endif
#ifndef AROS_UFH1
#define AROS_UFH1(ret, name, a1) ret name(__AROS_UFHA(a1)) {
#endif
#ifndef AROS_UFP2
#define AROS_UFP2(ret, name, a1, a2) ret name(__AROS_UFHA(a1), __AROS_UFHA(a2))
#endif
#ifndef AROS_UFH2
#define AROS_UFH2(ret, name, a1, a2) ret name(__AROS_UFHA(a1), __AROS_UFHA(a2)) {
#endif
#ifndef AROS_UFP3
#define AROS_UFP3(ret, name, a1, a2, a3) \
    ret name(__AROS_UFHA(a1), __AROS_UFHA(a2), __AROS_UFHA(a3))
#endif
#ifndef AROS_UFH3
#define AROS_UFH3(ret, name, a1, a2, a3) \
    ret name(__AROS_UFHA(a1), __AROS_UFHA(a2), __AROS_UFHA(a3)) {
#endif

#ifndef AROS_INTP
#define AROS_INTP(name) \
    ULONG name(APTR __ufi_data, ULONG __ufi_intmask, APTR __ufi_custom, \
               VOID_FUNC __ufi_code, struct ExecBase *__ufi_SysBase)
#endif

#ifndef AROS_INTH1
#define AROS_INTH1(name, type, data) \
    ULONG name(APTR __ufi_data, ULONG __ufi_intmask, APTR __ufi_custom, \
               VOID_FUNC __ufi_code, struct ExecBase *SysBase) { \
        type __unused data = (type)__ufi_data;
#endif

#ifndef AROS_INTFUNC_INIT
#define AROS_INTFUNC_INIT
#endif

#ifndef AROS_INTFUNC_EXIT
#define AROS_INTFUNC_EXIT }
#endif

#ifndef BOOPSI_DISPATCHER
#define BOOPSI_DISPATCHER(ret, name, cl, obj, msg) \
    AROS_UFH3(ret, name, \
        AROS_UFHA(Class *, cl, A0), \
        AROS_UFHA(Object *, obj, A2), \
        AROS_UFHA(Msg, msg, A1)) AROS_USERFUNC_INIT
#endif

#ifndef BOOPSI_DISPATCHER_END
#define BOOPSI_DISPATCHER_END AROS_USERFUNC_EXIT
#endif

#endif /* POSEIDON_OS3_COMPAT_H */
