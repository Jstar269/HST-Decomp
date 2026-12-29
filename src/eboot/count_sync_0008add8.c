/* HSTMATCH module=EBOOT.BIN start=0x0008add8 end=0x0008aee4 symbol=FUN_0008add8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag not recorded) corrected by an AI agent (Codex, gpt-6.3-astra): use the match flag and indexed synchronization row; corrected by an AI agent (Claude Code, claude-opus-5-6): the assertion between the two tests of the countdown, which only the debug build keeps; exact match verified; names and types await human review. */
#include "hst/match_cfg.h"

#include "hst/play_flow.h"

extern unsigned char DAT_003386b8;
extern int DAT_00338af0;
extern MatchCfg *DAT_00338b44;
extern void FUN_000c50cc(int);
typedef struct SyncRow {
    int unk00;
    int values[];
} SyncRow;

extern SyncRow *FUN_000c4ba0(int, int);
extern void FUN_0008822c(char *, int, int);
extern char DAT_002d2428[];

/* Release build: assertions compile to nothing. The debug build (the Sharing module, game_net_sync_check_0008c498.c) has this one
   between the two tests of the countdown. */
#define HST_ASSERT(cond) ((void)0)

/* Count the countdown down and call the helper when it reaches zero; otherwise compare each row entry with the target value. */
int FUN_0008add8(PlayFlowObj *self)
{
    int n;
    int i;
    SyncRow *row;

    if (DAT_003386b8 != 0) {
        if (DAT_00338af0 != 0) {
            if (self->countdown <= 0) {
                return 0;
            }
            HST_ASSERT(self->armed);
            if (self->countdown > 0) {
                if (--self->countdown == 0) {
                    FUN_000c50cc(DAT_00338af0);
                    return 0;
                }
            }
            if (DAT_00338b44->flag45 != 0) {
                n = 2;
            } else {
                n = 4;
            }
            for (i = 0; i < n; i++) {
                row = FUN_000c4ba0(DAT_00338af0, i);
                if (self->unk64 != row->values[self->unk5c]) {
                    return 0;
                }
            }
            FUN_0008822c(DAT_002d2428, self->unk64, self->unk5c);
            self->unk60 = self->unk64 + 1;
        } else {
            return 1;
        }
    }
    return 1;
}
