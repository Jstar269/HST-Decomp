/* HSTMATCH module=hstp_trans_main.prx start=0x0027c6a0 end=0x0027c7cc symbol=FUN_0027c6a0 lang=c++ */
/* Clone of src/eboot/set_state_switch_0026b724.cpp (hstclone.py tag s10170158a2r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with the types of hst/sharing_screen.h; exact match verified; names and types await human review. */
#include "hst/sharing_screen.h"

extern char DAT_003eaad8;
extern int DAT_003f3458;
extern int DAT_003f4668;
extern "C" void *FUN_00000bcc(unsigned);
extern "C" void FUN_0001ef34(int, void *);
extern "C" void FUN_001118ac(SharingWidget *, int, int);
extern "C" void FUN_001c2130(float, void *);
extern "C" void *FUN_002a9b40(void *);
extern "C" void FUN_002ad158(int);

/* Switches the sharing pane to a new state and runs the state's entry action. */
extern "C" void FUN_0027c6a0(SharingPane *pane, int state)
{
    void *p;
    pane->state = state;
    switch (state) {
    case 0:
        pane->unk55 = 0;
        pane->page1->SetHidden(0);
        pane->page2->SetHidden(1);
        pane->key->SetHidden(0);
        pane->key->v10();
        FUN_001118ac(pane->key, 0, 1);
        pane->key->SetDepth(3001.0f);
        pane->unk68 = 0;
        break;
    case 1:
        pane->key->SetHidden(1);
        FUN_001c2130(0.5f, &DAT_003eaad8);
        pane->unk6c = 0;
        break;
    case 2:
        p = FUN_00000bcc(0x40);
        if (p) {
            p = FUN_002a9b40(p);
        }
        FUN_0001ef34(DAT_003f3458, p);
        FUN_002ad158(DAT_003f4668);
        break;
    }
}
