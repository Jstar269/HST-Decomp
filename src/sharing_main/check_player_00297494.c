/* HSTMATCH module=hstp_trans_main.prx start=0x00297494 end=0x00297538 symbol=FUN_00297494 lang=c99 */
/* Clone of src/eboot/check_player_00285e84.c (hstclone.py tag s10170049g1r1s) corrected by an AI agent (Codex, gpt-6.3-astra): checked the selected session member and both sent-record flags; exact match verified; names and types await human review. */
#include "hst/member_session.h"
#include "hst/unit_block.h"

extern MemberSession *DAT_003e1e04;
extern int FUN_000bf018(void *, void *);

int FUN_00297494(UnitBlock *units)
{
  if (DAT_003e1e04->unk178 != 0) {
    return 1;
  }

  int res = 0;
  int ret = FUN_000bf018(DAT_003e1e04, DAT_003e1e04->unk3e);
  int i = 0;
  MemberSession *roster = DAT_003e1e04;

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
