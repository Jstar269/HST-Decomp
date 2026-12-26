/* HSTMATCH module=hstp_trans_main.prx start=0x001bd730 end=0x001bd8b0 symbol=FUN_001bd730 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

extern int DAT_002d5f74;
extern char DAT_00390e3c;
extern char DAT_00390e78;
extern char DAT_00390fbc;
extern char DAT_00390fd8[];
extern char DAT_003b3e6c[];
extern char DAT_003b7ebc[];
extern void FUN_001bd5cc(const char *, ...);
extern void FUN_001bde64(SoundMgr *, int);
extern void *FUN_00010184(int, int);
extern void FUN_0001bb2c(char *, void *, int);
extern void FUN_0001c5f4(char *, const char *, ...);
extern void FUN_001be964(SoundMgr *, int, int, int, int);
extern void FUN_0001c73c(char *);
extern void *FUN_0001c848(void);
extern int FUN_0001c8a0(void);
extern void FUN_000104e0(void *);

void FUN_001bd730(SoundMgr *self, int stage_id, int flags)
{
  void *buf;
  void *p;
  int sz;

  if (stage_id >= 20) {
    FUN_001bd5cc(&DAT_00390e3c, &DAT_00390fbc, &DAT_00390e78, 2407);
    for (;;) {
    }
  }
  if (self->stage_id >= 0) {
    FUN_001bde64(self, self->stage_id + 14);
    FUN_001bde64(self, self->stage_id + 92);
    FUN_001bde64(self, self->stage_id + 112);
    self->stage_id = -1;
  }
  buf = FUN_00010184(64, 0x100000);
  FUN_0001bb2c(DAT_003b3e6c, buf, 0x100000);
  FUN_0001c5f4(DAT_003b7ebc, DAT_00390fd8, stage_id + 1);
  {
    int opt = 0;
    if ((flags & 1) != 0) {
      opt = DAT_002d5f74;
    }
    FUN_001be964(self, stage_id + 14, 0, 0, opt);
  }
  FUN_001be964(self, stage_id + 92, 0, 0, 0);
  self->stage_se_id = stage_id + 112;
  FUN_001be964(self, stage_id + 112, 0, 0, 0);
  self->stage_id = stage_id;
  FUN_0001c73c(DAT_003b7ebc);
  p = FUN_0001c848();
  sz = FUN_0001c8a0();
  FUN_0001bb2c(DAT_003b3e6c, p, sz);
  FUN_000104e0(buf);
}
