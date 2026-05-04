/* SPDX-License-Identifier: APL-1.1 */
#include LC_LIBDEFS_FILE

#include <exec/types.h>
#include <exec/libraries.h>
#include <exec/memory.h>
#include <exec/nodes.h>
#include <exec/resident.h>
#include <proto/exec.h>

struct ExecBase *SysBase;

static BPTR OS3Class_SegList;
LIBBASETYPEPTR POSEIDON_OS3_CurrentBase;

static struct Library *OS3Class_Library(LIBBASETYPEPTR base)
{
    return (struct Library *)base;
}

static LIBBASETYPEPTR OS3Class_Init(
    register LIBBASETYPEPTR base __asm("d0"),
    register BPTR seglist __asm("a0"),
    register struct ExecBase *sysbase __asm("a6"));
static LIBBASETYPEPTR OS3Class_Open(register LIBBASETYPEPTR base __asm("a6"));
static BPTR OS3Class_Close(register LIBBASETYPEPTR base __asm("a6"));
static BPTR OS3Class_Expunge(register LIBBASETYPEPTR base __asm("a6"));
static ULONG OS3Class_Reserved(void);

OS3_CLASS_USER_FUNCTION_DECLS

LONG __attribute__((weak)) __poseidon_os3_initlib(LIBBASETYPEPTR base)
{
    (void)base;
    return TRUE;
}

LONG __attribute__((weak)) __poseidon_os3_openlib(LIBBASETYPEPTR base)
{
    (void)base;
    return TRUE;
}

LONG __attribute__((weak)) __poseidon_os3_closelib(LIBBASETYPEPTR base)
{
    (void)base;
    return TRUE;
}

LONG __attribute__((weak)) __poseidon_os3_expungelib(LIBBASETYPEPTR base)
{
    (void)base;
    return TRUE;
}

static const APTR OS3Class_FuncTable[] =
{
    (APTR)OS3Class_Open,
    (APTR)OS3Class_Close,
    (APTR)OS3Class_Expunge,
    (APTR)OS3Class_Reserved,
    OS3_CLASS_USER_FUNCTIONS
    (APTR)-1,
};

struct OS3Class_InitTable
{
    ULONG positive_size;
    const APTR *function_table;
    APTR data_table;
    APTR init_function;
};

static const struct OS3Class_InitTable OS3Class_InitTable =
{
    sizeof(LIBBASETYPE),
    OS3Class_FuncTable,
    NULL,
    (APTR)OS3Class_Init,
};

const struct Resident OS3Class_Resident __attribute__((used)) =
{
    RTC_MATCHWORD,
    (struct Resident *)&OS3Class_Resident,
    (APTR)(&OS3Class_Resident + 1),
    RTF_AUTOINIT,
    VERSION_NUMBER,
    NT_LIBRARY,
    RESIDENTPRI,
    MOD_NAME_STRING,
    VERSION_STRING,
    (APTR)&OS3Class_InitTable,
};

static LIBBASETYPEPTR OS3Class_Init(
    register LIBBASETYPEPTR base __asm("d0"),
    register BPTR seglist __asm("a0"),
    register struct ExecBase *sysbase __asm("a6"))
{
    struct Library *library = OS3Class_Library(base);

    SysBase = sysbase;
    OS3Class_SegList = seglist;
    POSEIDON_OS3_CurrentBase = base;

    library->lib_Node.ln_Type = NT_LIBRARY;
    library->lib_Node.ln_Name = MOD_NAME_STRING;
    library->lib_Flags = LIBF_SUMUSED | LIBF_CHANGED;
    library->lib_Version = VERSION_NUMBER;
    library->lib_Revision = REVISION_NUMBER;
    library->lib_IdString = VERSION_STRING;

    if(!__poseidon_os3_initlib(base))
    {
        return NULL;
    }

    return base;
}

static LIBBASETYPEPTR OS3Class_Open(register LIBBASETYPEPTR base __asm("a6"))
{
    struct Library *library = OS3Class_Library(base);

    Forbid();
    POSEIDON_OS3_CurrentBase = base;

    library->lib_OpenCnt++;
    library->lib_Flags &= ~LIBF_DELEXP;

    if(!__poseidon_os3_openlib(base))
    {
        library->lib_OpenCnt--;
        Permit();
        return NULL;
    }

    Permit();
    return base;
}

static BPTR OS3Class_Close(register LIBBASETYPEPTR base __asm("a6"))
{
    BPTR seglist = BNULL;
    struct Library *library = OS3Class_Library(base);

    Forbid();
    POSEIDON_OS3_CurrentBase = base;

    __poseidon_os3_closelib(base);

    if(library->lib_OpenCnt > 0)
    {
        library->lib_OpenCnt--;
    }

    if((library->lib_OpenCnt == 0) &&
       (library->lib_Flags & LIBF_DELEXP))
    {
        seglist = OS3Class_Expunge(base);
    }

    Permit();
    return seglist;
}

static BPTR OS3Class_Expunge(register LIBBASETYPEPTR base __asm("a6"))
{
    BPTR seglist = BNULL;

    struct Library *library = OS3Class_Library(base);

    POSEIDON_OS3_CurrentBase = base;

    if(library->lib_OpenCnt == 0)
    {
        if(__poseidon_os3_expungelib(base))
        {
            seglist = OS3Class_SegList;
            Remove((struct Node *)base);
            FreeMem((UBYTE *)base - library->lib_NegSize,
                    library->lib_NegSize + library->lib_PosSize);
        }
    }
    else
    {
        library->lib_Flags |= LIBF_DELEXP;
    }

    return seglist;
}

static ULONG OS3Class_Reserved(void)
{
    return 0;
}
