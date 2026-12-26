/* HSTMATCH module=EBOOT.BIN start=0x00153b98 end=0x00153e0c symbol=FUN_00153b98 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_action_0015fe00.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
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
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern unsigned char DAT_003402f0;
extern void *DAT_003083cc;
extern void *DAT_0030899c;
extern char DAT_002dc440[];
extern char DAT_002dc624[];
extern char DAT_002dc654[];
extern char DAT_002dc804[];
extern char DAT_002dc810[];
void FUN_0014fd94(const char *, ...);
void FUN_0014d044(LobbyCtx *);
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
void FUN_00287ff0(LobbyObj *, int, int, int, LobbyObj *, unsigned char);
void *FUN_00000bcc(unsigned int);
}

static inline LobbyObj *FindLobbyObj(int id, LobbyObj *obj)
{
  if (id == -1) {
    return DAT_0034a118;
  }
  if (id < 0) {
    return obj;
  }
  if (id < 100) {
    return DAT_0034a114->objs[id];
  }
  if (id < 1000) {
    return FUN_001c6f70(DAT_0034a114, id, 0);
  }
  return FUN_001c70c0(DAT_0034a114);
}

extern "C" LobbyWaitTask *FUN_00153b98(LobbyActionCmd *self, float dt, LobbyCtx *ctx)
{
  if (DAT_003402f0 != 0) {
    FUN_0014d044(ctx);
    FUN_0014fd94(DAT_002dc810, self->id, self->arg0c,
                 self->wait ? DAT_002dc654 : DAT_002dc440,
                 (double)self->speed,
                 self->loop ? DAT_002dc624 : DAT_002dc440,
                 self->flag1a ? DAT_002dc804 : DAT_002dc440);
  }
  LobbyObj *orig = ctx->obj;
  LobbyObj *obj = FindLobbyObj(self->id, orig);
  if (obj == 0) {
    return 0;
  }
  FUN_00287ff0(obj, self->arg0c, self->arg10, 0, orig, self->flag1a);
  obj->unk40 = -1;
  obj->v14(self->speed);
  if (self->wait != 0) {
    void *mem = FUN_00000bcc(sizeof(LobbyActionWaitRaw));
    LobbyActionWaitRaw *raw = (LobbyActionWaitRaw *)mem;
    if (mem != 0) {
      int c = self->arg10;
      int b = self->arg0c;
      int a = self->id;
      raw->vt = &DAT_003083cc;
      raw->vt = &DAT_0030899c;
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
