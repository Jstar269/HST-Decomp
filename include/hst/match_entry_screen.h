#ifndef HST_MATCH_ENTRY_SCREEN_H
#define HST_MATCH_ENTRY_SCREEN_H
/* The lobby screens that list the players of the next match, and the parts of the lobby state they read
   (EBOOT.BIN 0x19d474, hstp_trans_main.prx 0x1aa91c return it). Offsets from the exact functions that include this header; names are provisional.
   The constructors are menu_screen_ctor_001a9848.cpp, result_screen_ctor_001ac388.cpp and
   screen_group_ctor_001ade94.cpp. */

enum { MATCH_PLAYERS = 4 };

struct ScreenWidget {
    virtual void Release();
    virtual void Hide(int hidden);
};

struct ScreenIcon {
    char pad00[0x24];
    int frame;              /* 0x24 */
    int baseFrame;          /* 0x28 */

    void SetFrame(int value)
    {
        frame = value;
        baseFrame = value;
    }

    void SetOffset(int offset) { frame = baseFrame + offset; }
};

struct ScreenText {
    virtual void Release();
    virtual void Hide(int hidden);
    char pad04[0xf8 - 4];
    const char *text;       /* 0x0f8 */
    char pad0fc[0x138 - 0xfc];
    int fixedSize;          /* 0x138 */
};

struct ScreenItem {
    ScreenIcon *icon;       /* 0x00 */
    int frame;              /* 0x04 */
    int unk08;
    int unk0c;
    int color;              /* 0x10 */
};

struct ScreenLabel {
    int unk00;
    ScreenText *text;       /* 0x04 */
    int unk08;
};

/* The player list (0xaa8 bytes). */
struct PlayerListScreen {
    void *helper;           /* 0x000 */
    ScreenWidget *roots[10]; /* 0x004 */
    ScreenItem items[104];  /* 0x02c */
    ScreenLabel labels[50]; /* 0x84c */
    bool shown;             /* 0xaa4 */
};

/* The team page (0x920 bytes). */
struct TeamScreen {
    void *helper;           /* 0x000 */
    ScreenWidget *roots[8]; /* 0x004 */
    ScreenItem items[106];  /* 0x024 */
    ScreenLabel labels[13]; /* 0x86c */
    int unk908[3];
    ScreenWidget *cursor;   /* 0x914 */
    int unk918[2];
};

struct DoublesSlot {
    unsigned char level;    /* 0x00 */
    char pad01[2];
};

/* What a player brings to the match: character, outfit and levels. */
struct PlayerRecord {
    short character;        /* 0x00 */
    short racket;           /* 0x02 */
    short shoes;            /* 0x04 */
    short wear;             /* 0x06 */
    short wear2;            /* 0x08 */
    short costume;          /* 0x0a */
    char pad0c[0x20 - 0xc];
    unsigned short npcTable; /* 0x20 */
    char pad22[0x67 - 0x22];
    unsigned char level;    /* 0x67 */
    char name[0x7a - 0x68]; /* 0x68 */
    short doublesCostume;   /* 0x7a */
    char pad7c[2];
    DoublesSlot slots[2];   /* 0x7e */
};

struct PlayerEntry {
    int unk00;
    PlayerRecord *record;   /* 0x04 */
    char pad08[2];
    unsigned char hidden;   /* 0x0a */
    char pad0b;
    int outfitFlags;        /* 0x0c */
    char name[0x20];        /* 0x10 */
};

struct PlayerEntries {
    PlayerEntry *data;      /* 0x00 */
    unsigned count;
    unsigned capacity;
    PlayerEntry &operator[](unsigned i) { return data[i]; }
};

struct PlayerLinks {
    char pad00[0x10];
    unsigned char joined[MATCH_PLAYERS];  /* 0x10 */
    unsigned char ready[MATCH_PLAYERS];   /* 0x14 */
};

struct NameRef {
    short id;               /* 0x00 */
};

struct MatchRules {
    char pad00[0x28];
    unsigned char kind;     /* 0x28 */
    char pad29[3];
};

struct TeamRow {
    int value;

    int Get() const { return value; }
};

struct MatchLobby {
    char pad000[0x64];
    int doublesSlot;        /* 0x064 */
    char pad068[0x88 - 0x68];
    PlayerLinks *links;     /* 0x088 */
    char pad08c[0xf4 - 0x8c];
    MatchRules rules;       /* 0x0f4 */
    char pad120[0x160 - 0x120];
    PlayerEntries players;  /* 0x160 */
    char pad16c[0x2a4 - 0x16c];
    bool online;            /* 0x2a4 */
    bool levelsShared;      /* 0x2a5 */
    char pad2a6[0x314 - 0x2a6];
    int team;               /* 0x314 */
    TeamRow teamRows[2];    /* 0x318 */
    char pad320[0x3a4 - 0x320];
    int nameKind[MATCH_PLAYERS]; /* 0x3a4 */
    NameRef *names[MATCH_PLAYERS]; /* 0x3b4 */

    int NameKind(int i) { return nameKind[i]; }
    NameRef *Name(int i) { return names[i]; }
};

struct LocalProfile {
    char pad00[0x20];
    char name[0x20];        /* 0x20 */
};

/* Where a player's shown name comes from. */
enum { NAME_LOCAL = 0, NAME_CHARACTER = 1, NAME_NPC = 2, NAME_NETWORK = 3 };
/* Text tables of the message lookup (EBOOT.BIN 0x1fea10, hstp_trans_main.prx 0x20d1e0). */
enum { TEXT_CHARACTER = 7, TEXT_LEVEL = 11, TEXT_NPC = 12, TEXT_COMMON = 19 };
#endif
