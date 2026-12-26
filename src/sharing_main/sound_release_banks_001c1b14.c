/* HSTMATCH module=hstp_trans_main.prx start=0x001c1b14 end=0x001c1c84 symbol=FUN_001c1b14 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/sound_mgr.h"

extern int DAT_0038d280[8];
extern int DAT_0038d26c[5];
extern char DAT_00390e3c;
extern char DAT_00390e78;
extern char DAT_003910a8;
extern void FUN_001bd5cc(const char *, ...);
extern void FUN_00063304(void *, int);

static inline int is_loaded(SoundMgr *mgr, int id)
{
  return (id < 474) && (mgr->entries[id] != 0);
}

static inline void release_sound_entry(SoundMgr *mgr, int id)
{
  if (id < 0 || id >= 474) {
    FUN_001bd5cc(&DAT_00390e3c, &DAT_003910a8, &DAT_00390e78, 2860);
    for (;;) {
    }
  }
  if (is_loaded(mgr, id)) {
    if (mgr->entries[id] != 0) {
      FUN_00063304(mgr->entries[id], 1);
      mgr->entries[id] = 0;
    }
  }
}

void FUN_001c1b14(SoundMgrHolder *holder)
{
  SoundMgr *mgr = holder->mgr;

  for (int i = 0; i < 8; ++i) {
    release_sound_entry(mgr, DAT_0038d280[i]);
  }
  for (int i = 0; i < 5; ++i) {
    release_sound_entry(mgr, DAT_0038d26c[i]);
  }
}
