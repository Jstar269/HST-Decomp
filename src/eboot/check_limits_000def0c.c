/* HSTMATCH module=EBOOT.BIN start=0x000def0c end=0x000def58 symbol=FUN_000def0c lang=c99 */
/* Clone of src/sharing_main/check_limits_000e30f8.c (hstclone.py tag c17b203): addresses substituted; original from Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): return directly on a failed limit check, and by an AI agent (Claude Code, claude-opus-5-6): write the range test as one condition; exact match verified; names and types await human review. */
extern unsigned char DAT_00338b48;

typedef struct {
  char pad[0xc0];
  int f0;
  int f1;
  int f2;
} Obj;

int FUN_000def0c(Obj *o)
{
  if (DAT_00338b48 != 0) return 0;
  if (o->f1 >= o->f0 && o->f2 >= o->f0) return 1;
  return 0;
}
