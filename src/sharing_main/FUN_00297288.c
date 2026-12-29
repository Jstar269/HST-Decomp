/* HSTMATCH module=hstp_trans_main.prx start=0x00297288 end=0x00297314 symbol=FUN_00297288 lang=c99 */
/* Clone of src/eboot/FUN_00285c78.c (hstclone.py tag u6cr4s) corrected by an AI agent (Codex, gpt-6.3-astra): searched typed unit keys for the local member index, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/member_session.h"
#include "hst/unit_block.h"

extern MemberSession *DAT_003e1e04;
extern int FUN_000bf018(void *a, void *b);

/* Returns the index of the first unit that matches the lookup result, or 0. */
int FUN_00297288(UnitBlock *units)
{
  int count;
  int match;
  int result;
  int i;

  if (DAT_003e1e04 == 0) return 0;
  else {
    if (units->full == 0) count = 2;
    else count = UNIT_ENTRY_COUNT;
    match = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->unk3e);
    result = 0;
    for (i = 0; i < count; i++) {
      if (units->entry[i].key == match) {
        result = i;
        break;
      }
    }
    return result;
  }
}
