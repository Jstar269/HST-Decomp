/* HSTMATCH module=EBOOT.BIN start=0x002876a0 end=0x002878cc symbol=FUN_002876a0 lang=c++ */
/* Reconstruction by an AI agent: port of actor_look_at_00298d9c.cpp from the other module, addresses taken from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern LobbyMgr *DAT_0034a114;
extern LobbyPlayer *DAT_0034a118;
extern const Float4 DAT_002bc440;
LobbyObj *FUN_001c6f70(LobbyMgr *m, int id, int z);
LobbyObj *FUN_001c70c0(LobbyMgr *m, int id);
int FUN_001caee4(LobbyMgr *m, int point_id, Float4 *pos, Float4 *rot);
float FUN_0000bc34(float);
float FUN_0000bf34(float);
void FUN_00022418(Float4 *out, const Float4 *a, const Float4 *b);
void FUN_00289544(void *outIt, CmdList *list, void **pos, PendingCmd *cmd);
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
    return FUN_001c70c0(DAT_0034a114, id);
}

extern "C" void FUN_002876a0(LobbyActor *self, int mode, int arg, int delay)
{
    if (delay <= 0) {
        AlignFloat4 pos;
        static_cast<Float4 &>(pos) = DAT_002bc440;
        if (mode == 0) {
            AlignFloat4 rot;
            FUN_001caee4(DAT_0034a114, arg, &pos, &rot);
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
            float c = FUN_0000bc34(rad);
            float s = FUN_0000bf34(rad);
            dir.x = s;
            dir.z = c;
            dir.y = 0.0f;
            dir.w = 0.0f;
            AlignFloat4 sum;
            FUN_00022418(&sum, self->v6(), &dir);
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
        FUN_00289544(&res, &self->cmds, &endPos, &cmd);
    }
}
