/* HSTMATCH module=EBOOT.BIN start=0x00089868 end=0x00089974 symbol=FUN_00089868 lang=c99 */
/* Clone of src/sharing_main/mode_transition_0008af28.c (hstclone.py tag u5fr2e): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the shared flow object; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh2, variant v0) corrected by an AI agent: early return in state 3 and split else-if structure; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/play_flow.h"

typedef struct Fader {
    char pad00[0x4c];
    int state;                /* 0x4c */
} Fader;

extern u8 DAT_003386b8;
extern void *DAT_00338af0;    /* online session */
extern void *DAT_00338c20;
extern void FUN_00088a44(PlayFlowObj *self, int);
extern void FUN_0008ad40(PlayFlowObj *self);
extern int FUN_0008add8(PlayFlowObj *self);
extern Fader *FUN_000fb810(void *);
extern void FUN_000fb868(void *);
extern void FUN_001fc718(Fader *, int);

/* Steps the fade between two states: in an online match the other players are waited for in fader state 3; when
   the fader reaches state 5, the flow goes on to state 2. */
void FUN_00089868(PlayFlowObj *self)
{
  if (DAT_003386b8 != 0 && DAT_00338af0 != 0) {
    if (FUN_000fb810(DAT_00338c20)->state == 3) {
      FUN_0008ad40(self);
      if (FUN_0008add8(self) == 0) {
        return;
      }
      FUN_001fc718(FUN_000fb810(DAT_00338c20), 4);
      return;
    }
    if (FUN_000fb810(DAT_00338c20)->state == 5) {
      FUN_000fb868(DAT_00338c20);
      self->nextState = 2;
      FUN_00088a44(self, 0);
    }
  } else {
    if (FUN_000fb810(DAT_00338c20)->state == 5) {
      FUN_000fb868(DAT_00338c20);
      self->nextState = 2;
      FUN_00088a44(self, 0);
    }
  }
}
