/* History of the online matches in the save data (vs_history_data.cpp per the Sharing assert strings); the record that the
   players send each other. */
#ifndef HST_ONLINE_HISTORY_H
#define HST_ONLINE_HISTORY_H

typedef unsigned char u8;
typedef unsigned short u16;

/* Name of a console and the key of its user. */
struct Id {
    char name[16];
};
typedef unsigned long long Key;

struct User {
    Id id;               /* 0x00 */
    Key key;             /* 0x10 */
};

/* Record of the match that is sent to the other players. */
struct MatchRecord {
    User user;           /* 0x00 */
    float rating;        /* 0x18 */
    int matches;         /* 0x1c */
    int wins;            /* 0x20 */
    char comment[0x70 - 0x24]; /* 0x24 */
    int opponents;       /* 0x70 */
    int good;            /* 0x74 */
    int bad;             /* 0x78 */
    float serveRate;     /* 0x7c */
    float returnRate;    /* 0x80 */
    int row;             /* 0x84 */
    int col;             /* 0x88 */
    u8 valid;            /* 0x8c */
};

struct SlotInfo {
    int unk00[82];
    int index;           /* 0x148 */
};

struct Stats {
    char pad00[0x18];
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    char pad2c[0x38 - 0x2c];
    int unk38;
    int unk3c;
    int unk40;
    char pad44[0x5c - 0x44];
};

struct Prize {
    char pad000[0x6c];
    Stats stats[4];      /* 0x6c */
    char pad1dc[0x5a7 - 0x1dc];
    u8 hasRating;        /* 0x5a7 */
    char pad5a8[0x5ec - 0x5a8];
    float rating;        /* 0x5ec */
};

struct Game {
    char pad00[0xa0];
    Prize *prize;        /* 0xa0 */
};

struct Rules {
    char pad00[0x45];
    u8 singles;          /* 0x45 */
    char pad46[0xd8 - 0x46];
    int score[2][6];     /* 0xd8 games of each side by set */
};

/* A player met before. */
struct Opponent {
    User user;           /* 0x00 */
    char name[0x30 - 0x18]; /* 0x18 */
    float rating;        /* 0x30 */
    int matches;         /* 0x34 */
    int wins;            /* 0x38 */
    char comment[0x88 - 0x3c]; /* 0x3c */
    int beaten;          /* 0x88 matches won against this player */
    int lost;            /* 0x8c */
    int opponents;       /* 0x90 */
    int good;            /* 0x94 */
    int bad;             /* 0x98 */
    int dani;            /* 0x9c */
    float serveRate;     /* 0xa0 */
    float returnRate;    /* 0xa4 */
    int row;             /* 0xa8 */
    int col;             /* 0xac */
};

struct MatchPlayer {
    char name[0x15];     /* 0x00 */
    bool computer;       /* 0x15 */
    float rating;        /* 0x18 */
    int chara;           /* 0x1c */
    short ids[5];        /* 0x20 */
    u8 unk2a;
    u8 unk2b;
    u8 unk2c;
    u8 hand;             /* 0x2d */
    int aityaku;         /* 0x30 */
};

/* A finished match. */
struct Match {
    int playerCount;     /* 0x000 */
    int own;             /* 0x004 */
    MatchPlayer player[4]; /* 0x008 */
    bool won;            /* 0x0d8 */
    int sets;            /* 0x0dc */
    int games;           /* 0x0e0 */
    int score[5][2];     /* 0x0e4 */
    int unk10c;
    int unk110;
    int unk114;
    int unk118[2];
    int course;          /* 0x120 */
    int rank;            /* 0x124 */
    int year;            /* 0x128 */
    int month;           /* 0x12c */
    int day;             /* 0x130 */
};

#define GRID_ROWS 15
#define GRID_COLS 640

struct History {
    int matches;         /* 0x0000 */
    int wins;            /* 0x0004 */
    int opponents;       /* 0x0008 */
    int serveHits;       /* 0x000c */
    int serves;          /* 0x0010 */
    int returnHits;      /* 0x0014 */
    int returns;         /* 0x0018 */
    char comment[0x68 - 0x1c]; /* 0x001c */
    float bestRating;    /* 0x0068 */
    u16 grid[GRID_ROWS][GRID_COLS]; /* 0x006c characters and costumes used */
    int row;             /* 0x4b6c most used */
    int col;             /* 0x4b70 */
    int opponentCount;   /* 0x4b74 */
    Opponent opponent[100]; /* 0x4b78 */
    int matchCount;      /* 0x9038 */
    Match match[1];      /* 0x903c */
};

struct SaveBody {
    char pad0000[0x1394];
    float rating;        /* 0x1394 */
};

struct Save {
    int unk00;
    Id id;               /* 0x04 */
    Key key;             /* 0x18 */
    char pad20[0x80 - 0x20];
    SaveBody body;       /* 0x80 */
    char pad1418[0x86a9c - 0x1418];
    struct Options {
        char unk00;
        char pad01[3];
        int unk04;
        char pad08[4];
        int unk0c;
        char pad10[0x130 - 0x10];
        char unk130;
        char pad131[3];
        int unk134;
        int unk138;
        char pad13c[4];
        int unk140;
    } options;           /* 0x86a9c */
    char pad86be0[0x87128 - 0x86be0];
    History history;     /* 0x87128 */
};

struct Slot {
    short chara;         /* 0x00 */
    short parts[4];      /* 0x02 */
    short costume;       /* 0x0a */
    char pad0c[2];
    u8 edited;           /* 0x0e */
    char pad0f[0x20 - 0x0f];
    u16 editNumber;      /* 0x20 */
    char pad22[0x64 - 0x22];
    u8 dani;             /* 0x64 */
    u8 unk65;
    u8 hand;             /* 0x66 */
    u8 aityaku;          /* 0x67 */
    char pad68[0x9c - 0x68];
    u8 unk9c;
    u8 unk9d;
    u8 unk9e;
    char pad9f[0xc8 - 0x9f];
    u8 computer;         /* 0xc8 */
    char padc9[2];
    u8 unkcb;            /* 0xcb */
    char name[0x108 - 0xcc]; /* 0xcc */
    User user;           /* 0x108 */
};

struct Setup {
    u8 mode;             /* 0x00 */
    u8 sets;             /* 0x01 */
    u8 games;            /* 0x02 */
    u8 unk03;
    u8 unk04;
    u8 won;              /* 0x05 */
    u8 unk06;            /* 0x06 */
    char pad07[2];
    signed char unk09;
    signed char unk0a;
    char pad0b[0x14 - 0x0b];
    u8 course;           /* 0x14 */
    char pad15[0x18 - 0x15];
    Slot slot[4];        /* 0x18 */
};

struct Session;

struct Peer {
    char pad000[0x140];
    MatchRecord record;  /* 0x140 */
};

#endif
