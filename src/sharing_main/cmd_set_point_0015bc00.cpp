/* HSTMATCH module=hstp_trans_main.prx start=0x0015bc00 end=0x0015bdf8 symbol=FUN_0015bc00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct LobbySetPointCmd {
  void *vt;
  int pad04;
  int id;       /* +0x08 */
  int point_id; /* +0x0c */
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern unsigned char DAT_003e9630;
extern Float4 DAT_002cc290;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
extern char DAT_0038385c[];
void FUN_0015bb68(const char *, ...);
void FUN_00158b2c(LobbyCtx *);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
int FUN_001d94ec(LobbyMgr *m, int point_id, Float4 *pos, Float4 *rot);
Float4 FUN_00022440(const Float4 *a, const Float4 *b);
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

extern "C" void *FUN_0015bc00(LobbySetPointCmd *self, LobbyCtx *ctx)
{
  LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
  Float4 pos;
  Float4 rot;

  if (!FUN_001d94ec(DAT_003f344c, self->point_id, &pos, &rot)) {
    Float4 up;
    pos = DAT_002cc290;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    up.w = 0.0f;
    rot = FUN_00022440(&DAT_002cc290, &up);
  }
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_0038385c, self->id);
  }
  if (obj != 0) {
    obj->v5(&pos);
    obj->v7(&rot);
  }
  return 0;
}
