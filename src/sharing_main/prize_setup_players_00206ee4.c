/* HSTMATCH module=hstp_trans_main.prx start=0x00206ee4 end=0x00207044 symbol=FUN_00206ee4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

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

extern PrizeGame *DAT_003e19f0;
extern char DAT_003963d4;
extern char DAT_00396428;
extern char DAT_00396878;
extern PrizePlayer *FUN_00089f84(PrizeGame *);
extern void FUN_001fbc18(const char *, ...);
extern void FUN_00206590(PrizeSetupObj *);

void FUN_00206ee4(PrizeSetupObj *self)
{
  PrizePlayer *p;
  int team;
  int i;

  self->flag5ae = 0;
  self->mode = 6;
  self->w534 = 0;
  self->w538 = 0;
  p = FUN_00089f84(DAT_003e19f0);
  if (p == 0) {
    FUN_001fbc18(&DAT_003963d4, &DAT_00396878, &DAT_00396428, 7832);
    for (;;) {
    }
  }
  self->winner_model = p->model;
  team = p->team;
  self->partner_idx = -1;
  self->opp0_idx = -1;
  self->opp1_idx = -1;
  for (i = 0; i < 4; ++i) {
    PrizePlayer *q = DAT_003e19f0->players[i];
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
  team = FUN_00089f84(DAT_003e19f0)->team;
  self->win_team = team;
  self->lose_team = team ^ 1;
  self->flag5ae = DAT_003e19f0->flag5b;
  FUN_00206590(self);
}
