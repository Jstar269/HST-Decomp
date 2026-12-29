/* HSTMATCH module=EBOOT.BIN start=0x001317bc end=0x001318dc symbol=FUN_001317bc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): select a scene player using the mode index, and by an AI agent (Claude Code, claude-opus-5-6): index the players directly; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

#include "hst/match_cfg.h"

#include "hst/types.h"

struct Self { char pad[0x128]; int unk128; int unk12c; int unk130; };

extern float DAT_002db1bc;
extern float DAT_002db1c0;
extern float DAT_002db1c4;
extern float DAT_002db1c8;
extern CharaScene *DAT_003386b0;
extern MatchCfg *DAT_00338b44;

/* Returns the entry of the global table at 0x70 indexed by the field chosen by mode (5 to 9), or 0. */
CharaPlayer *FUN_001317bc(struct Self *self,int mode)
{
  float tbl[4];
  CharaPlayer *result;

  result = 0;
  tbl[0] = DAT_002db1bc;
  tbl[1] = DAT_002db1c0;
  tbl[2] = DAT_002db1c4;
  tbl[3] = DAT_002db1c8;
  switch (mode) {
  case 5:
    result = DAT_003386b0->players[self->unk128];
    break;
  case 6:
    result = DAT_003386b0->players[self->unk12c];
    break;
  case 7:
    result = DAT_003386b0->players[DAT_00338b44->unk50];
    break;
  case 8:
    result = DAT_003386b0->players[(int)tbl[DAT_00338b44->unk50]];
    break;
  case 9:
    result = DAT_003386b0->players[self->unk130];
    break;
  }
  return result;
}
