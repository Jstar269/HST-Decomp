/* HSTMATCH module=hstp_trans_main.prx start=0x000df95c end=0x000dfa14 symbol=FUN_000df95c lang=c99 */
/* Clone of src/eboot/FUN_000db93c_000db93c.c with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the two tests are the inline predicates of its neighbour check_slot_state, no goto and no volatile; typed records; exact match verified; names and types await human review. */
typedef struct Rec { char pad[0xe3]; unsigned char v; char pad2[0x120 - 0xe4]; } Rec;
extern Rec DAT_003eaaf0[2];
extern int FUN_000e30f8(void *);

typedef struct O {
  char pad[0x8c];
  int f8c;
  char pad1[0xc4 - 0x90];
  int c4[2];
  char pad2[0xd0 - 0xcc];
  unsigned d0[2];
} O;

static inline int IsIdle(O *o)
{
  int i;
  for (i = 0; i < 2; i++) {
    if (o->f8c != 0) return 0;
  }
  return 1;
}

static inline int SidesMatch(O *o)
{
  int i;
  for (i = 0; i < 2; i++) {
    unsigned v;
    if (FUN_000e30f8(o) != 0) v = 0; else v = DAT_003eaaf0[i].v;
    if (o->d0[i] != v) return 0;
  }
  return 1;
}

int FUN_000df95c(O *o)
{
  if (!IsIdle(o)) return 0;
  return SidesMatch(o);
}
