/* HSTMATCH module=hstp_trans_main.prx start=0x000e83a4 end=0x000e84b4 symbol=FUN_000e83a4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/effect_ball.h"

typedef struct BallSparkEffect {
  char pad00[0x3c];
  BallEffectCfg *cfg; /* +0x3c */
  void *mesh; /* +0x40 */
  int stride44; /* +0x44 */
  int pad48;
  int pad4c;
  void *elems; /* +0x50 */
} BallSparkEffect;

extern char DAT_0037d8c4;
extern char DAT_0037d91c;
extern char DAT_0037d8f8;
extern char DAT_0037d908;
extern void FUN_000e5ac0(const char *, ...);
extern void *FUN_00000a90(unsigned int);
extern void *FUN_000008d8(void *, void (*)(void *), void *, unsigned int, unsigned int);
extern void FUN_000e84b4(void *);
extern void *FUN_00000bcc(unsigned int);
extern void *FUN_0005b9c4(void *, int, int, int, int, int);

void FUN_000e83a4(BallSparkEffect *self)
{
  int n;
  void *mem;

  if (self->elems != 0) {
    FUN_000e5ac0(&DAT_0037d8c4, &DAT_0037d91c, &DAT_0037d8f8, 760);
    for (;;) {
    }
  }
  if (self->mesh != 0) {
    FUN_000e5ac0(&DAT_0037d8c4, &DAT_0037d908, &DAT_0037d8f8, 761);
    for (;;) {
    }
  }
  self->stride44 = 6;
  n = self->cfg->count;
  self->elems = FUN_000008d8(FUN_00000a90((unsigned int)(n * 112 + 16)), FUN_000e84b4, 0, 112, (unsigned int)n);
  mem = FUN_00000bcc(112);
  if (mem != 0) {
    mem = FUN_0005b9c4(mem, 1, self->cfg->count * self->stride44, 1, 1, 0);
  }
  self->mesh = mem;
}
