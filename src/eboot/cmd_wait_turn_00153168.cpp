/* HSTMATCH module=EBOOT.BIN start=0x00153168 end=0x001532e4 symbol=FUN_00153168 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_wait_turn_0015f360.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyWaitTurnCmd {
  void *vt;
  int id;
  int wait;
  int timeout;
};

extern "C" {
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;

LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
float fabsf(float);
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

extern "C" bool FUN_00153168(LobbyWaitTurnCmd *self, LobbyCtx *ctx)
{
  if (self->wait > 0) {
    self->wait--;
    return false;
  }
  if (--self->timeout <= 0) {
    return true;
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  if (obj != 0) {
    bool ok = (obj->v11() == 2);
    if (!ok) {
      ok = (obj->v11() == 3);
    }
    if (ok) {
      LobbyPlayer *p = static_cast<LobbyPlayer *>(obj);
      return fabsf(p->unk1e4 - p->unk1e8) < 0.001f;
    }
  }
  return true;
}
