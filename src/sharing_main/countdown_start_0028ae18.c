/* HSTMATCH module=hstp_trans_main.prx start=0x0028ae18 end=0x0028ae34 symbol=FUN_0028ae18 lang=c99 */
/* Clone of src/eboot/countdown_start_00279b34.c (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct ModeMenu_0028ae18 {
    char pad0[0x454];
    u8 timedOut;
    char pad455[3];
    float unk458;
    int countdown;
} ModeMenu_0028ae18;

extern void FUN_0028ae28(ModeMenu_0028ae18 *self);

void FUN_0028ae18(ModeMenu_0028ae18 *self)
{
    self->countdown = 30;
    self->timedOut = 0;
    FUN_0028ae28(self);
}

void FUN_0028ae28(ModeMenu_0028ae18 *self)
{
    self->unk458 = 15.0f;
}
