/* HSTMATCH module=EBOOT.BIN start=0x00285334 end=0x00285af0 symbol=FUN_00285334 lang=c++ data=0x002fe9b8 */
/* Reconstruction by an AI agent from the disassembly (fields of the player from assign_002831c0.cpp and copy_entry_state_00282518.c); exact match verified; names and types await human review. */
#include "hst/room_record.h"

typedef unsigned char u8;

extern "C" {
void FUN_001c2118(Player *);
void FUN_000d7e30(Player *, int);
void FUN_00259a1c(Player *, const Player *);
void FUN_002831c0(Player *, const Player *);
void FUN_00285af0(RoomInfo *);
void FUN_00281238(Record *);
void FUN_0008d148(RoomInfo *);
}

inline Player::Player() { FUN_001c2118(this); }
inline Player::~Player() { FUN_000d7e30(this, -1); }
inline RoomInfo::RoomInfo() { FUN_00285af0(this); }
inline Record::Record()
{
    FUN_00281238(this);
    FUN_0008d148(&info);
}

inline void Record::Take(const Record &o)
{
    ids = o.ids;
    unk10 = o.unk10;
    unk14 = o.unk14;
    unk18 = o.unk18;
    unk28 = o.unk28;
    unk38 = o.unk38;
    FUN_002831c0(&player, &o.player);
    FUN_002831c0(&rival, &o.rival);
    FUN_002831c0(&rival2, &o.rival2);
    address = o.address;
    info.words = o.info.words;
}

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
extern ModeState *DAT_00331b84;
extern u8 DAT_003386b8;
extern void *DAT_00338ac4;       /* the ad-hoc network */
extern Setup DAT_003417b8;
extern int DAT_0034a678;         /* game mode */
void *FUN_00011090(void *, const void *, unsigned);
void FUN_000bb034(void *, int, int);
void FUN_000bd704(void *, int);
void FUN_000bd7a4(void *, const int *, int);
void FUN_00234158(int *, int);
}

static inline void TakePlayer(Player &to, const Player &from)
{
    FUN_00259a1c(&to, &from);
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
extern "C" void FUN_00285334(Room *self)
{
    FUN_000bb034(DAT_00338ac4, 0, 0);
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
            TakePlayer(DAT_003417b8.player[i], self->record[i].player);
            if (self->record[i].player.unkc8)
                self->record[i].player.id = -1;
        }
        switch (self->pattern) {
        case 3:
            FUN_000bd7a4(DAT_00338ac4, order, PEER_COUNT);
            break;
        case 1:
        case 0:
            order[0] = self->record[0].player.id;
            order[1] = self->record[1].player.id;
            order[2] = self->record[2].player.id;
            order[3] = self->record[3].player.id;
            FUN_000bd7a4(DAT_00338ac4, order, PEER_COUNT);
            break;
        case 2:
            break;
        }
    } else {
        self->record[0].player.team = self->team[0];
        self->record[1].player.team = self->team[1];
        TakePlayer(DAT_003417b8.player[0], self->record[0].player);
        TakePlayer(DAT_003417b8.player[1], self->record[1].player);
    }
    DAT_003386b8 = 1;
    ModeState *mode = DAT_00331b84;
    mode->unk0c = 0;
    mode->unk52 = 0;
    FUN_00234158(&DAT_0034a678, 68);
    if (DAT_00338ac4)
        FUN_000bd704(DAT_00338ac4, -1);
    self->ready = 0;
}
