/* HSTMATCH module=hstp_trans_main.prx start=0x002aa3b8 end=0x002aabf0 symbol=FUN_002aa3b8 lang=c++ helpers=FUN_002a9808@0x002a9808-0x002a9834 */
/* Reconstruction by an AI agent: port of file_transfer_update_0029b148.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_002db65c[], DAT_002db644[], DAT_002db62c[];

#include "hst/net_xfer.h"
#include "hst/text_bank_lookup.h"

extern "C" char DAT_002d10d4[], DAT_002d10d0[], DAT_002d10cc[];
static inline const char *SharingTextGet(TextBank *bank, int group, int index)
{
  if (bank->loaded == 0)
    return DAT_002d10d4;
  if (group < 0 || group >= bank->header->groupCount)
    return DAT_002d10d0;
  if (index < 0 || index >= bank->groups[group].count)
    return DAT_002d10cc;
  return bank->groups[group].strings[index];
}



#define POLL_USEC 1000000
#define SEEK_SET_ 0
#define SEEK_END_ 2
#define IDLE_FRAMES_TO_FINISH 120 /* idle frames after the last chunk before the send counts as done */
#define ERR_MASK_LINK_STATE 0x8000

extern "C" {
extern char DAT_002db8dc[];
extern char DAT_002db8e8[];
extern char DAT_002db86c[];
extern char DAT_002db880[];
extern char DAT_002db8a4[];
extern char DAT_002db688[];
extern char DAT_002db6b0[];
extern char DAT_002db6d8[];
extern char DAT_003eaad8[];
extern int DAT_003ba300;
extern void *DAT_003ea8ec;
}

struct RefObj {
  virtual void Release(int);
  virtual void Slot0();
};

extern "C" RefObj *DAT_003e1e04;

struct MacAddr {
  char addr[6];
  MacAddr() {}
};

extern "C" {
static void FUN_002a9808(...)
{
}
int FUN_002aaf9c(RefObj *);
MacAddr *FUN_002aaf94(RefObj *);
void FUN_000bde80(RefObj *);
int FUN_000c3a2c(RefObj *, unsigned char, int, const MacAddr *, const MacAddr *);
void FUN_002aad30(XferState *);
void FUN_002aac08(XferState *);
int FUN_000c3d68(RefObj *);
unsigned int FUN_000c3d50(RefObj *);
void FUN_000c3d90(RefObj *);
void FUN_000be5d8(RefObj *);
int FUN_002aabfc(void);
int FUN_002aabf0(void);
int FUN_0001eb98(void);
void FUN_0001eb84(void);
void FUN_0001e7ac(void);
int FUN_00120568(void *);
void FUN_001bfc3c(void *, int);
TextBank *FUN_001991d4(int);
void FUN_0011fe78(void *, int, const char *, int, int);
void FUN_002ad284(void);
void FUN_002c7700(int, int);
int FUN_002c7b48(void);
void FUN_000bdad0(RefObj *);
void FUN_00061070(int, int);
void FUN_0001b584(void);
void FUN_002c76f8(int);
int FUN_002c7568(const char *, int, int);
long long FUN_002c7578(int, long long, int);
int FUN_002c7500(int, void *, int);
int FUN_002c7518(int);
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

/* True while the transfer is still draining (not done, and the link has been idle for at least a frame). */
static inline int IsSending(const XferState *x)
{
  int r = (x->done != 0) ^ 1;
  if (r)
    r = x->idle > 0;
  return r;
}

/* Leaves the session and releases the link and the matching object; same sequence as the match teardown. */
static inline void XferClose(XferState *x)
{
  RefObj *p;
  int r;

  FUN_002c7700(0, 0x26);
  if (x->link != 0) {
    FUN_000c3d90(x->link);
  }
  p = x->link;
  if (p != 0) {
    if (p != 0) {
      p->Release(1);
    }
    x->link = 0;
  }
  r = x->fd;
  if (r >= 0) {
    FUN_002c7518(r);
    x->fd = -1;
  }
  if (x->ready != 0) {
    x->ready = 0;
    r = FUN_002c7b48();
    if (r < 0) {
      FUN_002a9808(DAT_002db8a4, r);
    } else {
      FUN_002a9808(DAT_002db880);
    }
    FUN_000bdad0(DAT_003e1e04);
  }
  if (DAT_003e1e04 != 0) {
    if (DAT_003e1e04 != 0) {
      DAT_003e1e04->Release(1);
    }
    DAT_003e1e04 = 0;
  }
  FUN_002a9808(DAT_002db86c);
}

/* Per-frame update of the file send (NET_MODE_XFER_RUN): connect, pump data, then report the outcome. */
extern "C" void FUN_002aa3b8(NetCtx *self)
{
  XferState *x;
  bool show;
  const char *msg;
  int locked;

  x = (XferState *)self->match;
  if (x == 0)
    return;
  switch (x->phase) {
  case XFER_WAIT_PEER:
    switch (FUN_002aaf9c(DAT_003e1e04)) {
    case 0:
      FUN_000bde80(DAT_003e1e04);
      break;
    case 2: {
      x->phase = XFER_SENDING;
      MacAddr mac = *FUN_002aaf94(DAT_003e1e04);
      FUN_000c3a2c(x->link, 1, 1, &mac, 0);
      break;
    }
    case 3:
      FUN_002a9808(DAT_002db8e8);
      break;
    }
    break;
  case XFER_SENDING:
    FUN_002aad30(x);
    FUN_002aac08(x);
    if (x->sent >= x->total && FUN_000c3d68(x->link) <= 0 && ++x->idle > IDLE_FRAMES_TO_FINISH) {
      FUN_002a9808(DAT_002db8dc);
      x->phase = XFER_FINISHED;
      x->done = 1;
    }
    break;
  }
  if ((FUN_000c3d50(x->link) & ERR_MASK_LINK_STATE) == ERR_MASK_LINK_STATE) {
    x->failed = 1;
    FUN_000c3d90(x->link);
  }
  FUN_000be5d8(DAT_003e1e04);
  if (FUN_002aabfc() == 0) {
    x->failed = 1;
    x->error = FUN_002aabf0();
    FUN_000c3d90(x->link);
  }
  show = false;
  msg = 0;
  locked = (unsigned char)FUN_0001eb98();
  if (locked) {
    FUN_0001eb84();
  }
  x = (XferState *)self->match;
  if (!IsSending(x)) {
    if (x->failed) {
      self->unk28 = XFER_RESULT_FAILED; /* transfer result code */
      show = true;
      switch (((XferState *)self->match)->error) {
      case (int)0x80410b03:
        msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 20);
        break;
      case (int)0x80410b0f:
        msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 21);
        break;
      default:
        msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 19);
        break;
      }
    } else if (x->aborted) {
      self->unk28 = XFER_RESULT_FAILED;
      show = true;
      msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 26);
    } else if (x->done) {
      self->unk28 = XFER_RESULT_OK;
      show = true;
      msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 3);
    } else if (FUN_00120568(DAT_003ea8ec)) {
      FUN_001bfc3c(DAT_003eaad8, 4);
      self->unk28 = XFER_RESULT_FAILED;
      show = true;
      msg = SharingTextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 8);
    }
  }
  if (locked) {
    FUN_0001e7ac();
  }
  if (show) {
    SetState(self, 1); /* mode 1 has no handler in the dispatcher */
    XferClose((XferState *)self->match);
    FUN_0011fe78(DAT_003ea8ec, 2, msg, 0, 0);
    FUN_002ad284();
  }
}
