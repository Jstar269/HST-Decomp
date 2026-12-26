/* HSTMATCH module=hstp_trans_main.prx start=0x00121f3c end=0x001220cc symbol=FUN_00121f3c lang=c99 helpers=FUN_00121eb4@0x00121eb4-0x00121ee0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/replay_buf.h"

extern char DAT_00380230;
extern char DAT_0038024c;
extern char DAT_00380278;
extern char DAT_00380298;
extern char DAT_003802a4;
extern char DAT_003802c8;
extern void *FUN_0001c848(void);
extern int FUN_0001c8a0(void);
static void FUN_00121eb4(...) {}

void FUN_00121f3c(ReplayState *self)
{
  char *base;
  int size;
  char *end;
  char *player_start;
  char *ball_start;
  char *p;
  int i;
  int j;

  self->b4c = 0;
  self->w50 = 0;
  self->b54 = 0;
  self->w58 = 0;
  self->w44 = 0;
  self->w48 = 0;
  self->cur_track = 0;
  self->stop_track = 0;
  self->w64 = 0;
  self->track_idx = 0;
  self->w6c = 0;
  self->frame_idx = 0;

  base = (char *)FUN_0001c848();
  size = FUN_0001c8a0();
  end = base + size;
  player_start = end - (4 * 9 * 150 * (int)sizeof(ReplayPlayerFrame));
  ball_start = player_start - (9 * 150 * (int)sizeof(ReplayBallFrame));
  FUN_00121eb4(&DAT_00380230, (unsigned int)(end - ball_start) >> 10);
  if (ball_start < base) {
    FUN_00121eb4(&DAT_0038024c, &DAT_00380278, &DAT_00380298, 49);
    for (;;) {
    }
  }
  p = ball_start;
  for (i = 0; i < 9; ++i) {
    self->ball_frames[i] = (ReplayBallFrame *)p;
    p += 150 * (int)sizeof(ReplayBallFrame);
  }
  if (p != player_start) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003802a4, &DAT_00380298, 55);
    for (;;) {
    }
  }
  p = player_start;
  for (j = 0; j < 4; ++j) {
    int k;
    for (k = 0; k < 9; ++k) {
      self->player_frames[j][k] = (ReplayPlayerFrame *)p;
      p += 150 * (int)sizeof(ReplayPlayerFrame);
    }
  }
  if (p != end) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003802c8, &DAT_00380298, 64);
    for (;;) {
    }
  }
}
