/* HSTMATCH module=EBOOT.BIN start=0x001fa2b4 end=0x001fa35c symbol=FUN_001fa2b4 lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the ids come from TeamSlot of hst/slot_block.h; exact match verified; names and types await human review. */
#include "hst/slot_block.h"

extern TeamSlot DAT_003417b8[];
extern void FUN_001bbcd4(u8 *row, float value);

typedef struct SelfView {
  char pad0[0x3cc];
  int index0;
  int index1;
  char pad1[0x1c8];
  unsigned char enabled;
  char pad2[0xb73];
  float value0;
  char pad3[0xe0];
  float value1;
} SelfView;

static inline TeamSlot *SlotAt(int i) { return &DAT_003417b8[i]; }

/* Hands the rows of the two slots to FUN_001bbcd4, the second only when it is enabled. */
void FUN_001fa2b4(SelfView *self, u8 (*buffer)[0x38])
{
  FUN_001bbcd4(buffer[SlotAt(self->index0)->id], self->value0);
  if (self->enabled != 0) {
    FUN_001bbcd4(buffer[SlotAt(self->index1)->id], self->value1);
  }
}
