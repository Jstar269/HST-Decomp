/* HSTMATCH module=EBOOT.BIN start=0x00152484 end=0x001526e4 symbol=FUN_00152484 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_move_offset_0015e5d4.cpp from the other module, addresses taken from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern unsigned char DAT_003402f0;
extern char DAT_002dc65c[];
void FUN_0014fd94(const char *, ...);
void FUN_0014d044(LobbyCtx *);
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m);
void FUN_00022418(Float4 *out, const Float4 *a, const Float4 *b);
void *FUN_00000a90(unsigned int);
void *FUN_000008d8(void *, void *, void *, int, int);
void FUN_00057344();
}

static inline Float4 VecAdd(const Float4 &a, const Float4 &b)
{
    Float4 r;
    FUN_00022418(&r, &a, &b);
    return r;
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

extern "C" void *FUN_00152484(LobbyMoveOffsetCmd *self, LobbyCtx *ctx)
{
    LobbyObj *obj = FindLobbyObj(self->id, ctx->obj);
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dc65c, self->id, self->count);
    }
    if (obj != 0) {
        bool ok = (obj->v11() == 2);
        if (!ok) {
            ok = (obj->v11() == 3);
        }
        if (ok) {
            int n = self->count + 1;
            Float4 *pts = (Float4 *)FUN_000008d8(FUN_00000a90(n * 16 + 16), (void *)FUN_00057344, 0, 16, n);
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
