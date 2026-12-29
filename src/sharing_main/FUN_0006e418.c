/* HSTMATCH module=hstp_trans_main.prx start=0x0006e418 end=0x0006e458 symbol=FUN_0006e418 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): initialize the state flag and internal cursor; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct State {
    u32 unk00;
    u32 unk04;
    u8 flag;
    char pad09[0x3];
    u32 *cursor;
} State;

extern void FUN_0006cce0();

State *FUN_0006e418(State *self, const State *src)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->flag = src->flag;
  self->cursor = &self->unk04;
  FUN_0006cce0();
  return self;
}
