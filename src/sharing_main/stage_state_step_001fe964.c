/* HSTMATCH module=hstp_trans_main.prx start=0x001fe964 end=0x001fec54 symbol=FUN_001fe964 lang=c99 rodata=0x002d9424 */
/* Reconstruction by an AI agent: clone of the source of stage_state_step_001f0560.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Claude Code, claude-opus-5-6): the button state is the bit-field of the shared pad type, and its test is an inline helper; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7, via wip/attempt_001f0560.c) corrected by an AI agent: the fields of the stage object are real struct members; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

typedef struct Stage {
  char pad00[0x44];
  int init;
  char pad48[0x510 - 0x48];
  unsigned int unit;
  char pad514[0x58c - 0x514];
  unsigned char busy;
  char pad58d[0x1084 - 0x58d];
  int state;
  int count;
  char pad108c[0x10a0 - 0x108c];
  int target;
  int cur;
} Stage;

extern PadState *DAT_003751d4;
extern char DAT_003eaad8;
extern void FUN_001bfc3c(void *, int);
extern void FUN_001eec00(unsigned int, int);
extern void FUN_001f0b34(unsigned int);
extern void FUN_001f0be4(unsigned int);
extern void FUN_001f3cdc(unsigned int);
extern void FUN_001f3d7c(unsigned int, int);
extern void FUN_001f3fb8(unsigned int);
extern void FUN_001f4008(unsigned int);
extern void FUN_001f4054(unsigned int, int);
extern void FUN_00201c30(Stage *);
extern void FUN_00202cdc(Stage *, int);
extern void FUN_00202d34(Stage *);
extern void FUN_002031c4(Stage *);

/* Whether the player pressed the button that skips the count, while the stage takes input. */
static inline unsigned char IsSkipped(Stage *self)
{
  if (self->busy != 0) {
    return 0;
  }
  return DAT_003751d4->byte8b.st1 == 0;
}

void FUN_001fe964(Stage *self)
{
  int next;
  int prev;

  if (self->init == 0) {
    self->state = 0;
    self->count = 0;
    FUN_00202cdc(self, 0);
    FUN_001eec00(self->unit, 2);
    FUN_001f0be4(self->unit);
    FUN_001f3cdc(self->unit);
    FUN_001f3fb8(self->unit);
  }
  switch (self->state) {
  case 0:
    next = self->count + 1;
    self->count = next;
    if (10 < next) {
      self->state = 1;
      self->count = 0;
      FUN_001f3d7c(self->unit, self->state);
      FUN_001f4054(self->unit, self->state);
      FUN_001bfc3c(&DAT_003eaad8, 8);
    }
    break;
  case 1:
  case 2:
  case 3:
  case 4:
    next = self->count + 1;
    self->count = next;
    if (next > 5) {
      if (self->state != 4) {
        FUN_001bfc3c(&DAT_003eaad8, 8);
      }
      next = self->state;
      self->state = next + 1;
      self->count = 0;
      FUN_001f3d7c(self->unit, self->state);
      FUN_001f4054(self->unit, self->state);
    } else {
      if (IsSkipped(self)) {
        FUN_001bfc3c(&DAT_003eaad8, 3);
        self->cur = self->target;
        self->state = 6;
        self->count = 0;
        FUN_001f4008(self->unit);
        FUN_001f3d7c(self->unit, self->state);
        FUN_001f0b34(self->unit);
      }
    }
    break;
  case 5:
    prev = self->cur;
    next = prev + 0x14;
    self->cur = next;
    if (next >= self->target) {
      self->cur = self->target;
      self->state = 6;
      self->count = 0;
      FUN_001f0b34(self->unit);
    } else {
      if (IsSkipped(self)) {
        FUN_001bfc3c(&DAT_003eaad8, 3);
        self->cur = self->target;
        self->state = 6;
        self->count = 0;
        FUN_001f0b34(self->unit);
        FUN_001f4008(self->unit);
      }
    }
    if (prev != self->cur) {
      FUN_001bfc3c(&DAT_003eaad8, 0x1a);
    }
    FUN_001f3d7c(self->unit, self->state);
    break;
  case 6:
    if (IsSkipped(self)) {
      FUN_001bfc3c(&DAT_003eaad8, 3);
      FUN_00201c30(self);
    }
  }
  FUN_002031c4(self);
  FUN_00202d34(self);
}
