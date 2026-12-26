/* HSTMATCH module=hstp_trans_main.prx start=0x0015fe00 end=0x001600ac symbol=FUN_0015fe00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyActionCmd {
  void *vt;
  int pad04;
  int id;               /* +0x08 */
  int arg0c;            /* +0x0c */
  int arg10;            /* +0x10 */
  float speed;          /* +0x14 */
  unsigned char wait;   /* +0x18 */
  unsigned char loop;   /* +0x19 */
  unsigned char flag1a; /* +0x1a */
};

struct LobbyActionWaitRaw {
  void *vt;
  int id;
  int arg0c;
  int arg10;
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern unsigned char DAT_003e9630;
extern void *DAT_003b1698;
extern void *DAT_003b1c68;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
extern char DAT_00383928[];
extern char DAT_00383b0c[];
extern char DAT_00383b3c[];
extern char DAT_00383cec[];
extern char DAT_00383cf8[];
void FUN_0015bb68(const char *, ...);
void FUN_00158b2c(LobbyCtx *);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
void FUN_00299724(LobbyObj *, int, int, int, LobbyObj *, unsigned char);
void *FUN_00000bcc(unsigned int);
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
    LobbyMgr *mgr = DAT_003f344c;
    if ((unsigned int)id >= mgr->count) {
      FUN_0015bb68(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94);
      for (;;) {
      }
    }
    return mgr->objs[id];
  }
  if (id < 1000) {
    return FUN_001d5398(DAT_003f344c, id, 0);
  }
  return FUN_001d54e8(DAT_003f344c);
}

extern "C" LobbyWaitTask *FUN_0015fe00(LobbyActionCmd *self, float dt, LobbyCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383cf8, self->id, self->arg0c,
                 self->wait ? DAT_00383b3c : DAT_00383928,
                 (double)self->speed,
                 self->loop ? DAT_00383b0c : DAT_00383928,
                 self->flag1a ? DAT_00383cec : DAT_00383928);
  }
  LobbyObj *orig = ctx->obj;
  LobbyObj *obj = FindLobbyObj(self->id, orig);
  if (obj == 0) {
    return 0;
  }
  FUN_00299724(obj, self->arg0c, self->arg10, 0, orig, self->flag1a);
  obj->unk40 = -1;
  obj->v14(self->speed);
  if (self->wait != 0) {
    void *mem = FUN_00000bcc(sizeof(LobbyActionWaitRaw));
    LobbyActionWaitRaw *raw = (LobbyActionWaitRaw *)mem;
    if (mem != 0) {
      int c = self->arg10;
      int b = self->arg0c;
      int a = self->id;
      raw->vt = &DAT_003b1698;
      raw->vt = &DAT_003b1c68;
      raw->id = a;
      raw->arg0c = b;
      raw->arg10 = c;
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
