/* HSTMATCH module=EBOOT.BIN start=0x001c19e4 end=0x001c1c50 symbol=FUN_001c19e4 lang=c++ helpers=FUN_001be424@0x001be424-0x001be450 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define ITEM_COUNT 15
#define SLOT_MAIN 0
#define SLOT_COUNT 4

/* One colour choice of an item. */
struct ItemCell {
    unsigned short parts[4];
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
};

struct ItemRow {
    unsigned char unk00;
    unsigned char cell;     /* 0x01 index of the chosen cell */
    short unk02;
    float level;            /* 0x04 */
    ItemCell cells[4];      /* 0x08 */
};

struct ItemDb {
    int unk00;
    ItemRow rows[ITEM_COUNT]; /* 0x004 */
    char pad34c[0x1038 - 0x34c];
    unsigned short unk1038;

    ItemRow *Row(int item)
    {
        if (item >= 0 && item < ITEM_COUNT) {
            return &rows[item];
        }
        return 0;
    }
};

/* Rules of the next match. */
struct MatchRules {
    ItemDb *items;
    char pad04[0x20 - 4];
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int sets;               /* 0x30 */
    int games;              /* 0x34 */
    int unk38;
    int unk3c;
};

struct MatchPlayer {
    char pad000[0x120];
};

/* Match work area. */
struct MatchWork {
    unsigned char unk00;
    unsigned char sets;     /* 0x001 */
    unsigned char games;    /* 0x002 */
    unsigned char unk03;
    unsigned char unk04;
    char pad05[2];
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    char pad0b[0x14 - 0xb];
    unsigned char unk14;
    char pad15[3];
    MatchPlayer players[SLOT_COUNT]; /* 0x018 */
    unsigned char unk498;
    unsigned char unk499;
    unsigned char unk49a;
};

struct Costume {
    char pad000[0x130];
    unsigned char unk130;
};

struct ItemInfo {
    char pad00[0x68];
    char rows[1];           /* 0x68 */
};

struct ItemStates {
    char pad0000[0x1025];
    unsigned char state[ITEM_COUNT]; /* 0x1025 */

    int Get(int item)
    {
        if (item >= 0 && item < ITEM_COUNT) {
            return state[item];
        }
        return 1;
    }
};

struct Settings {
    char pad0000[0x20];
    char name[0x60];        /* 0x0020 */
    ItemStates states;      /* 0x0080 */
    char pad10b4[0x10be - 0x10b4];
    unsigned short item;    /* 0x10be */
    char pad10c0[0x10d4 - 0x10c0];
    int unk10d4;
    char pad10d8[0x86a9c - 0x10d8];
    Costume costume;        /* 0x86a9c */
};

extern "C" {
extern Settings *DAT_003415a8;
extern MatchWork DAT_003417b8;
extern MatchRules DAT_00341ccc;
extern void *DAT_00341d04;
extern void *DAT_0034a77c;
extern char DAT_002ea298[]; /* "SetNum=%d\n" */
extern char DAT_002ea2a4[]; /* "GameNum=%d\n" */
void *FUN_0016bb98(int item, void *rows);
ItemInfo *FUN_00193474(int item);
static void FUN_001be424(...)
{
}
int FUN_0024dd40(void *table, float level);
void FUN_001c1c50(int idx, const char *name, int id, unsigned short a, unsigned short b, unsigned short c,
                  unsigned short d, int e, bool f0, bool f1, bool f2, int i3, int i4, void *i5, int i6, void *p7,
                  int i8, int i9, unsigned char c10, int i11, unsigned char c12, void *i13, int i14,
                  unsigned char c15, void *src);
}

/* Fills the main slot of the match with the given item and copies the rules to the work area. */
extern "C" void FUN_001c19e4(int item, int side, int unk498, unsigned char unk499, unsigned char unk04)
{
    void *owner = DAT_00341d04;
    MatchWork *work = &DAT_003417b8;
    MatchRules *rules = &DAT_00341ccc;
    ItemRow *row = DAT_00341ccc.items->Row(item);
    Costume *costume = &DAT_003415a8->costume;
    int unk02 = row->unk02;
    ItemCell *cell = &row->cells[row->cell];
    ItemInfo *info = FUN_00193474(item);
    Settings *settings = DAT_003415a8;
    int state = DAT_003415a8->states.Get(item);
    FUN_001c1c50(SLOT_MAIN, settings->name, item, cell->parts[0], cell->parts[1], cell->parts[2],
                 cell->parts[3], unk02, cell->unk09 != 0, cell->unk0a != 0, cell->unk08 != 0, side, settings->unk10d4,
                 FUN_0016bb98(item, info->rows), item, info->rows, state, costume->unk130, 0,
                 FUN_0024dd40(DAT_0034a77c, row->level), 0, owner, 0, 0, info);
    work->unk14 = rules->items->unk1038;
    work->unk498 = unk498;
    work->unk499 = unk499;
    work->unk49a = 0;
    FUN_001be424(DAT_002ea298, rules->sets);
    FUN_001be424(DAT_002ea2a4, rules->games);
    work->unk04 = unk04;
    work->unk08 = rules->unk3c;
    work->unk07 = rules->unk38;
    work->unk0a = rules->unk28;
    work->unk09 = rules->unk24;
    work->unk03 = rules->unk2c;
    work->games = rules->games;
    work->sets = rules->sets;
    work->unk00 = rules->unk20;
}
