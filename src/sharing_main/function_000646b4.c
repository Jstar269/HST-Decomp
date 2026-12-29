/* HSTMATCH module=hstp_trans_main.prx start=0x000646b4 end=0x000646f4 symbol=FUN_000646b4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): passed the tint object and its alpha when both flags permit drawing; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0x51];
  unsigned char unk51;
  unsigned char fading;
  char pad53;
  float alpha;
} ScreenTint;

extern void FUN_00063f4c(ScreenTint *, float);

void FUN_000646b4(ScreenTint *self)
{
  int draw = self->fading != 0;
  if (draw)
    draw = (self->unk51 != 0) ^ 1;
  if (draw)
    FUN_00063f4c(self, self->alpha);
}
