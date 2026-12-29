/* HSTMATCH module=hstp_trans_main.prx start=0x002c2f8c end=0x002c2fbc symbol=FUN_002c2f8c lang=c99 */
/* Clone of src/eboot/state_two_cases_002b34cc.c (hstclone.py tag dsn8b) corrected by an AI agent (Codex, gpt-6.3-astra): tested the NPC list clear state against states two and one; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0x400];
  int clearState;
} NpcListScreen;

int FUN_002c2f8c(NpcListScreen *self)
{
  int state = self->clearState;
  if (state != 2) {
    if (state != 1) {
      return 1;
    }
  }
  return 0;
}
