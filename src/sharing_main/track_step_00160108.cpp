/* HSTMATCH module=hstp_trans_main.prx start=0x00160108 end=0x0016022c symbol=FUN_00160108 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyStepCmd2 {
  void *vt;
  int id;
  int unk8;
  int wait;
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

extern "C" int FUN_00160108(LobbyStepCmd2 *self, LobbyCtx *ctx)
{
  if (self->wait > 0) {
    self->wait--;
    return 0;
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  return obj ? obj->v13() : 1;
}
