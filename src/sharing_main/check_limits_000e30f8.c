/* HSTMATCH module=hstp_trans_main.prx start=0x000e30f8 end=0x000e3144 symbol=FUN_000e30f8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): return directly on a failed limit check, and by an AI agent (Claude Code, claude-opus-5-6): write the range test as one condition; exact match verified; names and types await human review. */
extern unsigned char DAT_003e1e88;

typedef struct {
  char pad[0xc0];
  int f0;
  int f1;
  int f2;
} Obj;

int FUN_000e30f8(Obj *o)
{
  if (DAT_003e1e88 != 0) return 0;
  if (o->f1 >= o->f0 && o->f2 >= o->f0) return 1;
  return 0;
}
