/* Match panel with the score and the names of the players. Field names are a guess from the sources that use them. */
#ifndef HST_NAME_PANEL_H
#define HST_NAME_PANEL_H

#include "hst/score_panel.h"

enum { NAME_COUNT = 4, NAME_PERIOD = 120, NAME_SETS = 6 };

struct NamePanel {
    char pad000[0x5c];
    ScoreCursor *part[8];               /* 0x05c */
    ScoreSprite *sprite[187];           /* 0x07c */
    ScoreText *text[12];                /* 0x368 */
    int count;                          /* 0x398 sets shown */
    int sets[SCORE_SIDES];              /* 0x39c */
    int resultGame[SCORE_SIDES][NAME_SETS]; /* 0x3a4 */
    int mode[SCORE_SIDES];              /* 0x3d4 */
    int state[SCORE_SIDES];             /* 0x3dc */
    int wasTie;                         /* 0x3e4 */
    int tally[SCORE_SIDES][NAME_SETS];  /* 0x3e8 */
    unsigned char showRank;             /* 0x418 */
    unsigned char lastSetOnly;          /* 0x419 */
    char pad41a[2];
    int rank[SCORE_SIDES];              /* 0x41c */
    unsigned char blink;                /* 0x424 */
    char pad425[3];
    int time;                           /* 0x428 */
    int unk42c;
    int unk430;
    int unk434;
    int unk438;
    int unk43c;
    int frame;                          /* 0x440 */
};

struct NameSlot {
    short ids[6];                       /* 0x00 */
    char pad0c[2];
    unsigned char unk0e;                /* 0x0e */
    char pad0f[0x20 - 0x0f];
    unsigned short unk20;               /* 0x20 */
    char pad22[0x64 - 0x22];
    unsigned char dani;                 /* 0x64 */
    char pad65[0xc8 - 0x65];
    unsigned char unkc8;                /* 0xc8 */
    char padc9[3];
    char name[0xec - 0xcc];             /* 0xcc */
    unsigned char unkec;                /* 0xec */
    char paded[0x100 - 0xed];
    unsigned char rank;                 /* 0x100 */
    char pad101[0x108 - 0x101];
};

struct NameSetup {
    char pad00[0x18];
    NameSlot slot;                      /* 0x18 */
};

struct NamePlayer {
    char pad000[0x144];
    int control;                        /* 0x144 */
    char pad148[0x154 - 0x148];
    void *param;                        /* 0x154 */
};

struct NameGame {
    char pad00[0x3c];
    int state;                          /* 0x3c */
    char pad40[0x70 - 0x40];
    NamePlayer *player[NAME_COUNT];     /* 0x70 */
};

struct NameRules {
    char pad00[0x45];
    unsigned char hidden;               /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;                         /* 0x50 */
    bool Shown() const { return !hidden; }
};

struct ColorPair { unsigned c[2]; };

#endif
