/* HSTMATCH module=hstp_trans_main.prx start=0x001c3fbc end=0x001c40a0 symbol=FUN_001c3fbc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): initialize the sound step and its four handle and flag pairs; exact match verified; names and types await human review. */
#include "hst/play_flow.h"

#include "hst/types.h"

extern char DAT_003eaad8;
extern void FUN_001c20b8(void *p);
extern void FUN_001c230c(void *p);
extern void FUN_001c71e4(void *ret, void *f0, int *p8, int **pc);

void FUN_001c3fbc(SoundStep *self)
{
  char local_4[4];
  int local_8;
  int *local_c;

  FUN_001c20b8(&DAT_003eaad8);
  FUN_001c230c(&DAT_003eaad8);
  self->unk4c = -1;
  self->unk50 = -1;
  self->unk54 = -1;
  self->unk58 = -1;
  for (int i = 0; i < 4; ++i) {
    self->handles[i] = -1;
    self->flags[i] = 0;
  }
  self->unk64 = -1;
  self->unk68 = -1;
  self->unk6c = 0;
  self->unk70 = 0;
  self->unk78 = 1;
  self->unk79 = 1;
  self->unk7a = 1;
  self->unk80 = 0;
  self->unk7c = 0;
  self->unk84 = 0;
  self->unk88 = 0;
  self->unk8c = 0;
  local_c = &self->unkf4;
  local_8 = self->unkf8;
  FUN_001c71e4(local_4, &self->unkf0, &local_8, &local_c);
}
