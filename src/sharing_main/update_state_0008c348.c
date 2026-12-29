/* HSTMATCH module=hstp_trans_main.prx start=0x0008c348 end=0x0008c400 symbol=FUN_0008c348 lang=c99 data=0x003784c0 */
/* Clone of src/eboot/update_state_0008ac88.c (hstclone.py tag u1r1s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the cast of the rules pointer is gone; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x003784c0-0x003784cc) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: fixed inverted condition to logical OR; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/play_flow.h"

typedef struct Rules {
    char pad00[0x5d];
    u8 unk5d;                 /* 0x5d */
    char pad5e[0x9c - 0x5e];
    int unk9c;                /* 0x9c shown in the trace line */
} Rules;

extern Rules *DAT_003e1e84;
extern void FUN_0001f4a0(PlayFlowObj *self, int, int, int);
extern void FUN_00089ab4(const char *format, ...);
extern void FUN_0008c400(PlayFlowObj *self);
extern int FUN_0008c498(PlayFlowObj *self);
extern int FUN_000e31ec(Rules *rules);

enum { STATE_RUN = 7 }; /* state in which the slots are serviced */

/* Ends the play state: waits for the slots when the rules ask for it, and picks the state that comes next. */
void FUN_0008c348(PlayFlowObj *self)
{
    if (self->state == STATE_RUN) {
        if (FUN_000e31ec(DAT_003e1e84) != 0 || DAT_003e1e84->unk5d != 0) {
            FUN_0008c400(self);
            if (FUN_0008c498(self) != 0) {
                self->nextState = 4;
            }
        } else {
            self->nextState = 6;
        }
    } else {
        FUN_00089ab4("PlayEnd %d\n", DAT_003e1e84->unk9c);
        FUN_0001f4a0(self, 20, 0, 0);
        self->nextState = 5;
    }
}
