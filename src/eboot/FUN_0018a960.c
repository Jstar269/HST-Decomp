/* HSTMATCH module=EBOOT.BIN start=0x0018a960 end=0x0018a9fc symbol=FUN_0018a960 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent (Codex, gpt-6.3-astra): walk the screen buffers and index the last two text boxes; corrected by an AI agent (Claude Code, claude-opus-5-6): index the buffers and boxes in plain loops; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/phase_screen.h"

extern u32 * FUN_000114c0();
extern void FUN_0010d4a8();
extern void FUN_0018a9fc();

/* Reset the text buffers and point the last two boxes at the first two of them. */
void FUN_0018a960(PhaseScreen *self,u32 buffer_mode,int reset)
{
  TextBox *box;

  if (reset != 0) {
    FUN_0018a9fc(self);
  }
  self->buffer_mode = buffer_mode;
  for (int i = 0; i < PHASE_BOX_COUNT; i++) {
    FUN_000114c0(self->buffers[i],0,PHASE_BUFFER_SIZE);
  }
  for (int i = 0; i < 2; i++) {
    box = self->boxes[i + 1];
    box->buffer = self->buffers[i];
    box->unk138 = 0;
    FUN_0010d4a8(box);
  }
}
