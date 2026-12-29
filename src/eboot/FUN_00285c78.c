/* HSTMATCH module=EBOOT.BIN start=0x00285c78 end=0x00285d04 symbol=FUN_00285c78 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent (Codex, gpt-6.3-astra): searched typed unit keys for the local member index, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/member_session.h"
#include "hst/unit_block.h"

extern MemberSession *DAT_00338ac4;
extern int FUN_000bbba4(void *a, void *b);

/* Returns the index of the first unit that matches the lookup result, or 0. */
int FUN_00285c78(UnitBlock *units)
{
  int count;
  int match;
  int result;
  int i;

  if (DAT_00338ac4 == 0) return 0;
  else {
    if (units->full == 0) count = 2;
    else count = UNIT_ENTRY_COUNT;
    match = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->unk3e);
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
