/* HSTMATCH module=hstp_trans_main.prx start=0x001f8878 end=0x001f8ab8 symbol=FUN_001f8878 lang=c99 */
/* Clone of src/eboot/setup_two_quads_001ea5d4.c (hstclone.py tag s10170049g1r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): index the players and quads in the loop; exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/chara_player.h"

#include "hst/two_quad_screen.h"

#define SPRITE_ALPHA_SCALE 128.0f /* alpha 1.0 maps to this byte value */
#define COLOR_GRAY 0x808080       /* colour part of the packed quad colour */

extern CharaScene *DAT_003e19f0;
extern RuleObj *DAT_003e1e84;
extern void FUN_000f3588(float, float, float, float, float, TwoQuadTex *, TwoQuadRec *, int, int);
extern void FUN_00105570(TwoQuadRec *, int);
extern void FUN_00108aec(TwoQuadScreen *);

/* Sizes two quads per pass to the texture of an image, colours them with the sprite's alpha and draws them
   (the second quad only while the global flag is clear). */
void FUN_001f8878(TwoQuadScreen *screen)
{
  int i = 0;
  unsigned char flag = (DAT_003e1e84->doubles != 0) ^ 1;
  int sa = screen->selA[flag];
  int sb = screen->selB[flag];
  do {
    TwoQuadRec *q;
    TwoQuadTex *t;
    int w;
    int h;
    TwoQuadSprite *s;
    t = &DAT_003e19f0->players[i]->tex;
    q = screen->quad[sb + i];
    w = t->w;
    h = t->h;
    q->x2 = q->x + w;
    q->y2 = q->y + h;
    FUN_00105570(q, -12);
    s = screen->spr[sa];
    q->color = (((int)(s->alpha * SPRITE_ALPHA_SCALE) & 0xff) << 24) | COLOR_GRAY;
    FUN_000f3588(s->unk60, s->unk64, 32.0f / (float)w, 1.0f, 1.0f, t, q, 0, 0);
    if ((DAT_003e1e84->doubles != 0) ^ 1) {
      t = &DAT_003e19f0->players[i + 2]->tex;
      q = screen->quad[sb + i + 2];
      w = t->w;
      h = t->h;
      q->x2 = q->x + w;
      q->y2 = q->y + h;
      FUN_00105570(q, -12);
      q->color = (((int)(s->alpha * SPRITE_ALPHA_SCALE) & 0xff) << 24) | COLOR_GRAY;
      FUN_000f3588(s->unk60, s->unk64, 32.0f / (float)w, 1.0f, 1.0f, t, q, 0, 0);
    }
    i++;
  } while (i < 2);
  FUN_00108aec(screen);
}
