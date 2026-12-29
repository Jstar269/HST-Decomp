/* HSTMATCH module=hstp_trans_main.prx start=0x0008af28 end=0x0008b034 symbol=FUN_0008af28 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2, variant v0) corrected by an AI agent: early return in state 3 and split else-if structure; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the shared flow object; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/play_flow.h"

typedef struct Fader {
    char pad00[0x4c];
    int state;                /* 0x4c */
} Fader;

extern u8 DAT_003e19f8;
extern void *DAT_003e1e30;    /* online session */
extern void *DAT_003e1f60;
extern void FUN_0008a19c(PlayFlowObj *self, int);
extern void FUN_0008c400(PlayFlowObj *self);
extern int FUN_0008c498(PlayFlowObj *self);
extern Fader *FUN_00100f4c(void *);
extern void FUN_00100fa4(void *);
extern void FUN_0020ae30(Fader *, int);

/* Steps the fade between two states: in an online match the other players are waited for in fader state 3; when
   the fader reaches state 5, the flow goes on to state 2. */
void FUN_0008af28(PlayFlowObj *self)
{
  if (DAT_003e19f8 != 0 && DAT_003e1e30 != 0) {
    if (FUN_00100f4c(DAT_003e1f60)->state == 3) {
      FUN_0008c400(self);
      if (FUN_0008c498(self) == 0) {
        return;
      }
      FUN_0020ae30(FUN_00100f4c(DAT_003e1f60), 4);
      return;
    }
    if (FUN_00100f4c(DAT_003e1f60)->state == 5) {
      FUN_00100fa4(DAT_003e1f60);
      self->nextState = 2;
      FUN_0008a19c(self, 0);
    }
  } else {
    if (FUN_00100f4c(DAT_003e1f60)->state == 5) {
      FUN_00100fa4(DAT_003e1f60);
      self->nextState = 2;
      FUN_0008a19c(self, 0);
    }
  }
}
