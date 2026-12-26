/* HSTMATCH module=hstp_trans_main.prx start=0x002ac900 end=0x002ad158 symbol=FUN_002ac900 lang=c99 helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent: port of net_setup_dialogs_0029d72c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/net_xfer.h"

#define POLL_USEC 1000000
#define SEEK_SET_ 0
#define SEEK_END_ 2

extern char DAT_002db65c[];
extern char DAT_002db644[];
extern char DAT_002db62c[];
extern char DAT_002db688[];
extern char DAT_002db6b0[];
extern char DAT_002db6d8[];
extern int DAT_003ba300;

extern char DAT_002db780[];
extern char DAT_002db748[];
extern char DAT_003a8b94[];
extern int FUN_002a98e4(void);
extern int FUN_001101c8(void *, int);
extern int FUN_001104b8(void *, int, void *);

extern int FUN_002c7568(const char *, int, int);
extern void FUN_0001b584(void);
extern void FUN_00061070(int, int);
extern void FUN_002c76f8(int);
extern long long FUN_002c7578(int, long long, int);
extern int FUN_002c7500(int, void *, int);
extern int FUN_002c7518(int);

static void FUN_002a9808(...)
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
    FUN_00061070(DAT_003ba300, 1);
    FUN_0001b584();
    FUN_002a9808(DAT_002db6d8, DAT_002db6b0);
    while ((fd = FUN_002c7568(DAT_002db688, 1, 0)) < 0) {
      FUN_0001b584();
    }
    self->bundleSize = (int)FUN_002c7578(fd, 0LL, SEEK_END_);
    while (self->bundleSize < 0) {
      FUN_0001b584();
      self->bundleSize = (int)FUN_002c7578(fd, 0LL, SEEK_END_);
    }
    while (FUN_002c7578(fd, 0LL, SEEK_SET_) < 0) {
      FUN_0001b584();
    }
    for (;;) {
      n = self->bundleSize;
      if (FUN_002c7500(fd, self->bundle, n) == n)
        break;
      FUN_002c76f8(POLL_USEC);
    }
    n = FUN_002c7518(fd);
    while (n < 0) {
      FUN_002c76f8(POLL_USEC);
      n = FUN_002c7518(fd);
    }
    if (self->bundleSize <= 0) {
      FUN_002a9808(DAT_002db65c, DAT_002db644, DAT_002db62c, 950);
      for (;;) {}
    }
    FUN_00061070(DAT_003ba300, 0);
    return;
  }
}

/* Net-mode handler that brings the ad-hoc services up: a failed setup opens the system message dialog, then the
   network configuration dialog starts; each outcome picks the next net mode. */
int FUN_002ac900(NetCtx *self)
{
  int r;

  r = FUN_002a98e4();
  if (r < 0) {
    r = FUN_001101c8(self->buf10, r);
    if (r < 0) {
      FUN_002a9808(DAT_002db780, r);
      SetState(self, 9);
    } else {
      SetState(self, 10);
    }
  }
  r = FUN_001104b8(self->buf14, 2, DAT_003a8b94);
  if (r < 0) {
    FUN_002a9808(DAT_002db748, r);
    SetState(self, NET_MODE_BUNDLE_READ);
  } else {
    SetState(self, 5);
    self->active = 1;
  }
  return r;
}
