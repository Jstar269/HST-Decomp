/* HSTMATCH module=hstp_trans_main.prx start=0x001cf8c4 end=0x001cfa60 symbol=FUN_001cf8c4 lang=c++ */
/* Reconstruction by an AI agent: port of item_slot_fill_001c16b0.cpp from the other module, addresses taken from the disassembly; exact match verified; corrected by an AI agent (Claude Code, claude-opus-5-6): the second parameter has the enum type of the characters, as in the wait page, and the state comes from a member function; MATCH-PENDING matching idiom: the parameter is copied into the local `id`, which only gives it a register of its own; names and types await human review. */

#include "hst/mt_chara.h"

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
    unsigned char state[eMT_CHARA_NUM]; /* 0x1025 */

    int Get(int id) const
    {
        if (id >= 0 && id < eMT_CHARA_NUM)
            return state[id];
        return 1;
    }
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
extern Settings *DAT_003ea8e8;
extern void *DAT_003f3aac;
void *FUN_00177d88(int item, void *rows);
ItemInfo *FUN_0019fc84(int item);
int FUN_0025df78(void *table, float level);
void FUN_001cfe64(int idx, const char *name, int id, unsigned short a, unsigned short b, unsigned short c,
                  unsigned short d, int e, bool f0, bool f1, bool f2, int i3, int i4, void *i5, int i6, void *p7,
                  int i8, int i9, unsigned char c10, int i11, unsigned char c12, void *i13, int i14,
                  unsigned char c15, void *src);
}

/* Puts a character, with the name from the settings, into one slot of the match. */
extern "C" void FUN_001cf8c4(int slot, MtChara chara, ItemRow *row, void *owner, int side, unsigned char flag)
{
    int id = chara;
    SettingsTail *tail = &DAT_003ea8e8->tail;
    int unk02 = row->unk02;
    ItemCell *cell = &row->cells[row->cell];
    ItemInfo *info = FUN_0019fc84(id);
    Settings *settings = DAT_003ea8e8;
    int state = DAT_003ea8e8->states.Get(id);
    FUN_001cfe64(slot, settings->name, id, cell->parts[0], cell->parts[1], cell->parts[2], cell->parts[3], unk02,
                 cell->unk09 != 0, cell->unk0a != 0, cell->unk08 != 0, side, settings->unk10d4,
                 FUN_00177d88(id, info->rows), id, info->rows, state, tail->unk130, 0,
                 FUN_0025df78(DAT_003f3aac, row->level), 0, owner, flag, 0, info);
}
