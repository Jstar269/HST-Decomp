/* HSTMATCH module=hstp_trans_main.prx start=0x001970ac end=0x00197148 symbol=FUN_001970ac lang=c99 */
/* Clone of src/eboot/FUN_0018a960.c (hstclone.py tag c43): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): walk the screen buffers and index the last two text boxes; corrected by an AI agent (Claude Code, claude-opus-5-6): index the buffers and boxes in plain loops; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/phase_screen.h"

extern u32 * FUN_000114c0();
extern void FUN_00113a50();
extern void FUN_00197148();

/* Reset the text buffers and point the last two boxes at the first two of them. */
void FUN_001970ac(PhaseScreen *self,u32 buffer_mode,int reset)
{
  TextBox *box;

  if (reset != 0) {
    FUN_00197148(self);
  }
  self->buffer_mode = buffer_mode;
  for (int i = 0; i < PHASE_BOX_COUNT; i++) {
    FUN_000114c0(self->buffers[i],0,PHASE_BUFFER_SIZE);
  }
  for (int i = 0; i < 2; i++) {
    box = self->boxes[i + 1];
    box->buffer = self->buffers[i];
    box->unk138 = 0;
    FUN_00113a50(box);
  }
}
