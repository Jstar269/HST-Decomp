/* HSTMATCH module=hstp_trans_main.prx start=0x001230bc end=0x001231c0 symbol=FUN_001230bc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/replay_buf.h"

extern char DAT_0038024c;
extern char DAT_00380298;
extern char DAT_00380390;
extern char DAT_003803ac;
extern char DAT_003803d0;
extern void FUN_00121eb4(const char *, ...);

ReplayPlayerFrame *FUN_001230bc(ReplayState *self, int player_idx)
{
  int track;
  int frame;
  ReplayPlayerFrame *ret;

  if (player_idx >= 4) {
    FUN_00121eb4(&DAT_0038024c, &DAT_00380390, &DAT_00380298, 688);
    for (;;) {
    }
  }
  track = self->track_idx;
  if (track >= 9) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003803ac, &DAT_00380298, 689);
    for (;;) {
    }
  }
  frame = self->frame_idx;
  if (frame >= 150) {
    FUN_00121eb4(&DAT_0038024c, &DAT_003803d0, &DAT_00380298, 690);
    for (;;) {
    }
  }
  ret = 0;
  if (frame >= 0 && frame < self->tracks[track].frame_count) {
    ret = &self->player_frames[player_idx][track][frame];
  }
  return ret;
}
