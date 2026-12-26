/* HSTMATCH module=hstp_trans_main.prx start=0x001cfa60 end=0x001cfbf8 symbol=FUN_001cfa60 lang=c++ */
/* Clone of src/eboot/preview_slot_fill_001c184c.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define ITEM_COUNT 15
#define ITEM_NONE 0x7fff
#define ITEM_RANDOM 0x7ffe
#define SLOT_PREVIEW 2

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

    int Get(int item)
    {
        if (item >= 0 && item < ITEM_COUNT) {
            return state[item];
        }
        return 1;
    }
};

struct Settings {
    char pad0000[0x80];
    ItemStates states;      /* 0x0080 */
    char pad10b4[0x10be - 0x10b4];
    unsigned short item;    /* 0x10be */
    char pad10c0[0x10d4 - 0x10c0];
    int unk10d4;
};

extern "C" {
extern Settings *DAT_003ea8e8;
extern void *DAT_003f3aac;
void *FUN_00177d88(int item, void *rows);
ItemInfo *FUN_0019fc84(int item);
const char *FUN_0020d1e0(int bank, int group, int index);
int FUN_0025df78(void *table, float level);
void FUN_001cfe64(int idx, const char *name, int id, unsigned short a, unsigned short b, unsigned short c,
                  unsigned short d, short e, bool f0, bool f1, bool f2, int i3, int i4, void *i5, int i6, void *p7,
                  int i8, int i9, unsigned char c10, int i11, unsigned char c12, void *i13, int i14,
                  unsigned char c15, void *src);
}

/* Puts the current item into the preview slot. */
extern "C" void FUN_001cfa60(void *owner, ItemRow *row, int side)
{
    int item = DAT_003ea8e8->item;
    if (item == ITEM_NONE) {
        return;
    }
    if (item == ITEM_RANDOM) {
        return;
    }
    short unk02 = row->unk02;
    ItemCell *cell = &row->cells[row->cell];
    ItemInfo *info = FUN_0019fc84(item);
    int unk10d4 = DAT_003ea8e8->unk10d4;
    int state = DAT_003ea8e8->states.Get(item);
    FUN_001cfe64(SLOT_PREVIEW, FUN_0020d1e0(12, 0, item), item, cell->parts[0], cell->parts[1], cell->parts[2],
                 cell->parts[3], unk02, cell->unk09 != 0, cell->unk0a != 0, cell->unk08 != 0, side, unk10d4,
                 FUN_00177d88(item, info->rows), item, info->rows, state, 0, 0,
                 FUN_0025df78(DAT_003f3aac, row->level), 0, owner, 0, 0, info);
}
