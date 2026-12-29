/* HSTMATCH module=hstp_trans_main.prx start=0x000bf018 end=0x000bf090 symbol=FUN_000bf018 lang=c++ */
/* Clone of src/eboot/find_entry_000bbba4.cpp (hstclone.py tag u1r4s) corrected by an AI agent (Codex, gpt-6.3-astra): walked occupied MemberSlot entries and compared the six-byte key, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
#include "hst/member_session.h"

extern "C" int FUN_0001100c(const void *s1, const void *s2, unsigned int n);

extern "C" int FUN_000bf018(MemberSession *session, const void *target)
{
    int i;
    for (i = 0; i < MEMBER_MAX; i++) {
        if (session->members[i].used != 0) {
            if (FUN_0001100c(session->members[i].name.c, target, 6) == 0) {
                return i;
            }
        }
    }
    return -1;
}
