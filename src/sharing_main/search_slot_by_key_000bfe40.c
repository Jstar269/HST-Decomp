/* HSTMATCH module=hstp_trans_main.prx start=0x000bfe40 end=0x000c012c symbol=FUN_000bfe40 lang=c99 data=0x0037bd0c */
/* Clone of src/eboot/search_slot_by_key_000bc99c.c (hstclone.py tag c21sn6s): addresses substituted; corrected by an AI agent (Codex, GPT-6): search the session member table by name and stop at the first match; corrected by an AI agent (Claude Code, claude-opus-5-6): search the member table in an inline function; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x0037bd0c-0x0037bd1d) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/member_session.h"

/* Wire header of the member packet (field 1 is the total size, field 4 the entry count). */
typedef struct PacketHeader {
  int unk0;
  int size;
  int unk8;
  int unkc;
  int entry_count;
} PacketHeader;

/* One received member entry. */
typedef struct PacketEntry {
  int unk0;
  int unk4;
  int param;
  unsigned char flag;
} PacketEntry;

enum { HEADER_SIZE = 20, ENTRY_SIZE = 16 };

extern MemberName DAT_003e1dfc;
extern int FUN_0001100c(const void *, const void *, int);
extern void *FUN_00011090(void *, void *, int);
extern void FUN_000bd6f0(char *);
extern void FUN_000becfc(MemberSession *, PacketEntry *, int, int, int);

/* Index of the occupied member whose name is `key`, -1 if there is none. */
static inline int FindMember(MemberSession *session, const MemberName *key)
{
  int n;
  for (n = 0; n < MEMBER_MAX; n++) {
    if (session->members[n].used != 0 && FUN_0001100c(&session->members[n].name, key, 6) == 0)
      return n;
  }
  return -1;
}

void FUN_000bfe40(MemberSession *session, char *src)
{
  int i;
  PacketHeader hdr;
  PacketEntry entry;
  /* clear the member table */
  for (i = 0; i < MEMBER_MAX; i++) {
    session->members[i].name = DAT_003e1dfc;
    session->members[i].used = 0;
    session->values[i] = 0;
  }
  hdr.unk0 = 0;
  FUN_00011090(&hdr, src, HEADER_SIZE);
  src += HEADER_SIZE;
  if (hdr.size == hdr.entry_count * ENTRY_SIZE + HEADER_SIZE) FUN_000bd6f0("recv mbr pkt ok\n");
  session->count = hdr.entry_count;
  for (i = 0; i < hdr.entry_count; i++) {
    FUN_00011090(&entry, src, ENTRY_SIZE);
    src += ENTRY_SIZE;
    FUN_000becfc(session, &entry, 0, 0, entry.param);
    session->flags[i] = entry.flag;
  }
  MemberName *key = &session->key;
  session->found = FindMember(session, key);
}
