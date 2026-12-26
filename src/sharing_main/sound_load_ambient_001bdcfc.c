/* HSTMATCH module=hstp_trans_main.prx start=0x001bdcfc end=0x001bde64 symbol=FUN_001bdcfc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

extern unsigned int DAT_003eaac8;
extern unsigned char DAT_003eaaf6;
extern char DAT_002d66ac[];
extern char DAT_002d66b0[];
extern char DAT_00390e3c;
extern char DAT_00390e78;
extern char DAT_00390eb0;
extern char DAT_00391080[];
extern char DAT_003b7ebc[];
extern void FUN_001bd5cc(const char *, ...);
extern int FUN_001bf768(int);
extern void FUN_0001c5f4(char *, const char *, ...);
extern void FUN_001be964(SoundMgr *, int, int, int, int);

void FUN_001bdcfc(SoundMgr *self, int group, int mode)
{
  int sub;
  int idx;
  int stage;
  const char *tag;

  if (group < 0 || group >= 8) {
    FUN_001bd5cc(&DAT_00390e3c, &DAT_00390eb0, &DAT_00390e78, 2723);
    for (;;) {
    }
  }
  if (mode == 0) {
    unsigned int s = DAT_003eaac8 * 214013u + 2531011u;
    DAT_003eaac8 = s;
    sub = (int)((s >> 16) & 0x7fffu) % 2;
  } else {
    sub = (mode == 2);
  }
  if (DAT_003eaaf6 != 0) {
    group = 0;
    sub = 0;
  }
  stage = self->stage_id;
  idx = sub + (group * 2 + 362);
  if (stage < 0) {
    stage = self->fallback_id;
  }
  tag = FUN_001bf768(stage) ? DAT_002d66b0 : DAT_002d66ac;
  FUN_0001c5f4(DAT_003b7ebc, DAT_00391080, group, sub, tag);
  FUN_001be964(self, idx, 0, 0, 0);
  self->bgm_entry = self->entries[idx];
}
