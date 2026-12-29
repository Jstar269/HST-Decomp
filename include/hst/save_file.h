/* The part of the save data that the lobby sources read and write (DAT_003415a8; DAT_003ea8e8 in the Sharing module).
   hst/online_history.h describes the history of the online matches in the same block, at 0x87128. */
#ifndef HST_SAVE_FILE_H
#define HST_SAVE_FILE_H

#include "hst/types.h"

/* Bits of SaveFile.flags. */
#define SAVE_FLAG_PLAYING 1   /* a lobby match is running */
#define SAVE_FLAG_UNK2 2

#define SAVE_CHARACTER_COUNT 15

typedef struct SaveFile {
    char pad00000[0x80];
    int table[1];             /* 0x00080 setup table, passed by address; extent unknown */
    char pad00084[0xc208 - 0x84];
    u8 unkc208;               /* 0x0c208 bit 1 is tested */
    char padc209[0xd4d0 - 0xc209];
    int streak;               /* 0x0d4d0 matches won in a row, negative for matches lost */
    int unkd4d4;              /* 0x0d4d4 */
    int unkd4d8;              /* 0x0d4d8 */
    int unkd4dc;              /* 0x0d4dc */
    u32 unkd4e0;              /* 0x0d4e0 value stored together with SAVE_FLAG_UNK2 */
    short disconnects;        /* 0x0d4e4 */
    short unseen[SAVE_CHARACTER_COUNT]; /* 0x0d4e6 matches since each character was met */
    u16 flags;                /* 0x0d504 SAVE_FLAG_* */
    char padd506[0xe020 - 0xd506];
    int unke020;              /* 0x0e020 */
    int unke024;              /* 0x0e024 */
    char pade028[0xe044 - 0xe028];
    int bestRank;             /* 0x0e044 */
    int bestScore;            /* 0x0e048 */
    u8 unke04c;               /* 0x0e04c */
    u8 played;                /* 0x0e04d */
    u8 unke04e;               /* 0x0e04e */
    u8 unke04f;               /* 0x0e04f */
    u8 unke050;               /* 0x0e050 */
} SaveFile;

#endif
