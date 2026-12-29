/* HSTMATCH module=hstp_trans_main.prx start=0x00100110 end=0x001002d0 symbol=FUN_00100110 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the records; the marker of the partner is shown by the inline function of the event handler; exact match verified; names and types await human review. MATCH-PENDING matching idiom: both ways of the last comparison do the same. */
#pragma opt_unroll_loops off
#include "hst/types.h"
#include "hst/hud_scene.h"
#include "hst/match_cfg.h"

typedef struct { float x, y, z, w; } Vec4;

typedef struct {
  char pad0[0x20];
  Vec4 f20;
} Blk;

typedef struct {
  char pad0[0x144];
  int f144;
  char pad148[0x4e8 - 0x148];
  int f4e8;
} Player;

typedef struct {
  char pad0[0x3c];
  int f3c;
  char pad40[0x30];
  Player *players[6];
  Blk *f88;
} Mgr;

typedef struct {
  char pad0[0x198];
  int f198;
} Cur;

typedef struct {
  char pad0[0x44];
  float f44;
} Out;

extern Mgr *DAT_003e19f0;
extern u8 DAT_003e19f8;
extern Cur *DAT_003e1e04;
extern MatchCfg *DAT_003e1e84;
extern Out *DAT_003e95c4;

/* Shows the marker in doubles, as the event function of the HUD manager (0x000febfc) does. */
static inline void FreeMarker(HudMarker *marker, u8 doubles)
{
  if (doubles) {
    marker->hidden = 0;
    marker->onScreen = 1;
  }
}

/* Index of the local player; 0 without its object. */
static inline int LocalPlayer(void)
{
  return DAT_003e19f8 != 0 ? (DAT_003e1e04 == 0 ? 0 : DAT_003e1e04->f198) : 0;
}

extern float FUN_00022500(Vec4 *, Vec4 *);
extern float FUN_00022e6c(float);
extern void FUN_000f6c38(struct HudWidget *, int, int);

/* Clears the panel's records, shows the speed of the ball and shows the partner's marker in doubles. */
void FUN_00100110(HudScene *self, int team, int player)
{
  int isLocal = DAT_003e19f0->players[player]->f4e8 == 1;
  HudPanel *panel = self->unk88;
  unsigned i;
  Vec4 v;
  float scaled;
  u8 doubles;

  for (i = 0; i < HUD_REC_COUNT; i++) {
    panel->recs[i].unk0 = 0;
    panel->recs[i].unk4 = 0x10;
    panel->recs[i].unk8 = 0;
    panel->recs[i].unkc = -1;
    panel->recs[i].unk10 = 0;
    panel->recs[i].unk14 = 0;
    panel->recs[i].unk20 = 0;
    panel->recs[i].unk24 = 0;
    panel->recs[i].unk28 = 0;
    panel->recs[i].unk2c = 1.0f;
    panel->recs[i].unk30 = 0;
  }
  v.x = DAT_003e19f0->f88->f20.x;
  v.y = DAT_003e19f0->f88->f20.y;
  v.z = DAT_003e19f0->f88->f20.z;
  v.w = DAT_003e19f0->f88->f20.w;
  scaled = FUN_00022e6c(FUN_00022500(&v, &v)) * 3.6f;
  if (DAT_003e19f0->f3c != 7) {
    DAT_003e95c4->f44 = scaled;
  }
  if (isLocal) {
    FUN_000f6c38(self->unk6c, (int)scaled, team);
  }
  doubles = !DAT_003e1e84->flag45;
  if (doubles) {
    /* The game asks for the team of the local player here, but shows the marker either way. */
    if (team != DAT_003e19f0->players[LocalPlayer()]->f144) {
      FreeMarker(self->marker, doubles);
    } else {
      FreeMarker(self->marker, doubles);
    }
  }
}
