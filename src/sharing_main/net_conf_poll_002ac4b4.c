/* HSTMATCH module=hstp_trans_main.prx start=0x002ac4b4 end=0x002ac900 symbol=FUN_002ac4b4 lang=c99 helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent from the disassembly (SetState as in net_setup_dialogs_002ac900.c); exact match verified; names and types await human review. The empty log stub FUN_002a9808 is a same-file static placed by helpers=. Matching idiom: the inlined SetState switches on the just-stored member (self->state). */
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


extern int FUN_002c7568(const char *, int, int);
extern void FUN_0001b584(void);
extern void FUN_00061070(int, int);
extern void FUN_002c76f8(int);
extern long long FUN_002c7578(int, long long, int);
extern int FUN_002c7500(int, void *, int);
extern int FUN_002c7518(int);
extern int FUN_0011058c(void *, int *);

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

/* Net-mode handler that polls the network configuration dialog: mode 6 once it is connected, stop on an error. */
int FUN_002ac4b4(NetCtx *self)
{
  int result = 0;
  int r = FUN_0011058c(self->buf14, &result);

  if (result > 0) {
    SetState(self, 6);
  } else if (r < 0 || result < 0) {
    SetState(self, NET_MODE_XFER_STOP);
  }
  return r;
}
