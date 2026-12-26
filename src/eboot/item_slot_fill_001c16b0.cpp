/* HSTMATCH module=EBOOT.BIN start=0x001c16b0 end=0x001c184c symbol=FUN_001c16b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, types from preview_slot_fill_001c184c.cpp; exact match verified; MATCH-PENDING matching idiom: the parameter is copied to a const local; names and types await human review. */

#define ITEM_COUNT 15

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

struct ItemInfo {
    char pad00[0x68];
    char rows[1];           /* 0x68 */
};

struct ItemStates {
    char pad0000[0x1025];
    unsigned char state[ITEM_COUNT]; /* 0x1025 */
};

struct SettingsTail {
    char pad000[0x130];
    unsigned char unk130;
};

struct Settings {
    char pad0000[0x20];
    char name[0x60];        /* 0x0020 */
    ItemStates states;      /* 0x0080 */
    char pad10b4[0x10d4 - 0x10b4];
    int unk10d4;
    char pad10d8[0x86a9c - 0x10d8];
    SettingsTail tail;      /* 0x86a9c */
};

extern "C" {
extern Settings *DAT_003415a8;
extern void *DAT_0034a77c;
void *FUN_0016bb98(int item, void *rows);
ItemInfo *FUN_00193474(int item);
int FUN_0024dd40(void *table, float level);
void FUN_001c1c50(int idx, const char *name, int id, unsigned short a, unsigned short b, unsigned short c,
                  unsigned short d, int e, bool f0, bool f1, bool f2, int i3, int i4, void *i5, int i6, void *p7,
                  int i8, int i9, unsigned char c10, int i11, unsigned char c12, void *i13, int i14,
                  unsigned char c15, void *src);
}

/* Puts an item, with the name from the settings, into one slot. */
extern "C" void FUN_001c16b0(int slot, int id, ItemRow *row, void *owner, int side, unsigned char flag)
{
    const int item = id;
    SettingsTail *tail = &DAT_003415a8->tail;
    int unk02 = row->unk02;
    ItemCell *cell = &row->cells[row->cell];
    ItemInfo *info = FUN_00193474(item);
    Settings *settings = DAT_003415a8;
    ItemStates *states = &settings->states;
    int state;
    if (item >= 0 && item < ITEM_COUNT)
        state = states->state[item];
    else
        state = 1;
    FUN_001c1c50(slot, settings->name, item, cell->parts[0], cell->parts[1], cell->parts[2], cell->parts[3], unk02,
                 cell->unk09 != 0, cell->unk0a != 0, cell->unk08 != 0, side, settings->unk10d4,
                 FUN_0016bb98(item, info->rows), item, info->rows, state, tail->unk130, 0,
                 FUN_0024dd40(DAT_0034a77c, row->level), 0, owner, flag, 0, info);
}
