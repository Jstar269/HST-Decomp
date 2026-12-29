/* HSTMATCH module=EBOOT.BIN start=0x000637f0 end=0x00063830 symbol=FUN_000637f0 lang=c99 */
/* Clone of src/sharing_main/function_000646b4.c (hstclone.py tag u6cr5e) corrected by an AI agent (Codex, gpt-6.3-astra): passed the tint object and its alpha when both flags permit drawing; exact match verified; names and types await human review. */
typedef struct {
  char pad00[0x51];
  unsigned char unk51;
  unsigned char fading;
  char pad53;
  float alpha;
} ScreenTint;

extern void FUN_00063088(ScreenTint *, float);

void FUN_000637f0(ScreenTint *self)
{
  int draw = self->fading != 0;
  if (draw)
    draw = (self->unk51 != 0) ^ 1;
  if (draw)
    FUN_00063088(self, self->alpha);
}
