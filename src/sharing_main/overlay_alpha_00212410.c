/* HSTMATCH module=hstp_trans_main.prx start=0x00212410 end=0x00212634 symbol=FUN_00212410 lang=c99 */
/* Clone of src/eboot/overlay_alpha_00203ba8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; names and types await human review. */
#include "hst/types.h"

#include "hst/look_obj.h"

typedef struct {
    float x;
    float y;
    float w;
    float h;
} Ext;

typedef struct {
    float x;
    float y;
    float w;
    float h;
    float pad[3];
    union {
        unsigned int word;
        unsigned char channel[4]; /* alpha is the last one */
    } col;
} Blk;

extern float DAT_00397258;
extern float DAT_003d44d0[];

extern void FUN_00051e30(int, int, int, int, int, int, int);
extern void FUN_00212634(LookObj *, int, int);
extern void FUN_000522c0(int);
extern void FUN_00022570(Ext *, float *, Ext *);
extern void FUN_00051d38(int, float);
extern void FUN_000524d0(int, unsigned int, float, float, float, float, float);

/* Draws the overlay: renders the entries into the first target, then, while the global scale is non-zero and the
   fade has progressed past the fade-in start, draws a full-screen quad whose alpha follows the progress. */
void FUN_00212410(LookObj *self)
{
  int i;
  int step;
  int peak;
  int progress;
  int span;
  int divisor;
  unsigned char alpha;
  float aspect;
  float value;
  Blk blk;

  if (self->active == 0) return;
  FUN_00051e30(self->unk520, 0, 0, 0x1e0, 0x110, 0, 0);
  i = 1;
  if (self->unk14 > 1) {
    do {
      FUN_00212634(self, i, 0);
      i = i + 1;
    } while (i < self->unk14);
  }
  FUN_000522c0(self->unk520);
  if (DAT_00397258 == 0.0f) return;
  step = self->unke4;
  peak = (int)(self->unk514 * (float)(step << 3));
  if (peak > 0xff) peak = 0xff;
  progress = (int)(self->unk510 * 4096.0f);
  span = step << 4;
  if (4096 - span < progress) {
    divisor = span;
    if (divisor == 0) divisor = 1;
    blk.col.word = self->unkf0;
    value = (float)((peak * (progress - (4096 - span))) / divisor);
    value = value * DAT_00397258;
    alpha = (unsigned char)(value / 2.0f);
    blk.col.channel[3] = alpha;
    blk.x = 0.0f;
    blk.y = 0.0f;
    blk.w = 1000.0f;
    blk.h = 1.0f;
    FUN_00022570((Ext *)&blk, DAT_003d44d0, (Ext *)&blk);
    aspect = blk.w / blk.h;
    FUN_00051d38(self->unk524, 3000.0f);
    FUN_00051e30(self->unk524, 0, 0, 0x1e0, 0x110, 0, 0);
    FUN_000524d0(self->unk524, blk.col.word, 0.0f, 0.0f, 480.0f, 272.0f, aspect);
    FUN_000522c0(self->unk524);
  }
}

/* Matching notes: the colour argument of FUN_000524d0 is declared unsigned int (with int, the handle and colour loads swap); the clamp must be `n > 0xff` (`n >= 0x100` allocates the slti to v1 instead of at); the 4-float extent is the first 16 bytes of the 32-u8 Blk aggregate whose last word is the colour. */
