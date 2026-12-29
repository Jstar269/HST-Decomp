/* HSTMATCH module=hstp_trans_main.prx start=0x000c0230 end=0x000c02d8 symbol=FUN_000c0230 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): copy the peer count and enter the wait state through the transition used by ping_peers; exact match verified; names and types await human review. */
#include "hst/member_session.h"

extern void FUN_000bd6f0();
extern const char DAT_0037b7e4[], DAT_0037b810[], DAT_0037b818[];
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, line); for (;;) {} } } while (0)
extern MemberSession *DAT_003e1e04;
extern unsigned char FUN_000c0fbc(MemberSession *, MemberName *, int, int, int);

static inline void SetState(MemberSession *s, int state)
{
    s->mode = state;
    switch (s->mode) {
    case 4:
    case 8:
        s->unk17c = FUN_000c0fbc(DAT_003e1e04, &DAT_003e1e04->key, s->unk10, 1444, 0);
        break;
    case 10:
        HST_ASSERT(0, 313);
        break;
    }
}

void FUN_000c0230(MemberSession *s)
{
    s->prev_count = s->count;
    SetState(s, 11);
}
