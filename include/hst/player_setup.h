/* The chosen setup of a player: the table DAT_003417b8 (DAT_003eaaf0 in hstp_trans_main.prx), one record for each player. */
#ifndef HST_PLAYER_SETUP_H
#define HST_PLAYER_SETUP_H

typedef struct PlayerSetup {
    char pad000[0x18];
    short chara;                /* 0x018 */
    char pad01a[0x22 - 0x1a];
    short unk22;                /* 0x022 number of a costume to the history grid, of a racket to the loading hints */
    char pad024[0x7e - 0x24];
    unsigned char hand;         /* 0x07e 1: right */
    char pad07f[0x104 - 0x7f];
    unsigned char unk104;       /* 0x104 */
    char pad105[0x120 - 0x105];
} PlayerSetup;                  /* size 0x120 */

#endif
