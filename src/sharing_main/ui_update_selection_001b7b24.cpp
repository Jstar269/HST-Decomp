/* HSTMATCH module=hstp_trans_main.prx start=0x001b7b24 end=0x001b7d3c symbol=FUN_001b7b24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (sibling of ui_state_enter_001aa450.cpp and update_slots_001aa770.cpp); corrected by an AI agent (Claude Code, claude-opus-5-6): the marks are plain items of the panel, and the rows are read through their list; exact match verified; names and types await human review. */
#include "hst/slot_select.h"
#include "hst/selection_panel.h"

/* Per-choice record: a frame offset and two counts (the row of marks shown for each). */
struct ChoiceInfo {
    char pad[10];
    short frame_offset;  /* 0x0a */
    short count_a;       /* 0x0c marks shown in row A */
    short count_b;       /* 0x0e marks shown in row B */
};

enum {
    MARK_COUNT = 5,          /* marks per row */
    MARKS_A_FIRST_ITEM = 15, /* items[] index of the first mark in row A */
    MARKS_B_FIRST_ITEM = 20, /* items[] index of the first mark in row B */
    FRAME_ITEM = 25,         /* item whose sprite frame follows the selection */
    ARROW_ITEM_LEFT = 13,
    ARROW_ITEM_RIGHT = 14
};

extern "C" {
extern int DAT_00389970;
extern int DAT_00389974;
extern void *DAT_003f3b1c;
extern void FUN_00105470(void *, int);
extern SlotSelect *FUN_001aa91c();
extern int FUN_001b1fa8(SlotSelect *, int);
extern int FUN_001b2140(SlotSelect *, int);
extern ChoiceInfo *FUN_00290230(void *, int);
}

inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* Refreshes the panel for the current choice: highlights the row, shows the marks, sets the frame. */
extern "C" void FUN_001b7b24(SelectionPanel *self)
{
    SlotSelect *state = FUN_001aa91c();
    int choice = FUN_001b1fa8(FUN_001aa91c(), state->cursor.index);
    int sel = Clamp(choice - 1, DAT_00389970, DAT_00389974);

    ChoiceInfo *info = FUN_00290230(DAT_003f3b1c, choice);
    int count_a = info->count_a;
    int count_b = info->count_b;
    int frame_offset = info->frame_offset;

    SelList *rows = self->list;
    for (int i = 0; i < rows->size(); i++)
        FUN_00105470((*rows)[i], i != sel);
    for (int i = 0; i < MARK_COUNT; i++) {
        EntryItem *item = &self->items[MARKS_A_FIRST_ITEM + i];
        if (i < count_a)
            FUN_00105470(item->spr, 0);
        else
            FUN_00105470(item->spr, 1);
    }
    for (int i = 0; i < MARK_COUNT; i++) {
        EntryItem *item = &self->items[MARKS_B_FIRST_ITEM + i];
        if (i < count_b)
            FUN_00105470(item->spr, 0);
        else
            FUN_00105470(item->spr, 1);
    }
    EntryItem *frame_item = &self->items[FRAME_ITEM];
    FUN_00105470(frame_item->spr, 0);
    frame_item->SetFrame(frame_offset);
    EntryItem *left = &self->items[ARROW_ITEM_LEFT];
    EntryItem *right = &self->items[ARROW_ITEM_RIGHT];
    if (FUN_001b2140(FUN_001aa91c(), 2)) {
        FUN_00105470(left->spr, 0);
        FUN_00105470(right->spr, 0);
    } else {
        FUN_00105470(left->spr, 1);
        FUN_00105470(right->spr, 1);
    }
}
