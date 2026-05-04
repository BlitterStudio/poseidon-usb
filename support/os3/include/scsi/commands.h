/* SPDX-License-Identifier: APL-1.1 */
#ifndef POSEIDON_OS3_SCSI_COMMANDS_H
#define POSEIDON_OS3_SCSI_COMMANDS_H

/*
 * Minimal SCSI command opcode set used by the imported Poseidon massstorage
 * class. These names come from the AROS scsi/commands.h header.
 */

#define SCSI_TEST_UNIT_READY                 0x00
#define SCSI_REQUEST_SENSE                   0x03
#define SCSI_INQUIRY                         0x12
#define SCSI_MODE_SELECT_6                   0x15
#define SCSI_MODE_SENSE_6                    0x1a
#define SCSI_LOG_SELECT                      0x4c
#define SCSI_LOG_SENSE                       0x4d
#define SCSI_MODE_SELECT_10                  0x55
#define SCSI_MODE_SENSE_10                   0x5a

#define SCSI_DA_READ_6                       0x08
#define SCSI_DA_WRITE_6                      0x0a
#define SCSI_DA_SEEK_6                       0x0b
#define SCSI_DA_START_STOP_UNIT              0x1b
#define SCSI_DA_READ_10                      0x28
#define SCSI_DA_WRITE_10                     0x2a
#define SCSI_DA_SEEK_10                      0x2b
#define SCSI_DA_READ_CAPACITY                0x25
#define SCSI_DA_READ_16                      0x88
#define SCSI_DA_WRITE_16                     0x8a

#define SCSI_CD_READ_TOC                     0x43
#define SCSI_CD_PAUSE_RESUME                 0x4b
#define SCSI_CD_PLAY_AUDIO_10                0x45
#define SCSI_CD_PLAY_AUDIO_12                0xa5
#define SCSI_CD_PLAY_AUDIO_MSF               0x47
#define SCSI_CD_PLAY_AUDIO_TRACK_INDEX       0x48
#define SCSI_CD_PLAY_TRACK_RELATIVE_10       0x49
#define SCSI_CD_PLAY_TRACK_RELATIVE_12       0xa9
#define SCSI_CD_BLANK                        0xa1
#define SCSI_CD_CLOSE_TRACK                  0x5b
#define SCSI_CD_GET_CONFIGURATION            0x46
#define SCSI_CD_GET_EVENT_STATUS_NOTIFICATION 0x4a
#define SCSI_CD_GET_PERFORMANCE              0xac
#define SCSI_CD_LOAD_UNLOAD_MEDIUM           0xa6
#define SCSI_CD_MECHANISM_STATUS             0xbd
#define SCSI_CD_PRE_FETCH                    0x34
#define SCSI_CD_PREVENT_ALLOW_MEDIUM_REMOVAL 0x1e
#define SCSI_CD_READ_HEADER                  0x44
#define SCSI_CD_READ_SUB_CHANNEL             0x42

#endif /* POSEIDON_OS3_SCSI_COMMANDS_H */
