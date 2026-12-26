/* HSTMATCH module=hstp_trans_main.prx start=0x00266664 end=0x00268090 symbol=FUN_00266664 lang=c++ rodata=0x002dacf8 */
/* Reconstruction by an AI agent: port of slot_panel_state_002561b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Shows one slot of the member list in a new state: which of the slot's 41 cells are seen, the team mark, the number and
   the three items beside the cells. */
#include "hst/cell_grid.h"
#define SetCellHidden FUN_002660d0
#define HideCell FUN_00266118
#define ShowCell FUN_00266160
#define SetCellNumber FUN_002661a8
#define AddCellNumber FUN_002661e4
#define SetHidden FUN_00105470
#define TEAM_OF_SLOT DAT_002dacb8

/* What a slot shows; FUN_00258630 chooses it. */
enum {
    STATE_0, STATE_1, STATE_2, STATE_3, STATE_4, STATE_5, STATE_6, STATE_7, STATE_8, STATE_9
};

enum { SLOTS = 4, NO_COURSE = 9 };

struct Item {
    virtual void Release();
    virtual void SetItemHidden(int hidden);
};

struct SlotPanel : CellGrid {
    CellRow moreRows[SLOTS - 1];
    char pad290[0x298 - 0x290];
    int ownRank;            /* 0x298 */
    int kind[SLOTS];        /* 0x29c */
    char pad2ac[0x2b0 - 0x2ac];
    int state[SLOTS];       /* 0x2b0 */
    int lastState[SLOTS];   /* 0x2c0 */
    char pad2d0[0x2d4 - 0x2d0];
    int ownSlot;            /* 0x2d4 */
    bool hasMark[SLOTS]; /* 0x2d8 */
    bool locked[SLOTS];  /* 0x2dc */
    Item *name[SLOTS];      /* 0x2e0 */
    Item *title[SLOTS];     /* 0x2f0 */
    GridCell *icon[SLOTS];  /* 0x300 */
};

extern "C" {
void SetCellHidden(CellGrid *, int slot, int cell, bool hidden);
void HideCell(CellGrid *, int slot, int cell);
void ShowCell(CellGrid *, int slot, int cell);
void SetCellNumber(CellGrid *, int slot, int cell, int number);
void AddCellNumber(CellGrid *, int slot, int cell, int number);
void SetHidden(GridCell *, int hidden);
extern const int TEAM_OF_SLOT[SLOTS][SLOTS];
}

/* Cells 28 to 32 are the five team marks. */
static inline void ShowTeam(SlotPanel *self, int slot, int team)
{
    SetCellHidden(self, slot, 28, team != 0);
    SetCellHidden(self, slot, 29, team != 1);
    SetCellHidden(self, slot, 30, team != 2);
    SetCellHidden(self, slot, 31, team != 3);
    SetCellHidden(self, slot, 32, team != 4);
}

static inline void SetItemsHidden(SlotPanel *self, int slot, int hidden)
{
    if (self->name[slot])
        self->name[slot]->SetItemHidden(hidden);
    if (self->title[slot])
        self->title[slot]->SetItemHidden(hidden);
    if (self->icon[slot])
        SetHidden(self->icon[slot], hidden);
}

extern "C" void FUN_00266664(SlotPanel *self, int slot, int state, int teamMode, int members)
{
    self->lastState[slot] = self->state[slot];
    int team = TEAM_OF_SLOT[teamMode][slot];
    self->state[slot] = state;
    if (members < 3)
        team = slot;
    if (team == 1)
        team = 2;
    else if (team == 2)
        team = 1;
    SetCellHidden(self, slot, 0, slot != self->ownSlot);
    ShowCell(self, slot, 1);
    HideCell(self, slot, 2);
    HideCell(self, slot, 3);
    ShowCell(self, slot, 4);
    AddCellNumber(self, slot, 4, team);
    HideCell(self, slot, 5);
    ShowTeam(self, slot, team);
    if (state != STATE_4) {
        ShowCell(self, slot, 33);
        ShowCell(self, slot, 34);
        ShowCell(self, slot, 36);
        SetCellHidden(self, slot, 35, self->kind[slot] != NO_COURSE);
        ShowCell(self, slot, 37);
        SetCellHidden(self, slot, 38, self->hasMark[slot]);
        ShowCell(self, slot, 39);
        ShowCell(self, slot, 40);
    }
    switch (state) {
    case STATE_0:
        SetCellHidden(self, slot, 6, self->locked[slot]);
        SetCellHidden(self, slot, 7, self->locked[slot]);
        HideCell(self, slot, 8);
        ShowCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        SetItemsHidden(self, slot, false);
        break;
    case STATE_1:
        HideCell(self, slot, 0);
        HideCell(self, slot, 1);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        HideCell(self, slot, 8);
        HideCell(self, slot, 9);
        ShowCell(self, slot, 2);
        ShowCell(self, slot, 3);
        ShowCell(self, slot, 10);
        ShowCell(self, slot, 11);
        ShowCell(self, slot, 12);
        ShowCell(self, slot, 13);
        ShowCell(self, slot, 14);
        ShowCell(self, slot, 15);
        ShowCell(self, slot, 16);
        ShowCell(self, slot, 17);
        ShowCell(self, slot, 18);
        ShowCell(self, slot, 19);
        ShowCell(self, slot, 20);
        ShowCell(self, slot, 21);
        ShowCell(self, slot, 22);
        ShowCell(self, slot, 23);
        ShowCell(self, slot, 24);
        ShowCell(self, slot, 25);
        ShowCell(self, slot, 26);
        ShowCell(self, slot, 27);
        SetItemsHidden(self, slot, true);
        break;
    case STATE_2:
        HideCell(self, slot, 0);
        ShowCell(self, slot, 1);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        HideCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 2);
        HideCell(self, slot, 3);
        ShowCell(self, slot, 10);
        ShowCell(self, slot, 11);
        ShowCell(self, slot, 12);
        ShowCell(self, slot, 13);
        ShowCell(self, slot, 14);
        ShowCell(self, slot, 15);
        ShowCell(self, slot, 16);
        ShowCell(self, slot, 17);
        ShowCell(self, slot, 18);
        ShowCell(self, slot, 19);
        ShowCell(self, slot, 20);
        ShowCell(self, slot, 21);
        ShowCell(self, slot, 22);
        ShowCell(self, slot, 23);
        ShowCell(self, slot, 24);
        ShowCell(self, slot, 25);
        ShowCell(self, slot, 26);
        ShowCell(self, slot, 27);
        SetItemsHidden(self, slot, true);
        break;
    case STATE_3:
        HideCell(self, slot, 0);
        HideCell(self, slot, 1);
        HideCell(self, slot, 4);
        ShowCell(self, slot, 5);
        SetCellNumber(self, slot, 5, self->ownRank);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        HideCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        ShowTeam(self, slot, team);
        HideCell(self, slot, 33);
        HideCell(self, slot, 34);
        HideCell(self, slot, 36);
        HideCell(self, slot, 35);
        HideCell(self, slot, 37);
        HideCell(self, slot, 38);
        HideCell(self, slot, 39);
        HideCell(self, slot, 40);
        SetItemsHidden(self, slot, true);
        break;
    case STATE_4:
    case STATE_5:
        HideCell(self, slot, 0);
        HideCell(self, slot, 1);
        HideCell(self, slot, 4);
        HideCell(self, slot, 5);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        HideCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        HideCell(self, slot, 28);
        HideCell(self, slot, 29);
        HideCell(self, slot, 30);
        HideCell(self, slot, 31);
        HideCell(self, slot, 32);
        SetItemsHidden(self, slot, true);
        if (state == STATE_5) {
            HideCell(self, slot, 33);
            HideCell(self, slot, 34);
            HideCell(self, slot, 36);
            HideCell(self, slot, 35);
            HideCell(self, slot, 37);
            HideCell(self, slot, 38);
            HideCell(self, slot, 39);
            HideCell(self, slot, 40);
        }
        break;
    case STATE_6:
        HideCell(self, slot, 0);
        HideCell(self, slot, 1);
        HideCell(self, slot, 4);
        ShowCell(self, slot, 5);
        SetCellNumber(self, slot, 5, self->ownRank + 2);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        HideCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        ShowTeam(self, slot, team);
        HideCell(self, slot, 33);
        HideCell(self, slot, 34);
        HideCell(self, slot, 36);
        HideCell(self, slot, 35);
        HideCell(self, slot, 37);
        HideCell(self, slot, 38);
        HideCell(self, slot, 39);
        HideCell(self, slot, 40);
        SetItemsHidden(self, slot, false);
        break;
    case STATE_7:
        ShowCell(self, slot, 1);
        ShowCell(self, slot, 4);
        ShowCell(self, slot, 5);
        SetCellNumber(self, slot, 5, self->ownRank + 1);
        SetCellHidden(self, slot, 6, self->locked[slot]);
        SetCellHidden(self, slot, 7, self->locked[slot]);
        ShowCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        ShowTeam(self, slot, team);
        HideCell(self, slot, 33);
        HideCell(self, slot, 34);
        HideCell(self, slot, 36);
        HideCell(self, slot, 35);
        HideCell(self, slot, 37);
        HideCell(self, slot, 38);
        HideCell(self, slot, 39);
        HideCell(self, slot, 40);
        SetItemsHidden(self, slot, true);
        break;
    case STATE_8:
        HideCell(self, slot, 0);
        ShowCell(self, slot, 1);
        ShowCell(self, slot, 4);
        HideCell(self, slot, 5);
        SetCellNumber(self, slot, 5, self->ownRank + 1);
        ShowCell(self, slot, 6);
        ShowCell(self, slot, 7);
        ShowCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        ShowTeam(self, slot, team);
        HideCell(self, slot, 33);
        HideCell(self, slot, 34);
        HideCell(self, slot, 36);
        HideCell(self, slot, 35);
        HideCell(self, slot, 37);
        HideCell(self, slot, 38);
        HideCell(self, slot, 39);
        HideCell(self, slot, 40);
        SetItemsHidden(self, slot, true);
        break;
    case STATE_9:
        ShowCell(self, slot, 1);
        ShowCell(self, slot, 4);
        ShowCell(self, slot, 5);
        SetCellNumber(self, slot, 5, self->ownRank + 1);
        HideCell(self, slot, 6);
        HideCell(self, slot, 7);
        ShowCell(self, slot, 8);
        HideCell(self, slot, 9);
        HideCell(self, slot, 10);
        HideCell(self, slot, 11);
        HideCell(self, slot, 12);
        HideCell(self, slot, 13);
        HideCell(self, slot, 14);
        HideCell(self, slot, 15);
        HideCell(self, slot, 16);
        HideCell(self, slot, 17);
        HideCell(self, slot, 18);
        HideCell(self, slot, 19);
        HideCell(self, slot, 20);
        HideCell(self, slot, 21);
        HideCell(self, slot, 22);
        HideCell(self, slot, 23);
        HideCell(self, slot, 24);
        HideCell(self, slot, 25);
        HideCell(self, slot, 26);
        HideCell(self, slot, 27);
        ShowTeam(self, slot, team);
        HideCell(self, slot, 33);
        HideCell(self, slot, 34);
        HideCell(self, slot, 36);
        HideCell(self, slot, 35);
        HideCell(self, slot, 37);
        HideCell(self, slot, 38);
        HideCell(self, slot, 39);
        HideCell(self, slot, 40);
        SetItemsHidden(self, slot, true);
        break;
    }
}
