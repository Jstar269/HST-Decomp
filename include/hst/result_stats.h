/* What the result screen shows of a match: the counters of every player and the setup of the players. */
#ifndef HST_RESULT_STATS_H
#define HST_RESULT_STATS_H

/* Counters of one player. */
struct PlayStats {
    char pad00[0x14];
    float serve;                        /* 0x14 fastest serve */
    unsigned point;                     /* 0x18 */
    unsigned winner;                    /* 0x1c */
    unsigned ace;                       /* 0x20 */
    unsigned miss;                      /* 0x24 */
    unsigned fault;                     /* 0x28 */
    int net[4];                         /* 0x2c */
    int hard;                           /* 0x3c */
    int fore;                           /* 0x40 */
    char pad44[4];
    unsigned dive;                      /* 0x48 */
    int maru;                           /* 0x4c shots with each of the three buttons */
    int batu;                           /* 0x50 */
    int sankaku;                        /* 0x54 */
    float distance;                     /* 0x58 */
};

struct MatchStats {
    int unk00;
    PlayStats player[4];                /* 0x004 */
    char pad174[0x188 - 0x174];
    int rally;                          /* 0x188 longest rally */
    int time;                           /* 0x18c in frames, 30 a second */
};

struct ResultPlayer {
    char pad00[0x64];
    unsigned char grade;                /* 0x64 */
    unsigned char unk65;                /* 0x65 1 to 5 */
    char pad66;
    unsigned char hardShots;            /* 0x67 */
    char pad68[0xcc - 0x68];
    char name[0x100 - 0xcc];            /* 0xcc */
    unsigned char team;                 /* 0x100 */
    char pad101[0x120 - 0x101];
};

struct ResultSetup {
    unsigned char mode;                 /* 0x00 1: doubles */
    unsigned char sets;                 /* 0x01 */
    unsigned char games;                /* 0x02 */
    unsigned char tieBreak;             /* 0x03 */
    char pad04[0x18 - 0x04];
    ResultPlayer player[4];             /* 0x18 */
};

#endif
