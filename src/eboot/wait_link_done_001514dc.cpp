/* HSTMATCH module=EBOOT.BIN start=0x001514dc end=0x00151688 symbol=FUN_001514dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly, restarting from wip/npc_lookup_1514dc.cpp with the id-lookup helper of 0x001519b4 (inline helper with early returns); exact match verified; names and types await human review. */
/* Script command, wait step: while the countdown at +0xc is positive it is decremented once per update and the command
   is not done. Then the target object (id lookup as in SetVisible 0x001519b4) is resolved; if it has kind 2 or 3,
   its Body (FUN_00288a84) holds a link record; the command is done at once when neither link id matches the command's
   id, else when the Body's flag virtual is set and the link's second id is negative. Any other object: done. Names
   provisional. */
enum { OBJ_ID_PLAYER = -1, OBJ_ID_TABLE_LIMIT = 100, OBJ_ID_LOOKUP_LIMIT = 1000 };

struct Obj {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int kind();
};
struct PBase { char pad0[0xe0]; };
struct Player : PBase, Obj {};
struct Mgr { char pad0[0x4c]; Obj **objs; };
struct Ctx { int unk0; int unk4; int unk8; Obj *obj; };
struct Cmd { void *vt; int id; int matchId; int count; };

struct Link { char pad0[0xf0]; int a; char pad1[0x1c]; int b; };
struct Body {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int flag();
    char pad[0x58 - 4];
    Link *link;
};

extern "C" {
extern Mgr *DAT_0034a114;
extern Player *DAT_0034a118;
Obj *FUN_001c6f70(Mgr *m, int id, int z);
Obj *FUN_001c70c0(Mgr *m);
Body *FUN_00288a84(Obj *o);
}

inline Obj *Find(int id, Ctx *ctx)
{
    Obj *obj = ctx->obj;
    if (id == OBJ_ID_PLAYER)
        return DAT_0034a118;
    if (id < 0)
        return obj;
    if (id < OBJ_ID_TABLE_LIMIT)
        return DAT_0034a114->objs[id];
    if (id < OBJ_ID_LOOKUP_LIMIT)
        return FUN_001c6f70(DAT_0034a114, id, 0);
    return FUN_001c70c0(DAT_0034a114);
}

extern "C" bool FUN_001514dc(Cmd *self, Ctx *ctx)
{
    if (self->count >= 1) {
        self->count--;
        return false;
    }
    Obj *obj = Find(self->id, ctx);
    if (obj != 0) {
        bool ok = obj->kind() == 2;
        if (!ok)
            ok = obj->kind() == 3;
        if (ok) {
            Body *body = FUN_00288a84(obj);
            Link *link = body->link;
            int a = link != 0 ? link->a : -1;
            int b = link->b;
            bool r = true;
            bool miss = false;
            if (a != self->matchId && b != self->matchId)
                miss = true;
            if (!miss) {
                bool c = body->flag() != 0 && b < 0;
                if (!c)
                    r = false;
            }
            return r;
        }
    }
    return true;
}
