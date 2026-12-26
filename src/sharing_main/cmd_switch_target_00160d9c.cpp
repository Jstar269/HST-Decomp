/* HSTMATCH module=hstp_trans_main.prx start=0x00160d9c end=0x00160f34 symbol=FUN_00160d9c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003e9630;
extern char DAT_00383e60[];
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
void FUN_00158b2c(LobbyCtx *ctx);
void FUN_0015bb68(const char *fmt, ...);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
void FUN_00299264(LobbyObj *obj, int arg1, int id, float val, int arg2);
void FUN_00299394(LobbyObj *obj, int arg1, int arg3, float val, int arg2);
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

extern "C" int FUN_00160d9c(LobbySwitchTargetCmd *self, LobbyCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383e60, self->mode, self->id, self->arg3, self->arg1, self->arg2,
                 (double)self->val);
  }
  switch (self->mode) {
  case 0:
    FUN_00299264(ctx->obj, self->arg1, self->id, self->val, self->arg2);
    break;
  case 1:
    FUN_00299394(FindLobbyObj(self->id, ctx->obj), self->arg1, self->arg3, self->val, self->arg2);
    break;
  }
  return 0;
}
