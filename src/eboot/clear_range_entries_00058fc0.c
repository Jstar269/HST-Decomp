/* HSTMATCH module=EBOOT.BIN start=0x00058fc0 end=0x00059084 symbol=FUN_00058fc0 lang=c99 */
/* Clone of src/sharing_main/clear_range_entries_00059ca4.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): walk the two animation track steps, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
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

extern void FUN_00058748(Obj *self, int idx, int one, float zero_f);

void FUN_00058fc0(Obj *self, int param_2)
{
    if (param_2 < 0) {
        for (int i = self->start_idx; i <= self->end_idx; i++) {
            FUN_00058748(self, i, 1, 0.0f);
            self->tracks[i].step = 0;
        }
        self->flag_ec = 0;
    } else {
        FUN_00058748(self, param_2, 1, 0.0f);
        self->tracks[param_2].step = 0;
    }
}
