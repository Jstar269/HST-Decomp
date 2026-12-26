/* HSTMATCH module=hstp_trans_main.prx start=0x001613c0 end=0x00161510 symbol=FUN_001613c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbyFloatArgCmd {
  void *vt;
  int unk4;
  int id;
  float val;
  int arg1;
  int sub;
};

extern "C" {
extern unsigned char DAT_003e9630;
extern char DAT_00383f20[];
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
void FUN_00158b2c(LobbyCtx *ctx);
void FUN_0015bb68(const char *fmt, ...);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int sub);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
void FUN_00299ba4(LobbyObj *obj, float val, int arg1);
}

static inline LobbyObj *FindLobbyObjSub(int id, int sub, LobbyObj *obj)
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
    return FUN_001d5398(DAT_003f344c, id, sub);
  }
  return FUN_001d54e8(DAT_003f344c);
}

extern "C" int FUN_001613c0(LobbyFloatArgCmd *self, LobbyCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383f20, self->id, self->sub, (double)self->val, self->arg1);
  }
  LobbyObj *obj = FindLobbyObjSub(self->id, self->sub, ctx->obj);
  if (obj != 0) {
    FUN_00299ba4(obj, self->val, self->arg1);
  }
  return 0;
}
