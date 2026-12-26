/* HSTMATCH module=hstp_trans_main.prx start=0x0015d23c end=0x0015d4f0 symbol=FUN_0015d23c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyActionCmd {
  void *vt;
  int pad04;
  int id;               /* +0x08 */
  int action;           /* +0x0c */
  int delay;            /* +0x10 */
  int loop;             /* +0x14 */
  unsigned char keep;   /* +0x18 */
  unsigned char wait;   /* +0x19 */
  unsigned char blend;  /* +0x1a */
};

struct LobbyActionWaitRaw {
  void *vt;
  int id;
  int action;
  int frames;
};

extern "C" {
extern const char DAT_002d20e8[];
extern const char DAT_002d20d0[];
extern const char DAT_002d20b8[];
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern unsigned char DAT_003e9630;
extern void *DAT_003b1698;
extern void *DAT_003b206c;
extern char DAT_00383928[];
extern char DAT_00383990[];
extern char DAT_0038399c[];
extern char DAT_003839a8[];
extern char DAT_003839b0[];
extern char DAT_003839e8[];
void FUN_0015bb68(const char *, ...);
void FUN_00158b2c(LobbyCtx *);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
void FUN_00298bc0(LobbyObj *, int, int, unsigned char, unsigned char, int);
void *FUN_00000bcc(unsigned int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0015bb68(DAT_002d20e8, txt, DAT_002d20b8, line); for (;;) {} } } while (0)

static inline LobbyObj *GetNpc(LobbyMgr *m, unsigned index)
{
  HST_ASSERT(index < m->count, DAT_002d20d0, 94);
  return m->objs[index];
}

static inline LobbyObj *FindLobbyObj(int id, LobbyObj *obj)
{
  if (id == -1) {
    return DAT_003f3450;
  }
  if (id < 0) {
    return obj;
  }
  if (id < 100) {
    return GetNpc(DAT_003f344c, id);
  }
  if (id < 1000) {
    return FUN_001d5398(DAT_003f344c, id, 0);
  }
  return FUN_001d54e8(DAT_003f344c);
}

extern "C" LobbyWaitTask *FUN_0015d23c(LobbyActionCmd *self, float dt, LobbyCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_003839b0, self->id, self->action, self->delay, self->loop,
                 self->keep ? DAT_003839e8 : DAT_00383928,
                 self->wait ? DAT_003839a8 : DAT_00383928,
                 self->blend ? DAT_00383990 : DAT_0038399c);
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  if (obj != 0) {
    bool ok = (obj->v11() == 2);
    if (!ok) {
      ok = (obj->v11() == 3);
    }
    if (ok) {
      FUN_00298bc0(obj, self->action, self->loop, self->keep, self->blend, self->delay);
    }
  }
  if (self->wait != 0) {
    void *mem = FUN_00000bcc(sizeof(LobbyActionWaitRaw));
    LobbyActionWaitRaw *raw = (LobbyActionWaitRaw *)mem;
    if (mem != 0) {
      int frames = self->delay + 1;
      int action = self->action;
      int id = self->id;
      raw->vt = &DAT_003b1698;
      raw->vt = &DAT_003b206c;
      raw->id = id;
      raw->action = action;
      raw->frames = frames;
    }
    LobbyWaitTask *task = (LobbyWaitTask *)raw;
    if (task->step(dt, ctx) != 0) {
      if (task != 0) {
        delete task;
      }
      return 0;
    }
    return task;
  }
  return 0;
}
