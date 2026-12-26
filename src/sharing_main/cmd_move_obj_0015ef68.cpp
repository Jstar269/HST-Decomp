/* HSTMATCH module=hstp_trans_main.prx start=0x0015ef68 end=0x0015f360 symbol=FUN_0015ef68 lang=c++ */
/* Reconstruction by an AI agent: port of cmd_move_obj_00152de0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d20e8[];
extern const char DAT_002d20d0[];
extern const char DAT_002d20b8[];
extern "C" void FUN_0015bb68(const char *, ...);
struct V4 {
    float x, y, z, w;
    V4() {}
    V4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const V4 *GetPos();
    virtual void SetPos(const V4 *);
};
struct PBase { char pad0[0xe0]; };
struct Player : PBase, Obj {};
struct Mgr { char pad0[0x4c]; Obj **objs; unsigned count; };
struct Ctx { int a; int b; int c; Obj *obj; };
struct Cmd { void *vt; int a; int id; int mode; int arg; int dur; unsigned char wait; };

struct TaskBase {
    void *vt;
    TaskBase();
};

struct Task : TaskBase {
    int id;
    int count;
    int frames;
    Task(int i);
};

extern "C" {
extern unsigned char DAT_003e9630;
extern char DAT_00383bfc[];
extern char DAT_00383c1c[];
extern char DAT_003839a8[];
extern char DAT_003b1698[];
extern char DAT_003b1dc0[];
extern float DAT_002cc290, DAT_002cc294, DAT_002cc298, DAT_002cc29c;
extern Mgr *DAT_003f344c;
extern Player *DAT_003f3450;
void FUN_00158b2c(Ctx *);
Obj *FUN_001d5398(Mgr *, int, int);
Obj *FUN_001d54e8(Mgr *);
void FUN_001d94ec(Mgr *, int, V4 *, V4 *);
float FUN_0000bc4c(float);
float FUN_0000bf4c(float);
void FUN_00022440(V4 *, const V4 *, const V4 *);
void FUN_00298d9c(Obj *, int, int, int);
void *FUN_00000bcc(unsigned int);
}

inline void *operator new(unsigned int, void *p) { return p; }
inline TaskBase::TaskBase() { vt = DAT_003b1698; }
inline Task::Task(int i) : TaskBase() { vt = DAT_003b1dc0; id = i; count = 1; frames = 30; }

inline V4 operator+(const V4 &a, const V4 &b)
{
    V4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

extern "C" Task *FUN_0015ef68(Cmd *self, Ctx *ctx)
{
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_00383bfc, self->id, self->mode, self->arg, self->wait ? DAT_00383c1c : DAT_003839a8, self->dur);
    }
    Obj *obj;
    Obj *def = ctx->obj;
    int id = self->id;
    if (id == -1)
        obj = DAT_003f3450;
    else if (id < 0)
        obj = def;
    else if (id < 100) {
        if (!((unsigned)id < DAT_003f344c->count)) { FUN_0015bb68(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94); for (;;) {} }
        obj = DAT_003f344c->objs[id];
    }
    else if (id < 1000)
        obj = FUN_001d5398(DAT_003f344c, id, 0);
    else
        obj = FUN_001d54e8(DAT_003f344c);
    if (obj == 0)
        return 0;
    V4 pos(DAT_002cc290, DAT_002cc294, DAT_002cc298, DAT_002cc29c);
    switch (self->mode) {
    case 0: {
        V4 tmp;
        FUN_001d94ec(DAT_003f344c, self->arg, &pos, &tmp);
        break;
    }
    case 1:
    {
        id = self->arg;
        Obj *o;
        if (id == -1)
            o = DAT_003f3450;
        else if (id < 0)
            o = def;
        else if (id < 100) {
            if (!((unsigned)id < DAT_003f344c->count)) { FUN_0015bb68(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94); for (;;) {} }
            o = DAT_003f344c->objs[id];
        }
        else if (id < 1000)
            o = FUN_001d5398(DAT_003f344c, id, 0);
        else
            o = FUN_001d54e8(DAT_003f344c);
        pos = *o->GetPos();
    }
        break;
    case 2: {
        float a = 0.017453292f * (float)self->arg;
        pos = *obj->GetPos() + V4(FUN_0000bf4c(a), 0.0f, FUN_0000bc4c(a), 0.0f);
        break;
    }
    default:
        break;
    }
    if (self->dur <= 0)
        obj->SetPos(&pos);
    else
        FUN_00298d9c(obj, self->mode, self->arg, self->dur);
    if (self->wait == 0) {
        Task *t = (Task *)FUN_00000bcc(16);
        new (t) Task(self->id);
        return t;
    }
    return 0;
}
