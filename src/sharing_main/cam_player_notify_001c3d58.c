/* HSTMATCH module=hstp_trans_main.prx start=0x001c3d58 end=0x001c3e7c symbol=FUN_001c3d58 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): share the scene camera and player array; MATCH-PENDING matching idiom: single-case mode switch; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad[0x7c]; int f7c; } Self;
extern CharaScene *DAT_003e19f0;
extern int DAT_003e1e84;
extern char DAT_003eaad8;
extern float FUN_00022500(Vec4 *, Vec4 *);
extern void FUN_00022e6c(float);
extern int FUN_000e2c0c(int, int);
extern int FUN_0009575c(MotionModel *);
extern void FUN_001bfd3c(void *, int, int, int);

void FUN_001c3d58(Self *self, int mode)
{
  PlayerCamera *c = DAT_003e19f0->cam;
  Vec4 v;
  int idx;
  CharaPlayer *p;
  if (c == 0) return;
  v.x = c->x;
  v.y = c->y;
  v.z = c->z;
  v.w = c->w;
  FUN_00022e6c(FUN_00022500(&v, &v));
  switch (mode) {
  case 1:
    if (FUN_000e2c0c(DAT_003e1e84, -1)) self->f7c = 1;
    break;
  }
  idx = c->playerIndex;
  if (idx >= 0) {
    p = DAT_003e19f0->players[idx];
    if (p != 0) {
      if (p->unk4d9 != 0) {
        FUN_001bfd3c(&DAT_003eaad8, 0x56, FUN_0009575c(p->model), 0);
      } else {
        FUN_001bfd3c(&DAT_003eaad8, 0x55, FUN_0009575c(p->model), 0);
      }
    }
  }
}
