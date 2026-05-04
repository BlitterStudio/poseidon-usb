/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_SCSI_VALUES_H
#define POSEIDON_OS3_SCSI_VALUES_H

/*
 * Minimal SCSI status, peripheral type, and sense-key definitions used by the
 * imported Poseidon massstorage class.
 */

#define SCSI_GOOD            0x00
#define SCSI_CHECK_CONDITION 0x02

#define PDT_MASK             0x1f
#define PDT_WORM             0x04
#define PDT_CDROM            0x05

#define SK_MASK              0x0f
#define SK_NOT_READY         0x02
#define SK_ILLEGAL_REQUEST   0x05
#define SK_UNIT_ATTENTION    0x06
#define SK_DATA_PROTECT      0x07

#endif /* POSEIDON_OS3_SCSI_VALUES_H */
