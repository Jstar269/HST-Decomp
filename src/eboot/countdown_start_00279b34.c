/* HSTMATCH module=EBOOT.BIN start=0x00279b34 end=0x00279b50 symbol=FUN_00279b34 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct ModeMenu_00279b34 {
    char pad0[0x454];
    u8 timedOut;
    char pad455[3];
    float unk458;
    int countdown;
} ModeMenu_00279b34;

extern void FUN_00279b44(ModeMenu_00279b34 *self);

void FUN_00279b34(ModeMenu_00279b34 *self)
{
    self->countdown = 30;
    self->timedOut = 0;
    FUN_00279b44(self);
}

void FUN_00279b44(ModeMenu_00279b34 *self)
{
    self->unk458 = 15.0f;
}
