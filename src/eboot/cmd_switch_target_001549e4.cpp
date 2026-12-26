/* HSTMATCH module=EBOOT.BIN start=0x001549e4 end=0x00154b44 symbol=FUN_001549e4 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_switch_target_00160d9c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbySwitchTargetCmd {
  void *vt;
  int unk4;
  int mode;
  int id;
  int arg1;
  float val;
  int arg2;
  int arg3;
};

extern "C" {
void FUN_0014fd94(const char *, ...);
extern unsigned char DAT_003402f0;
extern char DAT_002dc978[];
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;

void FUN_0014d044(LobbyCtx *ctx);

LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
void FUN_00287b30(LobbyObj *obj, int arg1, int id, float val, int arg2);
void FUN_00287c60(LobbyObj *obj, int arg1, int arg3, float val, int arg2);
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

extern "C" int FUN_001549e4(LobbySwitchTargetCmd *self, LobbyCtx *ctx)
{
  if (DAT_003402f0 != 0) {
    FUN_0014d044(ctx);
    FUN_0014fd94(DAT_002dc978, self->mode, self->id, self->arg3, self->arg1, self->arg2,
                 (double)self->val);
  }
  switch (self->mode) {
  case 0:
    FUN_00287b30(ctx->obj, self->arg1, self->id, self->val, self->arg2);
    break;
  case 1:
    FUN_00287c60(FindLobbyObj(self->id, ctx->obj), self->arg1, self->arg3, self->val, self->arg2);
    break;
  }
  return 0;
}
