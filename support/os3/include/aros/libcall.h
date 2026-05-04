/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_AROS_LIBCALL_H
#define POSEIDON_OS3_AROS_LIBCALL_H

#ifndef AROS_LHA
#define AROS_LHA(type, name, reg) type, name, reg
#endif

#ifndef AROS_LDA
#define AROS_LDA(type, name, reg) type, name, reg
#endif

#ifndef __AROS_LHA
#define __AROS_LHA(type, name, reg) \
    register type name __asm(POSEIDON_OS3_STRINGIFY(reg))
#endif

#ifndef __AROS_LDA_TYPE
#define __AROS_LDA_TYPE(type, name, reg) type
#endif

#ifndef __AROS_LDA_NAME
#define __AROS_LDA_NAME(type, name, reg) name
#endif

#ifndef AROS_LCA
#define AROS_LCA(type, name, reg) type, name, reg
#endif

#ifndef AROS_SLIB_ENTRY
#define AROS_SLIB_ENTRY(name, prefix, lvo) name
#endif

#ifndef AROS_LIBFUNC_INIT
#define AROS_LIBFUNC_INIT {
#endif

#ifndef AROS_LIBFUNC_EXIT
#define AROS_LIBFUNC_EXIT }}
#endif

#ifdef POSEIDON_OS3_LIBRARY_GLOBAL_BASE
extern LIBBASETYPEPTR POSEIDON_OS3_CurrentBase;

#define POSEIDON_OS3_LIBBASE_DECL(basetype, basename) \
    register basetype basename __asm("a6") = (basetype)POSEIDON_OS3_CurrentBase

#ifndef AROS_LH0
#define AROS_LH0(ret, name, basetype, basename, lvo, prefix) \
    ret name(void) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH1
#define AROS_LH1(ret, name, a1, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH2
#define AROS_LH2(ret, name, a1, a2, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH3
#define AROS_LH3(ret, name, a1, a2, a3, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH4
#define AROS_LH4(ret, name, a1, a2, a3, a4, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH5
#define AROS_LH5(ret, name, a1, a2, a3, a4, a5, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif

#ifndef AROS_LH6
#define AROS_LH6(ret, name, a1, a2, a3, a4, a5, a6, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5), __AROS_LHA(a6)) { POSEIDON_OS3_LIBBASE_DECL(basetype, basename);
#endif
#endif

#ifndef AROS_LH0
#define AROS_LH0(ret, name, basetype, basename, lvo, prefix) \
    ret name(register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH1
#define AROS_LH1(ret, name, a1, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH2
#define AROS_LH2(ret, name, a1, a2, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH3
#define AROS_LH3(ret, name, a1, a2, a3, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH4
#define AROS_LH4(ret, name, a1, a2, a3, a4, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH5
#define AROS_LH5(ret, name, a1, a2, a3, a4, a5, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LH6
#define AROS_LH6(ret, name, a1, a2, a3, a4, a5, a6, basetype, basename, lvo, prefix) \
    ret name(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5), __AROS_LHA(a6), register basetype basename __asm("a6")) {
#endif

#ifndef AROS_LD1
#define AROS_LD1(ret, name, a1, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD0
#define AROS_LD0(ret, name, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD2
#define AROS_LD2(ret, name, a1, a2, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), __AROS_LHA(a2), register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD3
#define AROS_LD3(ret, name, a1, a2, a3, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD4
#define AROS_LD4(ret, name, a1, a2, a3, a4, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD5
#define AROS_LD5(ret, name, a1, a2, a3, a4, a5, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5), register basetype basename __asm("a6"))
#endif

#ifndef AROS_LD6
#define AROS_LD6(ret, name, a1, a2, a3, a4, a5, a6, basetype, basename, lvo, prefix) \
    ret AROS_SLIB_ENTRY(name, prefix, lvo)(__AROS_LHA(a1), __AROS_LHA(a2), __AROS_LHA(a3), __AROS_LHA(a4), __AROS_LHA(a5), __AROS_LHA(a6), register basetype basename __asm("a6"))
#endif

#ifndef AROS_CALL1
#define AROS_CALL1(ret, func, a1, basetype, basename) \
    ((ret (*)(__AROS_LDA_TYPE(a1), basetype))(func))(__AROS_LDA_NAME(a1), basename)
#endif

#ifndef AROS_CALL2
#define AROS_CALL2(ret, func, a1, a2, basetype, basename) \
    ((ret (*)(__AROS_LDA_TYPE(a1), __AROS_LDA_TYPE(a2), basetype))(func))(__AROS_LDA_NAME(a1), __AROS_LDA_NAME(a2), basename)
#endif

#ifndef AROS_LC0
#define AROS_LC0(ret, name, basetype, basename, lvo, prefix) \
    name(basename)
#endif

#ifndef AROS_LC1
#define AROS_LC1(ret, name, a1, basetype, basename, lvo, prefix) \
    name(__AROS_LDA_NAME(a1), basename)
#endif

#endif /* POSEIDON_OS3_AROS_LIBCALL_H */
