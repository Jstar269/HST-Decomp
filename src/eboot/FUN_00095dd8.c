/* HSTMATCH module=EBOOT.BIN start=0x00095dd8 end=0x00095e10 symbol=FUN_00095dd8 lang=c99 */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): typed the 64-byte player member; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct {
  char pad00[0x2c];
  u32 unk2c;
  char pad30[0x10];
} Unk_00095dd8;

extern void *FUN_000114c0(void *, int, unsigned);

Unk_00095dd8 *FUN_00095dd8(Unk_00095dd8 *self)
{
  self->unk2c = 1; /* the retail code has this store before the clear, too */
  FUN_000114c0(self, 0, sizeof(*self));
  return self;
}
