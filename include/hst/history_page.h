/* Page 3 of the VS history: the rows of stored matches and one stored match. C++ only. */
#ifndef HST_HISTORY_PAGE_H
#define HST_HISTORY_PAGE_H

enum { HISTORY_ROWS = 5, HISTORY_CELLS = 26, HISTORY_PLAYERS = 4, HISTORY_SETS = 5 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

/* Rectangle or numbered sprite of the page's layout. */
struct Sprite {
    unsigned color;                     /* 0x00 */
    short left;                         /* 0x04 */
    short top;                          /* 0x06 */
    short right;                        /* 0x08 */
    short bottom;                       /* 0x0a */
    char pad0c[0x24 - 0xc];
    int tile;                           /* 0x24 */
    int shownTile;                      /* 0x28 */
};

struct Text {
    char pad00[0xf8];
    const char *text;                   /* 0x0f8 */
    char padfc[0x118 - 0xfc];
    unsigned shadow;                    /* 0x118 */
    int pad11c;
    Vec4 shadowColor;                   /* 0x120 */
    char pad130[8];
    int align;                          /* 0x138 */
};

struct TextCell { char unk0; char text[63]; };

/* Number of three digits. */
struct Number {
    virtual void m0();
    virtual void Hide(bool hidden);
};

struct IndexList { int *data; unsigned size; unsigned cap; };

struct Camera;

/* Page 3 of the VS history: its 26 sprites per kind, a grid of texts and one camera per player. */
struct HistoryPage {
    char pad0000[0x78];
    Sprite *sprite[136];                /* 0x0078 */
    char pad0298[0x310 - 0x298];
    Sprite *match[HISTORY_ROWS][136];   /* 0x0310 */
    char pad0db0[0xe18 - 0xdb0];
    Text *cell[HISTORY_ROWS][HISTORY_CELLS]; /* 0x0e18 */
    Number *number[HISTORY_ROWS]; /* 0x1020 */
    char pad1034[0x103c - 0x1034];
    TextCell text[HISTORY_ROWS][HISTORY_CELLS]; /* 0x103c */
    char pad30bc[4];
    int kind;                           /* 0x30c0 what the rows show: names, characters or the sets */
    bool side;                          /* 0x30c4 */
    unsigned char open;                 /* 0x30c5 */
    char pad30c6[2];
    int cursor;                         /* 0x30c8 */
    int top;                            /* 0x30cc */
    char pad30d0[0x30e4 - 0x30d0];
    struct HistoryEntry *first;         /* 0x30e4 match of the first row */
    struct HistoryEntry *shown;         /* 0x30e8 match whose players are all loaded */
    IndexList list[2];                  /* 0x30ec */
    struct FaceView *face[HISTORY_PLAYERS]; /* 0x3104 */
    bool loading;                       /* 0x3114 the players of the first match are being loaded */
    char pad3115[3];
    int faces;                          /* 0x3118 how many are shown */
    struct Motion *motion;              /* 0x311c */
    int wait;                           /* 0x3120 frames before the first one is loaded */
    int unk3124;                        /* 0x3124 */
    Camera *camera[HISTORY_PLAYERS];    /* 0x3128 */
};

/* Stored match (308 bytes). */
struct MatchSet { int games[2]; };
struct HistoryPlayer {
    char name[0x18];
    float rate;                         /* 0x18 */
    int chara;                          /* 0x1c from 1000 on the made ones */
    char pad20[0x30 - 0x20];
    int look;                           /* 0x30 */
};
struct HistoryEntry {
    int kind;                           /* 0x000 doubles from 3 on */
    int self;                           /* 0x004 the player of this console */
    HistoryPlayer player[HISTORY_PLAYERS]; /* 0x008 */
    bool rated;                         /* 0xd8 counts for the rating */
    char pad0d9[3];
    int sets[2];                        /* 0xdc */
    MatchSet set[HISTORY_SETS];         /* 0xe4 */
    int lost;                           /* 0x10c */
    int name[2];                        /* 0x110 */
    int unk118;                         /* 0x118 */
    int unk11c;                         /* 0x11c */
    int court;                          /* 0x120 */
    int unk124;                         /* 0x124 */
    char pad128[0x134 - 0x128];
};
/* Group, picture and first tile of a sprite in the layout. */
struct SpriteDef { int group; const char *name; int tile; };

#endif
