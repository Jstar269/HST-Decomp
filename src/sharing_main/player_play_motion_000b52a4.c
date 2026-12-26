/* HSTMATCH module=hstp_trans_main.prx start=0x000b52a4 end=0x000b53d0 symbol=FUN_000b52a4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

typedef struct MotionSlotInfo {
  signed char slot;
  char pad01[15];
} MotionSlotInfo; /* 16 bytes */

extern MotionSlotInfo DAT_002ceb64[];
extern char DAT_0037a6cc;
extern char DAT_0037a704;
extern char DAT_0037aee4;
extern void FUN_00097e3c(const char *, ...);
extern void FUN_000b53d0(void *, int, unsigned char, float, int, unsigned char, float, float, int, int, int);

void FUN_000b52a4(void *self, int motion_id, unsigned char flag, float blend)
{
  int ids[2];
  unsigned char flags[2];
  float blends[2];

  if (motion_id < -1 || motion_id >= 277) {
    FUN_00097e3c(&DAT_0037a6cc, &DAT_0037aee4, &DAT_0037a704, 12034);
    for (;;) {
    }
  }
  if (motion_id < 0) {
    ids[0] = -1;
    ids[1] = -1;
    flags[0] = 0;
    flags[1] = 0;
    blends[0] = -1.0f;
    blends[1] = -1.0f;
  } else {
    signed char slot = DAT_002ceb64[motion_id].slot;
    if (slot < 0) {
      ids[0] = motion_id;
      ids[1] = -1;
      flags[0] = flag;
      flags[1] = 0;
      blends[0] = blend;
      blends[1] = -1.0f;
    } else {
      int i;
      for (i = 0; i < 2; ++i) {
        if (i == slot) {
          ids[i] = motion_id;
          flags[i] = flag;
          blends[i] = blend;
        } else {
          ids[i] = 32767;
          flags[i] = 0;
          blends[i] = 0.0f;
        }
      }
    }
  }
  FUN_000b53d0(self, ids[0], flags[0], blends[0], ids[1], flags[1], blends[1], 0.0f, 1, 0, 0);
}
