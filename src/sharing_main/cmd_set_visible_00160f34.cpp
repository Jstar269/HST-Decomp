/* HSTMATCH module=hstp_trans_main.prx start=0x00160f34 end=0x00161084 symbol=FUN_00160f34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyVisibleCmd {
  void *vt;
  int unk4;
  int id;
  unsigned char flag;
};

extern "C" {
extern unsigned char DAT_003e9630;
extern char DAT_00383e9c[];
extern char DAT_00383de8[];
extern char DAT_00383dec[];
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
void FUN_00158b2c(LobbyCtx *ctx);
void FUN_0015bb68(const char *fmt, ...);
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

extern "C" int FUN_00160f34(LobbyVisibleCmd *self, LobbyCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383e9c, self->id, self->flag ? DAT_00383de8 : DAT_00383dec);
  }
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  if (obj != 0) {
    obj->unk57 = self->flag;
  }
  return 0;
}
