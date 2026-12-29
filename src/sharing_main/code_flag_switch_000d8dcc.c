/* HSTMATCH module=hstp_trans_main.prx start=0x000d8dcc end=0x000d8e88 symbol=FUN_000d8dcc lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the flag is a member of EffectSet; twin of src/eboot/code_flag_switch_000d50dc.c; exact match verified; names and types await human review. */
#include "hst/effect_set.h"

/* Handles the message `code`, one group of labels for each action, like the other message handlers of these effects (0xd4140,
   0xd4b8c): the effects are switched off by 14, 22 and 8 and on by 9, 10, 12, 18, 20 and 25. */
int FUN_000d8dcc(EffectSet *self, int code)
{
  switch (code) {
  case 0:
  case 1:
    break;
  case 22:
  case 14:
    self->unk710 = 0;
    break;
  case 8:
    self->unk710 = 0;
    break;
  case 20:
  case 9:
  case 18:
  case 25:
  case 10:
    self->unk710 = 1;
    break;
  case 11:
    break;
  case 12:
    self->unk710 = 1;
    break;
  }
  return 0;
}
