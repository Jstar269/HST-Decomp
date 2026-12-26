/* HSTMATCH module=hstp_trans_main.prx start=0x0015d54c end=0x0015d730 symbol=FUN_0015d54c lang=c++ */
/* Reconstruction by an AI agent: port of wait_link_done_001514dc.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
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
struct Mgr { char pad0[0x4c]; Obj **objs; unsigned int count; };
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
extern const char DAT_002d20e8[], DAT_002d20d0[], DAT_002d20b8[];
void FUN_0015bb68(const char *, ...);
extern Mgr *DAT_003f344c;
extern Player *DAT_003f3450;
Obj *FUN_001d5398(Mgr *m, int id, int z);
Obj *FUN_001d54e8(Mgr *m);
Body *FUN_0029a220(Obj *o);
}

inline Obj *Find(int id, Ctx *ctx)
{
    Obj *obj = ctx->obj;
    if (id == OBJ_ID_PLAYER)
        return DAT_003f3450;
    if (id < 0)
        return obj;
    if (id < OBJ_ID_TABLE_LIMIT) {
        Mgr *mgr = DAT_003f344c;
        if (!((unsigned int)id < mgr->count)) {
            FUN_0015bb68(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94);
            for (;;) {}
        }
        return mgr->objs[id];
    }
    if (id < OBJ_ID_LOOKUP_LIMIT)
        return FUN_001d5398(DAT_003f344c, id, 0);
    return FUN_001d54e8(DAT_003f344c);
}

extern "C" bool FUN_0015d54c(Cmd *self, Ctx *ctx)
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
            Body *body = FUN_0029a220(obj);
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
