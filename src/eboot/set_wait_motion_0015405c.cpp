/* HSTMATCH module=EBOOT.BIN start=0x0015405c end=0x001541b0 symbol=FUN_0015405c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct WaitMotionCmd {
    void *vt;
    int pad04;
    int id;
    int motion;
};

extern "C" {
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern unsigned char DAT_003402f0;
extern char DAT_002dc850[];
void FUN_0014fd94(const char *, ...);
void FUN_0014d044(LobbyCtx *);
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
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

static inline bool IsPlayer(LobbyObj *obj)
{
    bool ok = (obj->v11() == 2);
    if (!ok) {
        ok = (obj->v11() == 3);
    }
    return ok;
}

/* Script command "Set Wait Motion": sets the motion the target player plays while it waits. */
extern "C" int FUN_0015405c(WaitMotionCmd *self, LobbyCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dc850, self->id, self->motion);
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
