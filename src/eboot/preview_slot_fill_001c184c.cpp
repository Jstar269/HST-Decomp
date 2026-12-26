/* HSTMATCH module=EBOOT.BIN start=0x001c184c end=0x001c19e4 symbol=FUN_001c184c lang=c++ */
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
extern Settings *DAT_003415a8;
extern void *DAT_0034a77c;
void *FUN_0016bb98(int item, void *rows);
ItemInfo *FUN_00193474(int item);
const char *FUN_001fea10(int bank, int group, int index);
int FUN_0024dd40(void *table, float level);
void FUN_001c1c50(int idx, const char *name, int id, unsigned short a, unsigned short b, unsigned short c,
                  unsigned short d, short e, bool f0, bool f1, bool f2, int i3, int i4, void *i5, int i6, void *p7,
                  int i8, int i9, unsigned char c10, int i11, unsigned char c12, void *i13, int i14,
                  unsigned char c15, void *src);
}

/* Puts the current item into the preview slot. */
extern "C" void FUN_001c184c(void *owner, ItemRow *row, int side)
{
    int item = DAT_003415a8->item;
    if (item == ITEM_NONE) {
        return;
    }
    if (item == ITEM_RANDOM) {
        return;
    }
    short unk02 = row->unk02;
    ItemCell *cell = &row->cells[row->cell];
    ItemInfo *info = FUN_00193474(item);
    int unk10d4 = DAT_003415a8->unk10d4;
    int state = DAT_003415a8->states.Get(item);
    FUN_001c1c50(SLOT_PREVIEW, FUN_001fea10(12, 0, item), item, cell->parts[0], cell->parts[1], cell->parts[2],
                 cell->parts[3], unk02, cell->unk09 != 0, cell->unk0a != 0, cell->unk08 != 0, side, unk10d4,
                 FUN_0016bb98(item, info->rows), item, info->rows, state, 0, 0,
                 FUN_0024dd40(DAT_0034a77c, row->level), 0, owner, 0, 0, info);
}
