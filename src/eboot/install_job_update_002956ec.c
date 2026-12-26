/* HSTMATCH module=EBOOT.BIN start=0x002956ec end=0x00295cc4 symbol=FUN_002956ec lang=c99 rodata=0x002cac60 helpers=FUN_00294684@0x00294684-0x002946b0 */
/* Reconstruction by an AI agent from the disassembly (same-file static debug-print stub FUN_00294684 placed at its own retail address by helpers=); exact match verified; names and types await human review. */
#include "hst/install_job.h"

typedef struct TextBank TextBank;
typedef struct RangeOwner RangeOwner;
typedef struct Install { char pad00[0x3c]; InstallJob *job; } Install;

enum {
  CLUSTER = 0x8000,             /* a Memory Stick file takes whole clusters */
  SAVE_EXTRA_KB = 96,
  REFILL_SIZE = 0x20000,
  THREAD_POLL_US = 100,
  TEXT_BANK = 17,
  TEXT_GROUP = 15
};
#define ERROR_CANCELLED 0x80000006
#define ERROR_NO_STICK 0x80010013
#define ERROR_NO_SPACE 0x8001001c
#define ERROR_NO_DEVICE 0x80020321

extern char DAT_002cb2c8[]; /* "Save File Size: %u\n" */
extern char DAT_002cb2dc[]; /* "MS Remain Size: %lld\n" */
extern RangeOwner *DAT_003415ac;
extern int FUN_0011564c(RangeOwner *);
extern int FUN_001155c0(RangeOwner *);
extern int FUN_001156d4(RangeOwner *);
extern TextBank *FUN_0018c9f4(int);
extern const char *FUN_0018f1ac(TextBank *, int, int);
extern void FUN_00294840(InstallJob *, int);
extern void FUN_002954c8(InstallJob *, int);
extern void FUN_002955b4(RangeOwner *);
extern void FUN_002955c8(InstallJob *, int, const char *);
extern void FUN_00295cc4(float, RangeOwner *);
extern void FUN_00295ccc(float, float, RangeOwner *);
extern void FUN_00295cdc(RangeOwner *);
extern void FUN_00295ce4(InstallJob *, int);
extern void FUN_0029675c(InstallJob *);
extern int FUN_00296cac(void);
extern int FUN_002990e0(int, long long *);
extern int FUN_002b7908(int);
extern int FUN_002b7958(int);

static void FUN_00294684(...)
{
}

/* Kilobytes that the two files of the save take. */
static inline int SaveSize(InstallJob *job)
{
  return ((job->unk10 + CLUSTER - 1) / CLUSTER + (job->unk14 + CLUSTER - 1) / CLUSTER) * CLUSTER / 1024 + SAVE_EXTRA_KB;
}

#define FAIL(job, code) \
  do { \
    (job)->unk20 = 1; \
    FUN_00295ce4(job, code); \
    FUN_00294840(job, 8); \
  } while (0)
#define MESSAGE(index) FUN_0018f1ac(FUN_0018c9f4(TEXT_BANK), TEXT_GROUP, index)

/* Per-frame step of the game-sharing install: one state after the other until the files are written. */
void FUN_002956ec(Install *self)
{
  InstallJob *job = self->job;
  switch (job->state) {
  case 0:
  case 8:
    break;
  case 1:
  case 2:
    FUN_0029675c(job);
    FUN_002954c8(job, REFILL_SIZE);
    break;
  default:
    FUN_0029675c(job);
    break;
  }
  switch (job->state) {
  case 1:
    if (FUN_001155c0(DAT_003415ac)) {
      if (FUN_001156d4(DAT_003415ac) == 0) {
        int r = FUN_00296cac();
        if (r < 0) {
          FAIL(job, r);
        } else {
          FUN_002955c8(job, 0, MESSAGE(18));
          FUN_00294840(job, 2);
        }
      } else {
        FAIL(job, ERROR_CANCELLED);
      }
    }
    break;
  case 2:
    if (job->unk10 == INSTALL_UNSET) {
      if (FUN_0011564c(DAT_003415ac))
        FAIL(job, ERROR_CANCELLED);
    } else {
      long long remain;
      int r = FUN_002990e0(0, &remain);
      FUN_00294684(DAT_002cb2dc, remain);
      FUN_00294684(DAT_002cb2c8, SaveSize(job));
      if (r == 0) {
        if (SaveSize(job) <= remain) {
          FUN_002955c8(job, 1, MESSAGE(17));
          FUN_002955b4(DAT_003415ac);
          FUN_00294840(job, 3);
        } else {
          FAIL(job, ERROR_NO_SPACE);
        }
      } else if (r == ERROR_NO_DEVICE || r == ERROR_NO_STICK) {
        FAIL(job, ERROR_NO_STICK);
      } else {
        FAIL(job, r);
      }
    }
    break;
  case 3:
    if (FUN_001155c0(DAT_003415ac)) {
      if (FUN_001156d4(DAT_003415ac) == 0) {
        FUN_002955c8(job, 4, MESSAGE(6));
        FUN_00294840(job, 4);
      } else {
        FAIL(job, ERROR_CANCELLED);
      }
    }
    break;
  case 4:
    if (FUN_002b7908(job->thread) == 0) {
      if (job->unk1c == 0)
        FUN_00294840(job, 5);
      else
        FAIL(job, job->unk1c);
    } else if (FUN_0011564c(DAT_003415ac)) {
      FUN_00295cdc(DAT_003415ac);
      job->unk20 = 1;
      while (FUN_002b7908(job->thread))
        FUN_002b7958(THREAD_POLL_US);
      if (job->unk1c == 0) {
        FUN_00296cac();
        job->unk1c = ERROR_CANCELLED;
      }
      FUN_00294840(job, 7);
    }
    break;
  case 5:
    if (job->timer-- <= 0)
      FUN_00294840(job, 6);
    break;
  case 6:
    if (FUN_002b7908(job->thread) == 0)
      FAIL(job, job->unk1c);
    break;
  case 7:
    if (FUN_002b7908(job->thread) == 0)
      FAIL(job, job->unk1c);
    break;
  case 8:
    if (FUN_001155c0(DAT_003415ac))
      job->unk331 = 1;
    break;
  }
  FUN_00295ccc(0.0f, (float)job->unk10, DAT_003415ac);
  FUN_00295cc4((float)job->unk18, DAT_003415ac);
}
