/* HSTMATCH module=hstp_trans_main.prx start=0x0015e5d4 end=0x0015e86c symbol=FUN_0015e5d4 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_set_point_0015bc00.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
};

struct LobbyMoveOffsetCmd {
    void *vt;
    int pad04;
    int id;
    int count;
    Float4 *offsets;
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern unsigned char DAT_003e9630;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
extern char DAT_00383b44[];
void FUN_0015bb68(const char *, ...);
void FUN_00158b2c(LobbyCtx *);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m);
void FUN_00022440(Float4 *out, const Float4 *a, const Float4 *b);
void *FUN_00000a90(unsigned int);
void *FUN_000008d8(void *, void *, void *, int, int);
void FUN_00057f98();
}

static inline Float4 VecAdd(const Float4 &a, const Float4 &b)
{
    Float4 r;
    FUN_00022440(&r, &a, &b);
    return r;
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

extern "C" void *FUN_0015e5d4(LobbyMoveOffsetCmd *self, LobbyCtx *ctx)
{
    LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_00383b44, self->id, self->count);
    }
    if (obj != 0) {
        bool ok = (obj->v11() == 2);
        if (!ok) {
            ok = (obj->v11() == 3);
        }
        if (ok) {
            int n = self->count + 1;
            Float4 *pts = (Float4 *)FUN_000008d8(FUN_00000a90(n * 16 + 16), (void *)FUN_00057f98, 0, 16, n);
            const Float4 *pos = obj->v6();
            pts[0].x = pos->x;
            pts[0].y = pos->y;
            pts[0].z = pos->z;
            pts[0].w = pos->w;
            for (int i = 0; i < self->count; i++) {
                pts[i + 1] = VecAdd(pts[0], self->offsets[i]);
            }
            static_cast<LobbyPlayer *>(obj)->p40(pts, self->count + 1, 0);
            if (pts != 0) {
                delete[] (Vec4 *)pts;
            }
        }
    }
    return 0;
}
