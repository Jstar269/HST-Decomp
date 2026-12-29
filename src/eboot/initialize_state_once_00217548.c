/* HSTMATCH module=EBOOT.BIN start=0x00217548 end=0x00217588 symbol=FUN_00217548 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag p64a) corrected by an AI agent (Codex, gpt-6.3-astra): name the four initialized state fields; exact match verified; names and types await human review. */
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

void FUN_00217548(struct State *self, int x, int y, u32 value)
{
    if (self->started == 0) {
        self->started = 1;
        self->unk28 = -x * self->scale;
        self->unk2c = 0;
        self->unk30 = value;
        self->unk24 = -y;
    }
}
