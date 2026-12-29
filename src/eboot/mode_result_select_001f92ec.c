/* HSTMATCH module=EBOOT.BIN start=0x001f92ec end=0x001f9354 symbol=FUN_001f92ec lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read the mode and result fields; exact match verified; names and types await human review. */
#include "hst/result_screen.h"

#include "hst/types.h"

u8 FUN_001f92ec(ResultMode *self)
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
