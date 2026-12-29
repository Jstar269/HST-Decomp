/* HSTMATCH module=EBOOT.BIN start=0x0010b5a4 end=0x0010b614 symbol=FUN_0010b5a4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the current record through its type and a getter of the list; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_list.h"

extern void FUN_0010b150();
extern void FUN_0010b368();

/* Reset the list (keep_position = 0), load the first two halfwords of the current record, refresh the shown items. */
void FUN_0010b5a4(ModeList *self)
{
  FUN_0010b368(self,0);
  self->unkec = ModeListCurrent(self)->unk00;
  self->unkee = ModeListCurrent(self)->unk02;
  FUN_0010b150(self);
  return;
}
