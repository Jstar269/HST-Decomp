/* HSTMATCH module=hstp_trans_main.prx start=0x000e5bdc end=0x000e5cec symbol=FUN_000e5bdc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/effect_ball.h"

typedef struct BallTrailEffect {
  char pad00[0x3c];
  BallEffectCfg *cfg; /* +0x3c */
  void *mesh; /* +0x40 */
  int pad44;
  int stride48; /* +0x48 */
  int base_count; /* +0x4c */
  int span_count; /* +0x50 */
  void *elems; /* +0x54 */
} BallTrailEffect;

extern char DAT_0037d8c4;
extern char DAT_0037d8f0;
extern char DAT_0037d8f8;
extern char DAT_0037d908;
extern void FUN_000e5ac0(const char *, ...);
extern void *FUN_00000a90(unsigned int);
extern void *FUN_000008d8(void *, void (*)(void *), void *, unsigned int, unsigned int);
extern void FUN_000e5cec(void *);
extern void *FUN_00000bcc(unsigned int);
extern void *FUN_0005b814(void *, int, int, int, int, int);

void FUN_000e5bdc(BallTrailEffect *self)
{
  int n;
  void *mem;

  if (self->elems != 0) {
    FUN_000e5ac0(&DAT_0037d8c4, &DAT_0037d8f0, &DAT_0037d8f8, 329);
    for (;;) {
    }
  }
  if (self->mesh != 0) {
    FUN_000e5ac0(&DAT_0037d8c4, &DAT_0037d908, &DAT_0037d8f8, 330);
    for (;;) {
    }
  }
  self->stride48 = 2;
  self->base_count = self->cfg->count;
  self->span_count = self->base_count + 3;
  n = self->span_count + 3;
  self->elems = FUN_000008d8(FUN_00000a90((unsigned int)(n * 16 + 16)), FUN_000e5cec, 0, 16, (unsigned int)n);
  mem = FUN_00000bcc(112);
  if (mem != 0) {
    mem = FUN_0005b814(mem, 1, self->stride48 * n, 1, 1, 0);
  }
  self->mesh = mem;
}
