/* The room of a wireless match with all its records (adhoc_matching.cpp in the Sharing module), as the room's frame
   function works on it; hst/match_room.h has the view of the function that prepares it. C++ only; names provisional. */
#ifndef HST_ADHOC_ROOM_H
#define HST_ADHOC_ROOM_H

#include "hst/match_profile.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same functions have other addresses there. */
#ifdef HST_SHARING_MAIN
#define CharaAssign FUN_00269ecc
#define PlayerEntryAssign FUN_00296838
#else
#define CharaAssign FUN_00259a1c
#define PlayerEntryAssign FUN_00285230
#endif

struct CharaData;
struct PlayerEntry;
extern "C" {
CharaData *CharaAssign(CharaData *, const CharaData *);
PlayerEntry *PlayerEntryAssign(PlayerEntry *, const PlayerEntry *);
}

enum { ROOM_PEERS = 4, NAME_SIZE = 32, SEQ_INFO_SIZE = 0x458, ROOM_INFO_SIZE = 0x4e4 };

struct TwoWords { float a, b; };
struct FourBytes { unsigned char v[4]; };
struct HardwareAddress { char b[6]; };

/* What the consoles exchange about one character. */
struct CharaData {
    char bytes[0xc8];
    CharaData &operator=(const CharaData &other)
    {
        CharaAssign(this, &other);
        return *this;
    }
};

/* One player as the room's host announces it. */
struct PlayerEntry : CharaData {
    unsigned char level;                /* 0xc8 */
    char name[35];                      /* 0xc9 */
    float unkec;                        /* 0xec */
    unsigned char unkf0;
    unsigned char unkf1;
    PlayerEntry();
    PlayerEntry &operator=(const PlayerEntry &other)
    {
        PlayerEntryAssign(this, &other);
        return *this;
    }
};

/* Rules that the host has chosen: the values of the option menu's rows and what goes with them. */
enum RoomRule { RULE_KIND, RULE_TEAMS, RULE_COUNT = 7 };  /* RULE_TEAMS is zero for a game of two */
struct RoomRules {
    int value[RULE_COUNT];              /* 0x00 */
    int unk1c[2];                       /* 0x1c */
    unsigned char unk24[2];             /* 0x24 */
};
struct ShortProfile { short v[54]; };

/* The part of the room that the host announces. */
struct RoomInfo {
    unsigned char unk00;
    unsigned char unk01;                /* a room of friends: a player is asked before entering */
    int unk04;
    HardwareAddress address;            /* 0x08 */
    TwoWords unk10;                     /* 0x10 */
    char title[NAME_SIZE];              /* 0x18 */
    char comment[NAME_SIZE];            /* 0x38 */
    RoomRules rules;                    /* 0x58 */
    int teamPattern;                    /* 0x80 */
    int unk84;
    int players;                        /* 0x88 */
    int vacancies;                      /* 0x8c */
    FourBytes isHost;                   /* 0x90 */
    PlayerEntry entries[ROOM_PEERS];    /* 0x94 */
    ShortProfile profile;               /* 0x464 */
    unsigned char unk4d0;
    unsigned char unk4d1;
    int unk4d4;
    int unk4d8;
    unsigned char unk4dc;
    int unk4e0;
};

/* A player as each console keeps it. */
struct SeqPlayer : CharaData {
    unsigned char level, unkc9, unkca, unkcb;   /* 0xc8 */
    char name[NAME_SIZE];               /* 0xcc */
    unsigned char unkec;                /* 0xec */
    unsigned char active;               /* 0xed */
    unsigned char fromHost;             /* 0xee */
    unsigned char unkef, unkf0;
    int seat;                           /* 0xf4 */
    int peer;                           /* 0xf8 */
    float unkfc;                        /* 0xfc */
    unsigned char unk100, unk101;
    int unk104;
    char unk108[16];                    /* 0x108 */
    TwoWords unk118;                    /* 0x118 */
    SeqPlayer();
    ~SeqPlayer();
};

/* Sequence record of one console. */
struct SeqRecord {
    int ids[ROOM_PEERS];                /* 0x000 peer in each seat, -1 when free */
    int wantedSeat;                     /* 0x010 */
    char pad014[0x40 - 0x14];
    SeqPlayer player[3];                /* 0x040 */
    HardwareAddress address;            /* 0x3a0 */
    char pad3a6[SEQ_INFO_SIZE - 0x3a6];
};

struct AdhocRoom {
    RoomInfo info;                      /* 0x0000 */
    int unk4e4;
    SeqRecord own;                      /* 0x04e8 */
    SeqRecord received[ROOM_PEERS];     /* 0x0940 */
    SeqRecord shown[ROOM_PEERS];        /* 0x1aa0 */
    unsigned char ready;                /* 0x2c00 */
    unsigned char isHost;               /* 0x2c01 */
    unsigned char leaving;              /* 0x2c02 */
    unsigned char closing;              /* 0x2c03 */
    int unk2c04;
    int cursor;                         /* 0x2c08 */
    int found;                          /* 0x2c0c */
    int netState;                       /* 0x2c10 */
    int frame;                          /* 0x2c14 */
    int noticeDelay;                    /* 0x2c18 */
    int unk2c1c;
    SeqRecord unk2c20;                  /* 0x2c20 */
    SeqRecord joining;                  /* 0x3078 the player who asks to enter */
    int joinRequests;                   /* 0x34d0 */
    char question[0x400];               /* 0x34d4 */
    unsigned char busy;                 /* 0x38d4 */
    int waited;                         /* 0x38d8 */
    const SeqRecord &GetReceived(int i) const { return received[i]; }
};

#endif
