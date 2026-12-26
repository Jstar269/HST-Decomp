/* HSTMATCH module=hstp_trans_main.prx start=0x001231c0 end=0x00123284 symbol=FUN_001231c0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/replay_buf.h"

extern char DAT_0038024c;
extern char DAT_00380298;
extern char DAT_003803ac;
extern char DAT_003803d0;
extern void FUN_00121eb4(const char *, ...);

ReplayBallFrame *FUN_001231c0(ReplayState *self)
{
  int track = self->track_idx;
  int frame;
  ReplayBallFrame *ret;

  if (track >= 9) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003803ac, &DAT_00380298, 702);
    for (;;) {
    }
  }
  frame = self->frame_idx;
  if (frame >= 150) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003803d0, &DAT_00380298, 703);
    for (;;) {
    }
  }
  ret = 0;
  if (frame >= 0 && frame < self->tracks[track].frame_count) {
    ret = &self->ball_frames[track][frame];
  }
  return ret;
}
