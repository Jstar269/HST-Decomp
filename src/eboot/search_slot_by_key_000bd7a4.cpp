/* HSTMATCH module=EBOOT.BIN start=0x000bd7a4 end=0x000bd8e0 symbol=FUN_000bd7a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, GPT-6): reorder typed member slots and stop the key search on the first match; corrected by an AI agent (Claude Code, claude-opus-5-6): copy the kept members by index and search the table in an inline function; exact match verified; names and types await human review. */

#include "hst/member_session.h"

extern "C" {
extern int DAT_002d550c;
extern int FUN_0001100c(const void *, const void *, unsigned);
extern void *FUN_00011090(void *, const void *, unsigned);
}

template <class T>
inline const T& Min(const T &a, const T &b) {
  return b < a ? b : a;
}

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

extern "C" void FUN_000bd7a4(MemberSession *o, int *indices, int count)
{
  int lim = Min(count, DAT_002d550c);
  MemberSlot buf[MEMBER_MAX];
  FUN_00011090(buf, o->members, sizeof(buf));

  int kept = 0;
  for (int i = 0; i < lim; i++) {
    int idx = indices[i];
    if (idx >= 0) {
      MemberSlot *src = &buf[idx];
      MemberSlot *dst = &o->members[kept++];
      dst->name = src->name;
      dst->used = src->used;
    }
  }
  MemberName *key = &o->key;
  o->found = FindMember(o, key);
}
