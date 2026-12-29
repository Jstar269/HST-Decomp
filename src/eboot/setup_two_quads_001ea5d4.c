/* HSTMATCH module=EBOOT.BIN start=0x001ea5d4 end=0x001ea814 symbol=FUN_001ea5d4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): index the players and quads in the loop; exact match verified; names and types await human review. */
#include "hst/rule_obj.h"

#include "hst/chara_player.h"

#include "hst/two_quad_screen.h"

#define SPRITE_ALPHA_SCALE 128.0f /* alpha 1.0 maps to this byte value */
#define COLOR_GRAY 0x808080       /* colour part of the packed quad colour */

extern CharaScene *DAT_003386b0;
extern RuleObj *DAT_00338b44;
extern void FUN_000edec0(float, float, float, float, float, TwoQuadTex *, TwoQuadRec *, int, int);
extern void FUN_000ffc3c(TwoQuadRec *, int);
extern void FUN_001031e8(TwoQuadScreen *);

/* Sizes two quads per pass to the texture of an image, colours them with the sprite's alpha and draws them
   (the second quad only while the global flag is clear). */
void FUN_001ea5d4(TwoQuadScreen *screen)
{
  int i = 0;
  unsigned char flag = (DAT_00338b44->doubles != 0) ^ 1;
  int sa = screen->selA[flag];
  int sb = screen->selB[flag];
  do {
    TwoQuadRec *q;
    TwoQuadTex *t;
    int w;
    int h;
    TwoQuadSprite *s;
    t = &DAT_003386b0->players[i]->tex;
    q = screen->quad[sb + i];
    w = t->w;
    h = t->h;
    q->x2 = q->x + w;
    q->y2 = q->y + h;
    FUN_000ffc3c(q, -12);
    s = screen->spr[sa];
    q->color = (((int)(s->alpha * SPRITE_ALPHA_SCALE) & 0xff) << 24) | COLOR_GRAY;
    FUN_000edec0(s->unk60, s->unk64, 32.0f / (float)w, 1.0f, 1.0f, t, q, 0, 0);
    if ((DAT_00338b44->doubles != 0) ^ 1) {
      t = &DAT_003386b0->players[i + 2]->tex;
      q = screen->quad[sb + i + 2];
      w = t->w;
      h = t->h;
      q->x2 = q->x + w;
      q->y2 = q->y + h;
      FUN_000ffc3c(q, -12);
      q->color = (((int)(s->alpha * SPRITE_ALPHA_SCALE) & 0xff) << 24) | COLOR_GRAY;
      FUN_000edec0(s->unk60, s->unk64, 32.0f / (float)w, 1.0f, 1.0f, t, q, 0, 0);
    }
    i++;
  } while (i < 2);
  FUN_001031e8(screen);
}
