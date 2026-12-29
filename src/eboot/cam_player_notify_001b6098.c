/* HSTMATCH module=EBOOT.BIN start=0x001b6098 end=0x001b61bc symbol=FUN_001b6098 lang=c99 */
/* Clone of src/sharing_main/cam_player_notify_001c3d58.c (hstclone.py tag s10170158a4r1e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): share the scene camera and player array; MATCH-PENDING matching idiom: single-case mode switch; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad[0x7c]; int f7c; } Self;
extern CharaScene *DAT_003386b0;
extern int DAT_00338b44;
extern char DAT_0034179c;
extern float FUN_000224d8(Vec4 *, Vec4 *);
extern void FUN_00022e44(float);
extern int FUN_000dea20(int, int);
extern int FUN_00093838(MotionModel *);
extern void FUN_001b1d10(void *, int, int, int);

void FUN_001b6098(Self *self, int mode)
{
  PlayerCamera *c = DAT_003386b0->cam;
  Vec4 v;
  int idx;
  CharaPlayer *p;
  if (c == 0) return;
  v.x = c->x;
  v.y = c->y;
  v.z = c->z;
  v.w = c->w;
  FUN_00022e44(FUN_000224d8(&v, &v));
  switch (mode) {
  case 1:
    if (FUN_000dea20(DAT_00338b44, -1)) self->f7c = 1;
    break;
  }
  idx = c->playerIndex;
  if (idx >= 0) {
    p = DAT_003386b0->players[idx];
    if (p != 0) {
      if (p->unk4d9 != 0) {
        FUN_001b1d10(&DAT_0034179c, 0x56, FUN_00093838(p->model), 0);
      } else {
        FUN_001b1d10(&DAT_0034179c, 0x55, FUN_00093838(p->model), 0);
      }
    }
  }
}
