/* HSTMATCH module=hstp_trans_main.prx start=0x00298d9c end=0x00299000 symbol=FUN_00298d9c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/lobby_find.h"

struct AlignFloat4 : Float4 {
} __attribute__((aligned(16)));

struct PendingCmd {
    int kind;
    int delay;
    int mode;
    int arg;
    int arg2;
    int arg3;
};

struct CmdList {
    int unk00;
    int head;
};

struct LobbyActor : LobbyObj {
    char pad58[0x64 - 0x58];
    CmdList cmds;
};

extern "C" {
extern LobbyMgr *DAT_003f344c;
extern LobbyPlayer *DAT_003f3450;
extern const Float4 DAT_002cc290;
extern char DAT_002d20e8[];
extern char DAT_002d20d0[];
extern char DAT_002d20b8[];
void FUN_00297e90(const char *, ...);
LobbyObj *FUN_001d5398(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001d54e8(LobbyMgr *m, int id);
int FUN_001d94ec(LobbyMgr *m, int point_id, Float4 *pos, Float4 *rot);
float FUN_0000bc4c(float);
float FUN_0000bf4c(float);
void FUN_00022440(Float4 *out, const Float4 *a, const Float4 *b);
void FUN_0029ace0(void *outIt, CmdList *list, void **pos, PendingCmd *cmd);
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
            FUN_00297e90(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94);
            for (;;) {
            }
        }
        return mgr->objs[id];
    }
    if (id < 1000) {
        return FUN_001d5398(DAT_003f344c, id, 0);
    }
    return FUN_001d54e8(DAT_003f344c, id);
}

extern "C" void FUN_00298d9c(LobbyActor *self, int mode, int arg, int delay)
{
    if (delay <= 0) {
        AlignFloat4 pos;
        static_cast<Float4 &>(pos) = DAT_002cc290;
        if (mode == 0) {
            AlignFloat4 rot;
            FUN_001d94ec(DAT_003f344c, arg, &pos, &rot);
        } else if (mode == 1) {
            LobbyObj *target = FindLobbyObj(arg, self);
            const Float4 *p = target->v6();
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
            pos.w = p->w;
        } else if (mode == 2) {
            float rad = (float)arg * 0.017453292f;
            AlignFloat4 dir;
            float c = FUN_0000bc4c(rad);
            float s = FUN_0000bf4c(rad);
            dir.x = s;
            dir.z = c;
            dir.y = 0.0f;
            dir.w = 0.0f;
            AlignFloat4 sum;
            FUN_00022440(&sum, self->v6(), &dir);
            pos = sum;
        }
        self->v7(&pos);
    } else {
        PendingCmd cmd;
        void *res;
        void *endPos;
        cmd.kind = 57;
        cmd.delay = delay;
        cmd.mode = mode;
        cmd.arg = arg;
        endPos = &self->cmds.head;
        FUN_0029ace0(&res, &self->cmds, &endPos, &cmd);
    }
}
