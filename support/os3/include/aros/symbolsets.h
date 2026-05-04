/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_AROS_SYMBOLSETS_H
#define POSEIDON_OS3_AROS_SYMBOLSETS_H

/*
 * AROS programs can register constructor/destructor hooks through symbol sets.
 * Most OS3 build targets do not process those sections yet; imported code
 * remains responsible for explicit setup when it needs runtime initialization.
 *
 * USB class binaries are different: support/os3/class_startup.c calls these
 * generated wrappers so the imported class init/open/close/expunge hooks still
 * run when Exec loads the class resident.
 */
#define ADD2INIT(symbol, pri)
#define ADD2EXIT(symbol, pri)

#ifdef POSEIDON_OS3_CLASS_STARTUP
#define ADD2INITLIB(symbol, pri) \
    LONG __poseidon_os3_initlib(LIBBASETYPEPTR base) { return (LONG)(symbol(base)); }
#define ADD2OPENLIB(symbol, pri) \
    LONG __poseidon_os3_openlib(LIBBASETYPEPTR base) { return (LONG)(symbol(base)); }
#define ADD2CLOSELIB(symbol, pri) \
    LONG __poseidon_os3_closelib(LIBBASETYPEPTR base) { return (LONG)(symbol(base)); }
#define ADD2EXPUNGELIB(symbol, pri) \
    LONG __poseidon_os3_expungelib(LIBBASETYPEPTR base) { return (LONG)(symbol(base)); }
#else
#define ADD2INITLIB(symbol, pri)
#define ADD2OPENLIB(symbol, pri)
#define ADD2CLOSELIB(symbol, pri)
#define ADD2EXPUNGELIB(symbol, pri)
#endif

#endif /* POSEIDON_OS3_AROS_SYMBOLSETS_H */
