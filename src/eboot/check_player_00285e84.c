/* HSTMATCH module=EBOOT.BIN start=0x00285e84 end=0x00285f28 symbol=FUN_00285e84 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent (Codex, gpt-6.3-astra): checked the selected session member and both sent-record flags; exact match verified; names and types await human review. */
#include "hst/member_session.h"
#include "hst/unit_block.h"

extern MemberSession *DAT_00338ac4;
extern int FUN_000bbba4(void *, void *);

int FUN_00285e84(UnitBlock *units)
{
  if (DAT_00338ac4->unk178 != 0) {
    return 1;
  }

  int res = 0;
  int ret = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->unk3e);
  int i = 0;
  MemberSession *roster = DAT_00338ac4;

  for (; i < UNIT_ENTRY_COUNT; i++) {
    MemberSlot *entry = &roster->members[i];
    if (i != ret) {
      continue;
    }
    if (entry->used == 0) {
      continue;
    }
    if (units->sent[i].unk12d == 0) {
      continue;
    }
    if (units->sent[i].unk130 == 0) {
      continue;
    }
    res = 1;
    break;
  }
  return res;
}
