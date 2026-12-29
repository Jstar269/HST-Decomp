/* HSTMATCH module=EBOOT.BIN start=0x00201228 end=0x002014d8 symbol=FUN_00201228 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the rows and the labels of the panels are typed and indexed, and the second loop is a plain one over the four numbers; exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a5) */
#include "hst/entry_records.h"
#include "hst/menu_rec.h"
#include "hst/game.h"

#include "hst/shop_room.h"

struct StatRow {
    Cell *cell;
    char pad04[0x10];
};

struct StatItem {
    int unk00;
    ShopPane *label;
    int unk08;
};

/* The second panel uses rows 0x21 through 0x24 and labels 6 through 9. */
struct TwoPanelMenu {
    int source;
    char pad04[0x14];
    ShopPane *panelA;
    ShopPane *panelB;
    char pad20[0x10];
    StatRow rows[0x25];
    char pad314[0x648 - 0x314];
    StatItem items[10];
};

/* Iteration counts of the two loops, and the value ranges of the second one. */
enum { FIRST_LOOP_COUNT = 5, SECOND_LOOP_COUNT = 4 };
enum { RANGE_A_END = 0xd, RANGE_B_FIRST = 0xe, RANGE_B_END = 0x1b };

extern "C" {
extern char DAT_002ef198;
extern Game *DAT_0034a13c;
extern int FUN_00014d64(void *, void *);
extern void FUN_000d7d80(void *);
extern void FUN_000d7e30(void *, int);
extern void FUN_000ffb3c(Cell *, int);
extern void FUN_0010d4a8(ShopPane *);
extern Rec200 *FUN_00193474(int);
extern const char *FUN_001fea10(int, int, int);
extern void FUN_002045e8(void *, int, int, int, int, int, int, int, int);
extern int FUN_002181a4(unsigned int, int, void *, int, void *);
extern void FUN_002182a0(int *, unsigned int, int, void *);

void FUN_00201228(TwoPanelMenu *panel, Rec200 *rec, int firstRow, int secondRow, int itemBase)
{
    int useAltKey;
    unsigned int key;
    void *str;
    int pairIndex;
    int delta;
    Rec200 scratch;
    int picks[4];

    pairIndex = DAT_0034a13c->unk4c;
    FUN_000d7d80(&scratch);
    FUN_002045e8(&scratch, rec->ids[0], rec->ids[1], rec->ids[2], rec->ids[3],
                 rec->ids[4], rec->ids[5], rec->pairs[pairIndex].unk0,
                 rec->pairs[pairIndex].unk1);
    key = rec->ids[0];
    useAltKey = 0;
    if (FUN_00014d64(rec->str68, &DAT_002ef198) != 0) {
        useAltKey = 1;
        key = rec->unk20;
        str = rec->str68;
    } else {
        str = FUN_00193474(rec->ids[0])->str68;
    }
    for (int n = 0; n < FIRST_LOOP_COUNT; n++) {
        delta = FUN_002181a4(key, useAltKey, str, n, &scratch);
        Cell *cell = panel->rows[firstRow + n].cell;
        cell->unk24 = cell->unk28 + delta;
    }
    FUN_002182a0(picks, key, useAltKey, str);
    for (int i = 0; i < SECOND_LOOP_COUNT; i++) {
        StatRow *row = &panel->rows[secondRow + i];
        StatItem *item = &panel->items[itemBase + i];
        delta = picks[i];
        if (delta >= 0 && delta < RANGE_A_END) {
            FUN_000ffb3c(row->cell, 0);
            row->cell->unk24 = row->cell->unk28;
            item->label->SetHidden(0);
            const char *text = FUN_001fea10(0xb, 3, picks[i]);
            ShopPane *widget = item->label;
            widget->text = text;
            widget->centered = 1;
            FUN_0010d4a8(widget);
        } else if (delta >= RANGE_B_FIRST && delta < RANGE_B_END) {
            FUN_000ffb3c(row->cell, 0);
            row->cell->unk24 = row->cell->unk28 + 1;
            item->label->SetHidden(0);
            const char *text = FUN_001fea10(0xb, 3, picks[i] - RANGE_B_FIRST);
            ShopPane *widget = item->label;
            widget->text = text;
            widget->centered = 1;
            FUN_0010d4a8(widget);
        } else {
            FUN_000ffb3c(row->cell, 1);
            item->label->SetHidden(1);
        }
    }
    FUN_000d7e30(&scratch, -1);
}
}
