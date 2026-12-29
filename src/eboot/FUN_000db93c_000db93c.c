/* HSTMATCH module=EBOOT.BIN start=0x000db93c end=0x000db9f4 symbol=FUN_000db93c lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the two tests are the inline predicates of its neighbour check_slot_state, no goto and no volatile; typed records; exact match verified; names and types await human review. */
typedef struct Rec { char pad[0xe3]; unsigned char v; char pad2[0x120 - 0xe4]; } Rec;
extern Rec DAT_003417b8[2];
extern int FUN_000def0c(void *);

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
    if (FUN_000def0c(o) != 0) v = 0; else v = DAT_003417b8[i].v;
    if (o->d0[i] != v) return 0;
  }
  return 1;
}

int FUN_000db93c(O *o)
{
  if (!IsIdle(o)) return 0;
  return SidesMatch(o);
}
