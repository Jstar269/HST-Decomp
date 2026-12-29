/* HSTMATCH module=EBOOT.BIN start=0x000fa9d4 end=0x000fab94 symbol=FUN_000fa9d4 lang=c99 */
/* Clone of src/sharing_main/init_records_00100110.c (hstclone.py tag c17b203): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the records; the marker of the partner is shown by the inline function of the event handler; exact match verified; names and types await human review. MATCH-PENDING matching idiom: both ways of the last comparison do the same. */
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

extern Mgr *DAT_003386b0;
extern u8 DAT_003386b8;
extern Cur *DAT_00338ac4;
extern MatchCfg *DAT_00338b44;
extern Out *DAT_00340284;

/* Shows the marker in doubles, as the event function of the HUD manager (0x000f9508) does. */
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
  return DAT_003386b8 != 0 ? (DAT_00338ac4 == 0 ? 0 : DAT_00338ac4->f198) : 0;
}

extern float FUN_000224d8(Vec4 *, Vec4 *);
extern float FUN_00022e44(float);
extern void FUN_000f1570(struct HudWidget *, int, int);

/* Clears the panel's records, shows the speed of the ball and shows the partner's marker in doubles. */
void FUN_000fa9d4(HudScene *self, int team, int player)
{
  int isLocal = DAT_003386b0->players[player]->f4e8 == 1;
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
  v.x = DAT_003386b0->f88->f20.x;
  v.y = DAT_003386b0->f88->f20.y;
  v.z = DAT_003386b0->f88->f20.z;
  v.w = DAT_003386b0->f88->f20.w;
  scaled = FUN_00022e44(FUN_000224d8(&v, &v)) * 3.6f;
  if (DAT_003386b0->f3c != 7) {
    DAT_00340284->f44 = scaled;
  }
  if (isLocal) {
    FUN_000f1570(self->unk6c, (int)scaled, team);
  }
  doubles = !DAT_00338b44->flag45;
  if (doubles) {
    /* The game asks for the team of the local player here, but shows the marker either way. */
    if (team != DAT_003386b0->players[LocalPlayer()]->f144) {
      FreeMarker(self->marker, doubles);
    } else {
      FreeMarker(self->marker, doubles);
    }
  }
}
