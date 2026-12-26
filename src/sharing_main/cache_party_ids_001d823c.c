/* HSTMATCH module=hstp_trans_main.prx start=0x001d823c end=0x001d82e0 symbol=FUN_001d823c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct MemberEntry {
  char pad0[0x1b4];
  int id;
};

struct PartyHolder {
  char pad0[0x50];
  struct MemberEntry *members[6];
};

struct PartyIdCache {
  char pad0[0x134];
  int ids[6];
};

extern void *DAT_003f39a8;
extern struct PartyHolder *DAT_003f3450;
extern char DAT_002ceb10[];
extern char DAT_002ceaec[];
extern char DAT_002ceae0[];
extern void FUN_00244258(void *, int);
extern void FUN_001d0468(const char *, const char *, const char *, int);

void FUN_001d823c(struct PartyIdCache *self)
{
  int i;
  FUN_00244258(&DAT_003f39a8, 36);
  for (i = 0; (unsigned int)i < 6U; i++) {
    struct PartyHolder *party = DAT_003f3450;
    struct MemberEntry *m;
    if (i < 0 || i >= 6) {
      FUN_001d0468(DAT_002ceb10, DAT_002ceaec, DAT_002ceae0, 133);
      for (;;) {
      }
    }
    m = party->members[i];
    self->ids[i] = m != 0 ? m->id : -1;
  }
}
