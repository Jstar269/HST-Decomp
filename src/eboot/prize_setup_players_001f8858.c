/* HSTMATCH module=EBOOT.BIN start=0x001f8858 end=0x001f898c symbol=FUN_001f8858 lang=c99 */
/* Reconstruction by an AI agent: port of prize_setup_players_00206ee4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

typedef struct PrizePlayer {
  char pad00[0x144];
  int team; /* +0x144 */
  char pad148[0x5bc - 0x148];
  void *model; /* +0x5bc */
} PrizePlayer;

typedef struct PrizeGame {
  char pad00[0x5b];
  unsigned char flag5b; /* +0x5b */
  char pad5c[0x14];
  PrizePlayer *players[4]; /* +0x70 */
} PrizeGame;

typedef struct PrizeSetupObj {
  char pad00[0x3c4];
  void *winner_model; /* +0x3c4 */
  void *partner_model; /* +0x3c8 */
  int winner_idx; /* +0x3cc */
  int partner_idx; /* +0x3d0 */
  int opp0_idx; /* +0x3d4 */
  int opp1_idx; /* +0x3d8 */
  int win_team; /* +0x3dc */
  int lose_team; /* +0x3e0 */
  char pad3e4[0x524 - 0x3e4];
  int mode; /* +0x524 */
  char pad528[0x0c];
  int w534; /* +0x534 */
  int w538; /* +0x538 */
  char pad53c[0x5ae - 0x53c];
  unsigned char flag5ae; /* +0x5ae */
} PrizeSetupObj;

extern PrizeGame *DAT_003386b0;
extern PrizePlayer *FUN_0008882c(PrizeGame *);
extern void FUN_001f7f64(PrizeSetupObj *);

void FUN_001f8858(PrizeSetupObj *self)
{
  PrizePlayer *p;
  int team;
  int i;

  self->flag5ae = 0;
  self->mode = 6;
  self->w534 = 0;
  self->w538 = 0;
  p = FUN_0008882c(DAT_003386b0);
  self->winner_model = p->model;
  team = p->team;
  self->partner_idx = -1;
  self->opp0_idx = -1;
  self->opp1_idx = -1;
  for (i = 0; i < 4; ++i) {
    PrizePlayer *q = DAT_003386b0->players[i];
    int qteam = -1;
    if (q != 0) {
      qteam = q->team;
    }
    if (q != 0 && qteam == team) {
      if (q->model == self->winner_model) {
        self->winner_idx = i;
      } else if (q->model != self->winner_model) {
        self->partner_model = q->model;
        self->partner_idx = i;
      }
    } else if (q != 0) {
      if (self->opp0_idx == -1) {
        self->opp0_idx = i;
      } else if (self->opp0_idx != -1 && self->opp1_idx == -1) {
        self->opp1_idx = i;
      }
    }
  }
  team = FUN_0008882c(DAT_003386b0)->team;
  self->win_team = team;
  self->lose_team = team ^ 1;
  self->flag5ae = DAT_003386b0->flag5b;
  FUN_001f7f64(self);
}
