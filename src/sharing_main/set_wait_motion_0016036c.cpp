/* HSTMATCH module=hstp_trans_main.prx start=0x0016036c end=0x001604f8 symbol=FUN_0016036c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct WaitMotionCmd {
    void *vt;
    int pad04;
    int id;
    int motion;
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern unsigned char DAT_003e9630;
extern char DAT_00383d38[];
extern const char DAT_002d20e8[];
extern const char DAT_002d20d0[];
extern const char DAT_002d20b8[];
void FUN_0015bb68(const char *, ...);
void FUN_00158b2c(LobbyCtx *);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0015bb68(DAT_002d20e8, txt, DAT_002d20b8, line); for (;;) {} } } while (0)

static inline LobbyObj *GetNpc(LobbyMgr *m, unsigned index)
{
    HST_ASSERT(index < m->count, DAT_002d20d0, 94);
    return m->objs[index];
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
        return GetNpc(DAT_003f344c, id);
    }
    if (id < 1000) {
        return FUN_001d5398(DAT_003f344c, id, 0);
    }
    return FUN_001d54e8(DAT_003f344c);
}

static inline bool IsPlayer(LobbyObj *obj)
{
    bool ok = (obj->v11() == 2);
    if (!ok) {
        ok = (obj->v11() == 3);
    }
    return ok;
}

extern "C" int FUN_0016036c(WaitMotionCmd *self, LobbyCtx *ctx)
{
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_00383d38, self->id, self->motion);
    }
    LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
    if (obj == 0) {
        return 0;
    }
    if (IsPlayer(obj)) {
        LobbyPlayer *player = static_cast<LobbyPlayer *>(obj);
        player->unk334 = self->motion;
    }
    return 0;
}
