/* HSTMATCH module=hstp_trans_main.prx start=0x002422f0 end=0x002424e0 symbol=FUN_002422f0 lang=c++ rodata=0x002da228 */
/* Clone of src/eboot/widget_refresh_002321f0.cpp (hstclone.py tag c072907): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the shared challenge menu, part records and paired point values; exact match verified; names and types await human review. */
#include "hst/challenge_menu.h"
#include "hst/inp_panes.h"

/* Pane object with an enable switch. */
struct PaneCtl {
    virtual void v0();
    virtual void SetEnabled(bool on);
};

/* Record returned by the shared getter. */
struct Shared {
    char pad0[0x138];
    int unk138;
    unsigned char unk13c;
};

extern "C" {
Shared *FUN_0023ce60(void);
void FUN_00105470(void *, bool);
void FUN_00242658(ChallengeMenu *, int);
extern int DAT_0039c3b8;
extern PaneItemDef DAT_0039c2b4[];
}

/* Switches the menu to a new mode and updates which panes and parts are enabled and what values they show. */
extern "C" void FUN_002422f0(ChallengeMenu *self, int new_mode)
{
    self->mode = new_mode;
    int m = self->mode;
    bool notOne = !(m == 1);
    Shared *shared = FUN_0023ce60();
    bool no_unk138 = shared->unk138 == 0;
    unsigned char flag13c = shared->unk13c;
    ((PaneCtl *)self->panes[2])->SetEnabled(!(m == 0));
    ((PaneCtl *)self->panes[3])->SetEnabled(notOne);
    for (int i = 25; i <= 34; i++) {
        FUN_00105470(self->parts[i], 1);
    }
    FUN_00105470(self->parts[22], notOne);
    FUN_00105470(self->parts[23], notOne);
    FUN_00105470(self->parts[19], !no_unk138);
    bool b = !flag13c;
    FUN_00105470(self->parts[20], b);
    FUN_00105470(self->parts[21], b);
    int v = DAT_0039c3b8 + no_unk138;
    PaneItem *it = (PaneItem *)self->parts[21];
    it->unk24 = v;
    it->unk28 = v;
    switch (self->mode) {
    case 0:
        for (int i = 0; i < POINT_COUNT; i++) {
            int m = self->count[i];
            switch (m) {
            case 0:
            case 1:
                FUN_00105470(self->parts[CHALLENGE_FIRST_POINT_PART + i], 1);
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                m = (m == 4) ? 2 : m;
                FUN_00105470(self->parts[CHALLENGE_FIRST_POINT_PART + i], 0);
                int val = m - 2 + DAT_0039c2b4[CHALLENGE_FIRST_POINT_PART + i].value;
                PaneItem *p = (PaneItem *)self->parts[CHALLENGE_FIRST_POINT_PART + i];
                p->unk24 = val;
                p->unk28 = val;
            }
        }
        break;
    case 1:
        FUN_00242658(self, self->selected);
        break;
    }
}
