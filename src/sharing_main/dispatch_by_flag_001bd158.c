/* HSTMATCH module=hstp_trans_main.prx start=0x001bd158 end=0x001bd1b0 symbol=FUN_001bd158 lang=c99 */
/* Clone of src/eboot/dispatch_by_flag_001afa80.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: if/else order swapped (the flag-set branch first), typed pointers; readability pass; exact match verified; names and types await human review. */
#include "hst/game_state.h"

typedef struct Dispatcher {
  char pad00[8];
  int target; /* 0x08 passed on to the chosen handler */
} Dispatcher;

extern GameState *FUN_001aa91c();
extern void FUN_001b8b60(int, int);
extern void FUN_001b93f4(int, int);

void FUN_001bd158(Dispatcher *self, int arg)
{
  GameState *state = FUN_001aa91c();
  if (state->unk3a1 != 0) {
    FUN_001b93f4(self->target, arg);
  }
  else {
    FUN_001b8b60(self->target, arg);
  }
}
