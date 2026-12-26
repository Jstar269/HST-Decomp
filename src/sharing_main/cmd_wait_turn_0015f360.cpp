/* HSTMATCH module=hstp_trans_main.prx start=0x0015f360 end=0x0015f514 symbol=FUN_0015f360 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyWaitTurnCmd {
  void *vt;
  int id;
  int wait;
  int timeout;
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
void FUN_0015bb68(const char *, const char *, const char *, int);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
float fabsf(float);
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

extern "C" bool FUN_0015f360(LobbyWaitTurnCmd *self, LobbyCtx *ctx)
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
