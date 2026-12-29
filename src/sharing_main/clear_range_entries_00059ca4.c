/* HSTMATCH module=hstp_trans_main.prx start=0x00059ca4 end=0x00059d68 symbol=FUN_00059ca4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): walk the two animation track steps, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
    char pad00[0x1c];
    int step;
    char pad20[0x14];
} Track;

typedef struct {
    char pad[0xec];
    u8 flag_ec;
    char paded[3];
    Track tracks[2];
    int start_idx;
    int end_idx;
} Obj;

extern void FUN_000593fc(Obj *self, int idx, int one, float zero_f);

void FUN_00059ca4(Obj *self, int param_2)
{
    if (param_2 < 0) {
        for (int i = self->start_idx; i <= self->end_idx; i++) {
            FUN_000593fc(self, i, 1, 0.0f);
            self->tracks[i].step = 0;
        }
        self->flag_ec = 0;
    } else {
        FUN_000593fc(self, param_2, 1, 0.0f);
        self->tracks[param_2].step = 0;
    }
}
