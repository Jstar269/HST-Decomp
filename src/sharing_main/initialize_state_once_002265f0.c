/* HSTMATCH module=hstp_trans_main.prx start=0x002265f0 end=0x00226630 symbol=FUN_002265f0 lang=c99 */
/* Clone of src/eboot/initialize_state_once_00217548.c (hstclone.py tag u4r4s) corrected by an AI agent (Codex, gpt-6.3-astra): name the four initialized state fields; exact match verified; names and types await human review. */
#include "hst/types.h"

struct State {
    char pad0[8];
    int scale;
    char pad1[0x14];
    unsigned char started;
    char pad21[3];
    int unk24;
    int unk28;
    int unk2c;
    u32 unk30;
};

void FUN_002265f0(struct State *self, int x, int y, u32 value)
{
    if (self->started == 0) {
        self->started = 1;
        self->unk28 = -x * self->scale;
        self->unk2c = 0;
        self->unk30 = value;
        self->unk24 = -y;
    }
}
