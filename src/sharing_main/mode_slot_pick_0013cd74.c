/* HSTMATCH module=hstp_trans_main.prx start=0x0013cd74 end=0x0013ce94 symbol=FUN_0013cd74 lang=c99 */
/* Reconstruction by an AI agent: clone of the source of mode_slot_pick_001317bc.c in the other module, addresses substituted by a script (try/ow1104b/twinclone.py); corrected by an AI agent (Codex, gpt-6.3-astra): select a scene player using the mode index, and by an AI agent (Claude Code, claude-opus-5-6): index the players directly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

#include "hst/match_cfg.h"

#include "hst/types.h"

struct Self { char pad[0x128]; int unk128; int unk12c; int unk130; };

extern float DAT_003823c8;
extern float DAT_003823cc;
extern float DAT_003823d0;
extern float DAT_003823d4;
extern CharaScene *DAT_003e19f0;
extern MatchCfg *DAT_003e1e84;

/* Returns the entry of the global table at 0x70 indexed by the field chosen by mode (5 to 9), or 0. */
CharaPlayer *FUN_0013cd74(struct Self *self,int mode)
{
  float tbl[4];
  CharaPlayer *result;

  result = 0;
  tbl[0] = DAT_003823c8;
  tbl[1] = DAT_003823cc;
  tbl[2] = DAT_003823d0;
  tbl[3] = DAT_003823d4;
  switch (mode) {
  case 5:
    result = DAT_003e19f0->players[self->unk128];
    break;
  case 6:
    result = DAT_003e19f0->players[self->unk12c];
    break;
  case 7:
    result = DAT_003e19f0->players[DAT_003e1e84->unk50];
    break;
  case 8:
    result = DAT_003e19f0->players[(int)tbl[DAT_003e1e84->unk50]];
    break;
  case 9:
    result = DAT_003e19f0->players[self->unk130];
    break;
  }
  return result;
}
