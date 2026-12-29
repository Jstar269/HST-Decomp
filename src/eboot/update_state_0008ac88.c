/* HSTMATCH module=EBOOT.BIN start=0x0008ac88 end=0x0008ad40 symbol=FUN_0008ac88 lang=c99 data=0x002d241c */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: fixed inverted condition to logical OR; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the cast of the rules pointer is gone; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d241c-0x002d2428) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/play_flow.h"

typedef struct Rules {
    char pad00[0x5d];
    u8 unk5d;                 /* 0x5d */
    char pad5e[0x9c - 0x5e];
    int unk9c;                /* 0x9c shown in the trace line */
} Rules;

extern Rules *DAT_00338b44;
extern void FUN_0001f558(PlayFlowObj *self, int, int, int);
extern void FUN_0008822c(const char *format, ...);
extern void FUN_0008ad40(PlayFlowObj *self);
extern int FUN_0008add8(PlayFlowObj *self);
extern int FUN_000df000(Rules *rules);

enum { STATE_RUN = 7 }; /* state in which the slots are serviced */

/* Ends the play state: waits for the slots when the rules ask for it, and picks the state that comes next. */
void FUN_0008ac88(PlayFlowObj *self)
{
    if (self->state == STATE_RUN) {
        if (FUN_000df000(DAT_00338b44) != 0 || DAT_00338b44->unk5d != 0) {
            FUN_0008ad40(self);
            if (FUN_0008add8(self) != 0) {
                self->nextState = 4;
            }
        } else {
            self->nextState = 6;
        }
    } else {
        FUN_0008822c("PlayEnd %d\n", DAT_00338b44->unk9c);
        FUN_0001f558(self, 20, 0, 0);
        self->nextState = 5;
    }
}
