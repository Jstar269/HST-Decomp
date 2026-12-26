/* HSTMATCH module=EBOOT.BIN start=0x00151f24 end=0x0015216c symbol=FUN_00151f24 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_move_0015e004.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyMoveCmd {
  void *vt;
  int pad04;
  int id;             /* +0x08 */
  int arg0c;          /* +0x0c */
  int arg10;          /* +0x10 */
  int arg14;          /* +0x14 */
  float speed;        /* +0x18 */
  unsigned char wait; /* +0x1c */
  unsigned char loop; /* +0x1d */
};

struct LobbyMoveWaitRaw {
  void *vt;
  int id;
  int arg14;
};

extern "C" {
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern unsigned char DAT_003402f0;
extern void *DAT_003083cc;
extern void *DAT_00308c3c;

extern char DAT_002dc440[];
extern char DAT_002dc624[];
extern char DAT_002dc628[];
extern char DAT_002dc654[];
void FUN_0014fd94(const char *, ...);
void FUN_0014d044(LobbyCtx *);
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
void FUN_00287de4(LobbyObj *, int, int, int);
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
    LobbyMgr *mgr = DAT_0034a114;

    return mgr->objs[id];
  }
  if (id < 1000) {
    return FUN_001c6f70(DAT_0034a114, id, 0);
  }
  return FUN_001c70c0(DAT_0034a114);
}

extern "C" LobbyWaitTask *FUN_00151f24(LobbyMoveCmd *self, float dt, LobbyCtx *ctx)
{
  if (DAT_003402f0 != 0) {
    FUN_0014d044(ctx);
    FUN_0014fd94(DAT_002dc628, self->id, self->arg0c, self->arg10,
                 self->wait ? DAT_002dc654 : DAT_002dc440,
                 (double)self->speed,
                 self->loop ? DAT_002dc624 : DAT_002dc440);
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  if (obj == 0) {
    return 0;
  }
  obj->v14(self->speed);
  obj->v15(self->loop);
  FUN_00287de4(obj, self->arg0c, self->arg10, self->arg14);
  if (self->wait != 0) {
    void *mem = FUN_00000bcc(sizeof(LobbyMoveWaitRaw));
    LobbyMoveWaitRaw *raw = (LobbyMoveWaitRaw *)mem;
    if (mem != 0) {
      int b = self->arg14;
      int a = self->id;
      raw->vt = &DAT_003083cc;
      raw->vt = &DAT_00308c3c;
      raw->id = a;
      raw->arg14 = b;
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
