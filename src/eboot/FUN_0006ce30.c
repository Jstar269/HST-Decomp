/* HSTMATCH module=EBOOT.BIN start=0x0006ce30 end=0x0006ce70 symbol=FUN_0006ce30 lang=c99 */
/* Clone of src/sharing_main/FUN_0006e418.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): initialize the state flag and internal cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct State {
    u32 unk00;
    u32 unk04;
    u8 flag;
    char pad09[0x3];
    u32 *cursor;
} State;

extern void FUN_0006b6f8();

State *FUN_0006ce30(State *self, const State *src)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->flag = src->flag;
  self->cursor = &self->unk04;
  FUN_0006b6f8();
  return self;
}
