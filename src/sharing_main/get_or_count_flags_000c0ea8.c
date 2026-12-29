/* HSTMATCH module=hstp_trans_main.prx start=0x000c0ea8 end=0x000c0ef8 symbol=FUN_000c0ea8 lang=c99 */
/* Clone of src/eboot/get_or_count_flags_000bd92c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v3) corrected by an AI agent: made the indexed flag loop and count explicit; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/member_session.h"

/* member >= 0: returns that member's flag; member < 0: returns whether the flagged members number exactly the received count. */
u8 FUN_000c0ea8(MemberSession *session,int member)
{
  int flagged;
  int i;
  u8 result;
  if (member < 0) {
    flagged = 0;
    i = 0;
    for (; i < MEMBER_MAX; i++) {
      if (session->flags[i] != 0) flagged++;
    }
    result = session->count == flagged;
  } else {
    result = session->flags[member];
  }
  return result;
}
