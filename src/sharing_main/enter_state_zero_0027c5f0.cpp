/* HSTMATCH module=hstp_trans_main.prx start=0x0027c5f0 end=0x0027c6a0 symbol=FUN_0027c5f0 lang=c++ */
/* Clone of src/eboot/enter_state_zero_0026b674.cpp (hstclone.py tag s10170158a2r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with the types of hst/sharing_screen.h; exact match verified; names and types await human review. */
#include "hst/sharing_screen.h"

extern int DAT_003751d4;
extern "C" void FUN_00108e6c(SharingPane *, float);
extern "C" void FUN_001090f4(SharingPane *, int);
extern "C" void FUN_0001dc34(int, int);
extern "C" void FUN_0001de88(int, int, int);
extern "C" void FUN_00108f54(SharingPane *, int);
extern "C" void FUN_0027c6a0(SharingPane *, int);

/* Resets the sharing pane and enters its state 0. */
extern "C" void FUN_0027c5f0(SharingPane *pane)
{
    FUN_00108e6c(pane, 1010.0f);
    FUN_001090f4(pane, -1);
    FUN_0001dc34(DAT_003751d4, 0x2000);
    FUN_0001de88(DAT_003751d4, 0x2000, 1);
    if (pane->key) {
        pane->key->v10();
    }
    pane->unk54 = 1;
    pane->unk55 = 0;
    FUN_00108f54(pane, 0);
    ((SharingPaneMethods *)pane)->v2();
    FUN_0027c6a0(pane, 0);
}
