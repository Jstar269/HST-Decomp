/* HSTMATCH module=hstp_trans_main.prx start=0x0020f9f8 end=0x0020fca8 symbol=FUN_0020f9f8 lang=c++ */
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
extern char DAT_00397220;
extern Game *DAT_003f3474;
extern int FUN_00014d64(void *, void *);
extern void FUN_000dba70(void *);
extern void FUN_000dbb20(void *, int);
extern void FUN_00105470(Cell *, int);
extern void FUN_00113a50(ShopPane *);
extern Rec200 *FUN_0019fc84(int);
extern const char *FUN_0020d1e0(int, int, int);
extern void FUN_00212e50(void *, int, int, int, int, int, int, int, int);
extern int FUN_00227284(unsigned int, int, void *, int, void *);
extern void FUN_002273b8(int *, unsigned int, int, void *);

void FUN_0020f9f8(TwoPanelMenu *panel, Rec200 *rec, int firstRow, int secondRow, int itemBase)
{
    int useAltKey;
    unsigned int key;
    void *str;
    int pairIndex;
    int delta;
    Rec200 scratch;
    int picks[4];

    pairIndex = DAT_003f3474->unk4c;
    FUN_000dba70(&scratch);
    FUN_00212e50(&scratch, rec->ids[0], rec->ids[1], rec->ids[2], rec->ids[3],
                 rec->ids[4], rec->ids[5], rec->pairs[pairIndex].unk0,
                 rec->pairs[pairIndex].unk1);
    key = rec->ids[0];
    useAltKey = 0;
    if (FUN_00014d64(rec->str68, &DAT_00397220) != 0) {
        useAltKey = 1;
        key = rec->unk20;
        str = rec->str68;
    } else {
        str = FUN_0019fc84(rec->ids[0])->str68;
    }
    for (int n = 0; n < FIRST_LOOP_COUNT; n++) {
        delta = FUN_00227284(key, useAltKey, str, n, &scratch);
        Cell *cell = panel->rows[firstRow + n].cell;
        cell->unk24 = cell->unk28 + delta;
    }
    FUN_002273b8(picks, key, useAltKey, str);
    for (int i = 0; i < SECOND_LOOP_COUNT; i++) {
        StatRow *row = &panel->rows[secondRow + i];
        StatItem *item = &panel->items[itemBase + i];
        delta = picks[i];
        if (delta >= 0 && delta < RANGE_A_END) {
            FUN_00105470(row->cell, 0);
            row->cell->unk24 = row->cell->unk28;
            item->label->SetHidden(0);
            const char *text = FUN_0020d1e0(0xb, 3, picks[i]);
            ShopPane *widget = item->label;
            widget->text = text;
            widget->centered = 1;
            FUN_00113a50(widget);
        } else if (delta >= RANGE_B_FIRST && delta < RANGE_B_END) {
            FUN_00105470(row->cell, 0);
            row->cell->unk24 = row->cell->unk28 + 1;
            item->label->SetHidden(0);
            const char *text = FUN_0020d1e0(0xb, 3, picks[i] - RANGE_B_FIRST);
            ShopPane *widget = item->label;
            widget->text = text;
            widget->centered = 1;
            FUN_00113a50(widget);
        } else {
            FUN_00105470(row->cell, 1);
            item->label->SetHidden(1);
        }
    }
    FUN_000dbb20(&scratch, -1);
}
}
