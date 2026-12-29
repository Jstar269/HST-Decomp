/* HSTMATCH module=hstp_trans_main.prx start=0x002079a4 end=0x00207a0c symbol=FUN_002079a4 lang=c99 */
/* Clone of src/eboot/mode_result_select_001f92ec.c (hstclone.py tag ds1018ar4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): read the mode and result fields; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

#include "hst/types.h"

u8 FUN_002079a4(ResultMode *self)
{
    u8 r = 0;

    switch (self->mode) {
    case 1:
    case 2:
    case 4:
    case 16:
        if (self->unk524 == 5)
            r = 1;
        break;
    default:
        if (self->unk568 != 0)
            r = 1;
        break;
    }
    return r;
}
