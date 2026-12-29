/* HSTMATCH module=EBOOT.BIN start=0x00285d04 end=0x00285e40 symbol=FUN_00285d04 lang=c99 */
/* Reconstruction by an AI agent from the disassembly and pseudocode; corrected by an AI agent (Codex, gpt-6.3-astra): compare peer values in 0x458-byte records using the seven-byte flags; corrected by an AI agent (Claude Code, claude-opus-5-6): compare the records in an inline function and reach the member table through GetMember; exact match verified; names and types await human review. */
#include "hst/net_slots.h"
#include "hst/member_session.h"

typedef struct PeerRecord {
  int values[9];
  char pad24[0xf0 - 0x24];
  unsigned char unkf0;
  char padf1[0x115 - 0xf1];
  unsigned char unk115;
  char pad116[0x458 - 0x116];
} PeerRecord;

typedef struct PeerTable {
  char pad00[0x958];
  PeerRecord records[NET_SLOT_COUNT];
} PeerTable;

extern MemberSession *DAT_00338ac4;
extern int FUN_000bbba4(MemberSession *, char *);

/* Whether two peers have the same values. */
static inline int SameValues(PeerRecord *a, PeerRecord *b)
{
  int i;
  for (i = 0; i < 7; i++) {
    if (a->values[i] != b->values[i]) return 0;
  }
  if (a->values[7] != b->values[7] || a->values[8] != b->values[8]) return 0;
  return 1;
}

/* Whether all other peers that take part have the values of the own record. */
int FUN_00285d04(PeerTable *self)
{
  int own;
  PeerRecord *record;
  int i;
  MemberSession *session;

  if (DAT_00338ac4 == 0) return 0;
  own = FUN_000bbba4(DAT_00338ac4, DAT_00338ac4->unk3e);
  session = DAT_00338ac4;
  if (GetMember(session, own)->used == 0 || self->records[own].unk115 == 0) return 0;
  record = &self->records[own];
  for (i = 0; i < NET_SLOT_COUNT; i++) {
    if (session->members[i].used == 0) continue;
    if (self->records[i].unk115 == 0) continue;
    if (i == own) continue;
    if (self->records[i].unkf0 != 0) continue;
    if (!SameValues(record, &self->records[i])) return 0;
  }
  return 1;
}
