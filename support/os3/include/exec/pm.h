/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_EXEC_PM_H
#define POSEIDON_OS3_EXEC_PM_H

/*
 * AROS exposes ShutdownA() action constants through <exec/pm.h>. The OS3 NDK
 * used by the current cross image does not provide this header, but imported
 * Poseidon class sources use the constants.
 */

#define SD_ACTION_POWEROFF   0
#define SD_ACTION_COLDREBOOT 1
#define SD_ACTION_KEXEC      2

#ifndef ShutdownA
#define ShutdownA(action) (((action) == SD_ACTION_COLDREBOOT) ? (ColdReboot(), TRUE) : FALSE)
#endif

#endif /* POSEIDON_OS3_EXEC_PM_H */
