/* HSTMATCH module=hstp_trans_main.prx start=0x002ab1ec end=0x002ab9d0 symbol=FUN_002ab1ec lang=c99 helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent: port of net_stop_disconnect_0029bf68.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/net_xfer.h"
#include "hst/text_bank_lookup.h"

#define DRIVE_READY_BIT 0x20 /* drive-status bit polled until set */
#define POLL_USEC 1000000
#define SEEK_SET_ 0
#define SEEK_END_ 2

extern char DAT_002d10d4[];
extern char DAT_002d10d0[];
extern char DAT_002d10cc[];
extern char DAT_002db7f8[];
extern char DAT_002db7d4[];
extern char DAT_002db65c[];
extern char DAT_002db644[];
extern char DAT_002db62c[];
extern char DAT_003a8dc8[];
extern char DAT_003a8de8[];
extern char DAT_003a8c10[];
extern char DAT_003a8c48[];
extern char DAT_003a8c78[];
extern char DAT_003a8ca8[];
extern char DAT_002db5dc[];
extern char DAT_002db588[];
extern char DAT_002db854[];
extern char DAT_002db830[];
extern char DAT_002db7b0[];
extern char DAT_003a76d8[];
extern char DAT_003a76e8[];
extern char DAT_002db688[];
extern char DAT_002db6b0[];
extern char DAT_002db6d8[];
extern unsigned int DAT_003f4660;
extern unsigned int DAT_003f4664;
extern int DAT_003a8b9c;
extern int DAT_003ba300;
extern void *DAT_003ea8ec;
extern void *DAT_003e1e04;

/* Parameter block for the matching-session setup call (FUN_000bdd24 fills the first part). */
typedef struct SessionDesc {
  int head[4];
  int size;                /* memory pool size */
  int align;
  const char *name;
  const char *files;
} SessionDesc;

extern int FUN_002c7b48(void);
extern int FUN_002c7af0(void);
extern void FUN_002c7628(int);
extern int FUN_002c7af8(int);
extern int FUN_002c7b00(void);
extern int FUN_002c7bc8(void);
extern int FUN_002c7b18(void);
extern int FUN_002c7a60(int);
extern TextBank *FUN_001991d4(int);
extern char *FUN_0019b98c(TextBank *, int, int);
extern void FUN_0011fe78(void *, int, const char *, int, int);
extern void FUN_00108f54(void *, int);
extern void FUN_002a5b84(RefObj *);
extern void *FUN_00000bcc(int);
extern void *FUN_000bd5ec(void *);
extern void *FUN_000c3978(void *);
extern void FUN_000bdd24(void *, SessionDesc *);
extern unsigned char FUN_000bd8c0(void *, SessionDesc *);
extern int FUN_002c7568(const char *, int, int);
extern void FUN_0001b584(void);
extern void FUN_002ab9d0(XferState *);
extern void FUN_00061070(int, int);
extern void FUN_002c76f8(int);
extern long long FUN_002c7578(int, long long, int);
extern int FUN_002c7500(int, void *, int);
extern int FUN_002c7518(int);

static inline const char *TextGetSharing(TextBank *bank, int group, int index)
{
  if (bank->loaded == 0)
    return DAT_002d10d4;
  if (group < 0 || group >= bank->header->groupCount)
    return DAT_002d10d0;
  if (index < 0 || index >= bank->groups[group].count)
    return DAT_002d10cc;
  return bank->groups[group].strings[index];
}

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

#define NET_EVENT_DISCONNECTED 4 /* bit set in DAT_003f4660 once the disconnect finished */

/* Net-mode handler for XFER_START (leave the ad-hoc session, then open the bundle file and set up the transfer)
   and XFER_STOP (leave the session, return to idle). */
int FUN_002ab1ec(NetCtx *self)
{
  int r;
  XferState *x;
  void *p;
  SessionDesc desc;

  r = FUN_002c7b48();
  if (r < 0) {
    FUN_002a9808(DAT_002db7f8, r);
  } else {
    FUN_002a9808(DAT_002db7d4);
  }
  self->active = 0;
  FUN_002a9808(DAT_003a8dc8);
  DAT_003f4660 = 0;
  DAT_003f4664 = 0;
  r = FUN_002c7af0();
  if (r < 0) {
    FUN_002a9808(DAT_003a8de8, r);
  } else {
    for (;;) {
      if (DAT_003f4660 & NET_EVENT_DISCONNECTED)
        break;
      FUN_002c7628(POLL_USEC);
    }
    DAT_003f4660 &= ~NET_EVENT_DISCONNECTED;
  }
  if (DAT_003a8b9c > 0) {
    r = FUN_002c7af8(DAT_003a8b9c);
    if (r < 0) {
      FUN_002a9808(DAT_003a8c10, r);
    }
    DAT_003a8b9c = -1;
  }
  r = FUN_002c7b00();
  if (r < 0) {
    FUN_002a9808(DAT_003a8c48, r);
  }
  r = FUN_002c7bc8();
  if (r < 0) {
    FUN_002a9808(DAT_003a8c78, r);
  }
  r = FUN_002c7b18();
  if (r < 0) {
    FUN_002a9808(DAT_003a8ca8, r);
  }
  switch (self->mode) {
  case NET_MODE_XFER_START:
    x = (XferState *)self->match;
    FUN_002a9808(DAT_002db854);
    FUN_002a5b84(x->ring);
    p = FUN_00000bcc(0x288);
    if (p != 0)
      p = FUN_000bd5ec(p);
    DAT_003e1e04 = p;
    p = FUN_00000bcc(0x1c);
    if (p != 0)
      p = FUN_000c3978(p);
    x->link = p;
    x->phase = XFER_WAIT_PEER;
    x->sent = 0;
    x->canSend = 1;
    x->firstSend = 1;
    x->done = 0;
    x->failed = 0;
    x->aborted = 0;
    x->recvLen = 0;
    x->chunk = 0;
    x->spillPtr = 0;
    x->spillLeft = 0;
    x->total = XFER_TOTAL_UNKNOWN;
    x->idle = 0;
    x->error = 0;
    FUN_000bdd24(DAT_003e1e04, &desc);
    desc.size = 0xb800;
    desc.align = 0x1000;
    desc.name = DAT_003a76d8;
    desc.files = DAT_003a76e8;
    x->ready = FUN_000bd8c0(DAT_003e1e04, &desc);
    FUN_002a9808(DAT_002db830, DAT_002db7b0);
    while ((x->fd = FUN_002c7568(DAT_002db7b0, 1, 0)) < 0) {
      FUN_0001b584();
    }
    FUN_002ab9d0(x);
    FUN_0011fe78(DAT_003ea8ec, 4, FUN_0019b98c(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 2), 0, 0);
    SetState(self, NET_MODE_XFER_RUN);
    break;
  case NET_MODE_XFER_STOP:
    r = FUN_002c7a60(0x101);
    if (r < 0) {
      FUN_002a9808(DAT_002db5dc, r);
    }
    r = FUN_002c7a60(0x100);
    if (r < 0) {
      FUN_002a9808(DAT_002db588, r);
    }
    FUN_0011fe78(DAT_003ea8ec, 2, TextGetSharing(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 8), 0, 0);
    SetState(self, NET_MODE_IDLE);
    break;
  default:
    FUN_00108f54(DAT_003ea8ec, 1);
    break;
  }
  return 0;
}
