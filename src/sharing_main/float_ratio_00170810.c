/* HSTMATCH module=hstp_trans_main.prx start=0x00170810 end=0x00170860 symbol=FUN_00170810 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2), corrected by an AI agent (Codex, gpt-6.3-astra): named the scale, base and doubled difference of the ratio; exact match verified; names and types await human review. */
typedef struct Obj {
  char pad_00[0x44];
  float f44;
  float f48;
} Obj;

extern float FUN_00170038(Obj *, void *);

float FUN_00170810(Obj *self, void *arg)
{
  float value;
  float base;
  float scale;
  float delta;

  scale = self->f48;
  value = FUN_00170038(self, arg);
  base = self->f44;
  delta = (value - base) * 2.0f;
  return scale * ((delta + base) / base);
}
