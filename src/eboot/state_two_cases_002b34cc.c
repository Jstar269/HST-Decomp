/* HSTMATCH module=EBOOT.BIN start=0x002b34cc end=0x002b34fc symbol=FUN_002b34cc lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): tested the NPC list clear state against states two and one; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0x400];
  int clearState;
} NpcListScreen;

int FUN_002b34cc(NpcListScreen *self)
{
  int state = self->clearState;
  if (state != 2) {
    if (state != 1) {
      return 1;
    }
  }
  return 0;
}
