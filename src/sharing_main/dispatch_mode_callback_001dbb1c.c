/* HSTMATCH module=hstp_trans_main.prx start=0x001dbb1c end=0x001dbb6c symbol=FUN_001dbb1c lang=c99 */
/* Clone of src/eboot/dispatch_mode_callback_001cd440.c (hstclone.py tag u4r4s) corrected by an AI agent (Codex, gpt-6.3-astra): set the flag on the owned FlowState; exact match verified; names and types await human review. */
#include "hst/flow_state.h"

extern unsigned int DAT_003e48c0;
extern void FUN_0013936c(unsigned int, int, unsigned int, int);

void FUN_001dbb1c(FlowOwner *object, unsigned int value, int mode)
{
    object->state->unk60 = 1;
    if (DAT_003e48c0 != 0) {
        int code;
        if (mode > 1) {
            code = 3;
        } else {
            code = 2;
        }
        FUN_0013936c(DAT_003e48c0, code, value, 0);
    }
}
