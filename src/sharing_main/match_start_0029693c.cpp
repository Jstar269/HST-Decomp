/* HSTMATCH module=hstp_trans_main.prx start=0x0029693c end=0x002970f8 symbol=FUN_0029693c lang=c++ data=0x003a78e0 */
/* Reconstruction by an AI agent: port of match_start_00285334.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum { PEER_COUNT = 4 };

typedef unsigned char u8;

struct Str6 { char c[6]; };
struct Str16 { char c[16]; };
struct Str32 { char c[32]; };
struct Float2 { float v[2]; };
struct Float4 { float v[4]; };
struct Int4 { int v[4]; };
struct RoomWords { int w[43]; };

struct Player;
struct Record;
struct RoomInfo;

extern "C" {
void FUN_001d0330(Player *);
void FUN_000dbb20(Player *, int);
void FUN_00269ecc(Player *, const Player *);
void FUN_002946e0(Player *, const Player *);
void FUN_002970f8(RoomInfo *);
void FUN_00292650(Record *);
void FUN_0008e894(RoomInfo *);
}

/* A player as the consoles tell it to each other (0x120 bytes); the first 200 bytes are the character. */
struct Player {
    char chara[0xc8];      /* 0x00 */
    u8 unkc8;              /* 0xc8 */
    u8 unkc9;
    u8 unkca;
    u8 team;               /* 0xcb */
    Str32 name;            /* 0xcc */
    u8 unkec;              /* 0xec */
    u8 unked;
    u8 unkee;
    u8 unkef;
    u8 unkf0;
    int unkf4;             /* 0xf4 */
    int id;                /* 0xf8 */
    float unkfc;           /* 0xfc */
    u8 unk100;             /* 0x100 */
    u8 unk101;
    int unk104;            /* 0x104 */
    Str16 unk108;          /* 0x108 */
    Float2 unk118;         /* 0x118 */
    Player() { FUN_001d0330(this); }
    ~Player() { FUN_000dbb20(this, -1); }
};

struct RoomInfo {
    RoomWords words;       /* 0x00 */
    RoomInfo() { FUN_002970f8(this); }
};

/* What one console told the others (0x458 bytes). */
struct Record {
    Int4 ids;              /* 0x000 */
    int unk10;             /* 0x010 */
    u8 unk14;              /* 0x014 */
    Float4 unk18;          /* 0x018 */
    Float4 unk28;          /* 0x028 */
    Float2 unk38;          /* 0x038 */
    Player player;         /* 0x040 */
    Player rival;          /* 0x160 */
    Player rival2;         /* 0x280 */
    Str6 address;          /* 0x3a0 */
    RoomInfo info;         /* 0x3a8 */
    char pad454[4];
    Record()
    {
        FUN_00292650(this);
        FUN_0008e894(&info);
    }
    void Take(const Record &o)
    {
        ids = o.ids;
        unk10 = o.unk10;
        unk14 = o.unk14;
        unk18 = o.unk18;
        unk28 = o.unk28;
        unk38 = o.unk38;
        FUN_002946e0(&player, &o.player);
        FUN_002946e0(&rival, &o.rival);
        FUN_002946e0(&rival2, &o.rival2);
        address = o.address;
        info.words = o.info.words;
    }
};

struct Room {
    char pad0000[0x5c];
    int kind;              /* 0x005c */
    char pad0060[0x74 - 0x60];
    int team[2];           /* 0x0074 */
    char pad007c[0x80 - 0x7c];
    int pattern;           /* 0x0080 */
    char pad0084[0x1aa0 - 0x84];
    Record record[PEER_COUNT]; /* 0x1aa0 */
    u8 ready;              /* 0x2c00 */
};

struct Setup {
    char pad00[0x18];
    Player player[PEER_COUNT]; /* 0x18 */
};

struct ModeState {
    char pad00[0x0c];
    int unk0c;             /* 0x0c */
    char pad10[0x52 - 0x10];
    u8 unk52;              /* 0x52 */
};

extern "C" {
extern ModeState *DAT_003daec4;
extern u8 DAT_003e19f8;
extern void *DAT_003e1e04;       /* the ad-hoc network */
extern Setup DAT_003eaaf0;
extern int DAT_003f39a8;         /* game mode */
void *FUN_00011090(void *, const void *, unsigned);
void FUN_000be47c(void *, int, int);
void FUN_000c0c80(void *, int);
void FUN_000c0d20(void *, const int *, int);
void FUN_00244258(int *, int);
}

static inline void TakePlayer(Player &to, const Player &from)
{
    FUN_00269ecc(&to, &from);
    to.unkc8 = from.unkc8;
    to.unkc9 = from.unkc9;
    to.unkca = from.unkca;
    to.team = from.team;
    to.name = from.name;
    to.unkec = from.unkec;
    to.unked = from.unked;
    to.unkee = from.unkee;
    to.unkef = from.unkef;
    to.unkf0 = from.unkf0;
    to.unkf4 = from.unkf4;
    to.id = from.id;
    to.unkfc = from.unkfc;
    to.unk100 = from.unk100;
    to.unk101 = from.unk101;
    to.unk104 = from.unk104;
    to.unk108 = from.unk108;
    to.unk118 = from.unk118;
}

/* Hands the players that the consoles agreed on to the match, in a doubles match with the partners side by side. */
extern "C" void FUN_0029693c(Room *self)
{
    FUN_000be47c(DAT_003e1e04, 0, 0);
    if (self->kind == 1) {
        self->record[0].player.team = self->team[0];
        self->record[1].player.team = self->team[0];
        self->record[2].player.team = self->team[1];
        self->record[3].player.team = self->team[1];
        int order[PEER_COUNT] = {0, 2, 1, 3};
        Record copy[PEER_COUNT];
        FUN_00011090(copy, self->record, sizeof(copy));
        for (int i = 0; i < PEER_COUNT; i++) {
            self->record[i].Take(copy[order[i]]);
            TakePlayer(DAT_003eaaf0.player[i], self->record[i].player);
            if (self->record[i].player.unkc8)
                self->record[i].player.id = -1;
        }
        switch (self->pattern) {
        case 3:
            FUN_000c0d20(DAT_003e1e04, order, PEER_COUNT);
            break;
        case 1:
        case 0:
            order[0] = self->record[0].player.id;
            order[1] = self->record[1].player.id;
            order[2] = self->record[2].player.id;
            order[3] = self->record[3].player.id;
            FUN_000c0d20(DAT_003e1e04, order, PEER_COUNT);
            break;
        case 2:
            break;
        }
    } else {
        self->record[0].player.team = self->team[0];
        self->record[1].player.team = self->team[1];
        TakePlayer(DAT_003eaaf0.player[0], self->record[0].player);
        TakePlayer(DAT_003eaaf0.player[1], self->record[1].player);
    }
    DAT_003e19f8 = 1;
    ModeState *mode = DAT_003daec4;
    mode->unk0c = 0;
    mode->unk52 = 0;
    FUN_00244258(&DAT_003f39a8, 68);
    if (DAT_003e1e04)
        FUN_000c0c80(DAT_003e1e04, -1);
    self->ready = 0;
}
