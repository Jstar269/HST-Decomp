/* HSTMATCH module=EBOOT.BIN start=0x0029d72c end=0x0029dfdc symbol=FUN_0029d72c lang=c99 helpers=FUN_0029a584@0x0029a584-0x0029a5b0 */
/* Reconstruction by an AI agent from the disassembly (SetState copied from src/eboot/bundle_read_0029ade8.c); exact match verified; names and types await human review. The empty log stub FUN_0029a584 is a same-file static placed by helpers=. Matching idiom: the inlined SetState switches on the just-stored member (self->state). */
#include "hst/net_xfer.h"

#define DRIVE_READY_BIT 0x20 /* drive-status bit polled until set */
#define POLL_USEC 1000000
#define SEEK_SET_ 0
#define SEEK_END_ 2

extern char DAT_002cb68c[];
extern char DAT_002cb6a4[];
extern char DAT_002cb6dc[];
extern char DAT_002cb714[];
extern int DAT_00311000;

extern char DAT_002cb7bc[];
extern char DAT_002cb784[];
extern char DAT_002ffcc0[];
extern int FUN_0029a660(void);
extern int FUN_0010a408(void *, int);
extern int FUN_0010a6f8(void *, int, void *);

extern int FUN_002b7790(const char *, int, int);
extern void FUN_0001b880(void);
extern void FUN_00060224(int, int);
extern void FUN_002b7958(int);
extern long long FUN_002b77a0(int, long long, int);
extern int FUN_002b7720(int, void *, int);
extern int FUN_002b7738(int);
extern unsigned int FUN_002b7cf8(void);

static void FUN_0029a584(...)
{
}

/* Sets the net mode; in NET_MODE_BUNDLE_READ it reads the bundle file into ctx->bundle. */
static inline void SetState(NetCtx *self, int mode)
{
  int fd;
  int n;

  self->mode = mode;
  switch (self->mode) {
  case NET_MODE_IDLE:
    return;
  case NET_MODE_BUNDLE_RESET:
    self->count = 0;
    return;
  case NET_MODE_BUNDLE_READ:
    FUN_00060224(DAT_00311000, 1);
    FUN_0001b880();
    FUN_0029a584(DAT_002cb714, DAT_002cb6dc);
    while ((fd = FUN_002b7790(DAT_002cb6a4, 1, 0)) < 0) {
      FUN_0001b880();
    }
    self->bundleSize = (int)FUN_002b77a0(fd, 0LL, SEEK_END_);
    while (self->bundleSize < 0) {
      FUN_0001b880();
      self->bundleSize = (int)FUN_002b77a0(fd, 0LL, SEEK_END_);
    }
    while (FUN_002b77a0(fd, 0LL, SEEK_SET_) < 0) {
      FUN_0001b880();
    }
    for (;;) {
      while ((FUN_002b7cf8() & DRIVE_READY_BIT) == 0) {
        FUN_0029a584(DAT_002cb68c);
        FUN_002b7958(POLL_USEC);
      }
      n = self->bundleSize;
      if (FUN_002b7720(fd, self->bundle, n) == n)
        break;
      FUN_002b7958(POLL_USEC);
    }
    n = FUN_002b7738(fd);
    while (n < 0) {
      FUN_002b7958(POLL_USEC);
      n = FUN_002b7738(fd);
    }
    FUN_00060224(DAT_00311000, 0);
    return;
  }
}

/* Net-mode handler that brings the ad-hoc services up: a failed setup opens the system message dialog, then the
   network configuration dialog starts; each outcome picks the next net mode. */
int FUN_0029d72c(NetCtx *self)
{
  int r;

  r = FUN_0029a660();
  if (r < 0) {
    r = FUN_0010a408(self->buf10, r);
    if (r < 0) {
      FUN_0029a584(DAT_002cb7bc, r);
      SetState(self, 9);
    } else {
      SetState(self, 10);
    }
  }
  r = FUN_0010a6f8(self->buf14, 2, DAT_002ffcc0);
  if (r < 0) {
    FUN_0029a584(DAT_002cb784, r);
    SetState(self, NET_MODE_BUNDLE_READ);
  } else {
    SetState(self, 5);
    self->active = 1;
  }
  return r;
}
