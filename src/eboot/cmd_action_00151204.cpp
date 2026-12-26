/* HSTMATCH module=EBOOT.BIN start=0x00151204 end=0x00151480 symbol=FUN_00151204 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_action_00153b98.cpp from the same module, checked against the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern unsigned char DAT_003402f0;
extern void *DAT_003083cc;
extern void *DAT_00308da0;
extern char DAT_002dc440[];
extern char DAT_002dc4a8[];
extern char DAT_002dc4b4[];
extern char DAT_002dc4c0[];
extern char DAT_002dc4c8[];
extern char DAT_002dc500[];
void FUN_0014fd94(const char *, ...);
void FUN_0014d044(LobbyCtx *);
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
void FUN_002874c4(LobbyObj *, int, int, unsigned char, unsigned char, int);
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

extern "C" LobbyWaitTask *FUN_00151204(LobbyActionCmd *self, float dt, LobbyCtx *ctx)
{
  if (DAT_003402f0 != 0) {
    FUN_0014d044(ctx);
    FUN_0014fd94(DAT_002dc4c8, self->id, self->action, self->delay, self->loop,
                 self->keep ? DAT_002dc500 : DAT_002dc440,
                 self->wait ? DAT_002dc4c0 : DAT_002dc440,
                 self->blend ? DAT_002dc4a8 : DAT_002dc4b4);
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  if (obj != 0) {
    bool ok = (obj->v11() == 2);
    if (!ok) {
      ok = (obj->v11() == 3);
    }
    if (ok) {
      FUN_002874c4(obj, self->action, self->loop, self->keep, self->blend, self->delay);
    }
  }
  if (self->wait != 0) {
    void *mem = FUN_00000bcc(sizeof(LobbyActionWaitRaw));
    LobbyActionWaitRaw *raw = (LobbyActionWaitRaw *)mem;
    if (mem != 0) {
      int frames = self->delay + 1;
      int action = self->action;
      int id = self->id;
      raw->vt = &DAT_003083cc;
      raw->vt = &DAT_00308da0;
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
