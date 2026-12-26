/* HSTMATCH module=EBOOT.BIN start=0x0022621c end=0x00226af0 symbol=__ct__9CourtPropFii lang=c++ */
/* Reconstruction by an AI agent from the disassembly, after gimmick_ctor_0024b5a0.cpp; exact match verified; names and types await human review. The model lists are STL-style vectors (data/size/cap) whose grow helper takes an empty tag struct by value. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};

struct Model {
    const char *name;
};

struct Rig {
    char pad0[8];
    void *skel;
};

struct B_00056b98 {
    B_00056b98();
    virtual void v0();
    virtual void SetModel(Model *m);
    char pad4[0x88];
    Rig *rig;              /* 0x8c */
    char pad90[0x1b0 - 0x90];
};

struct B_0001f06c {
    B_0001f06c();
    virtual void v0();
    char pad4[0x38];
};

struct ModelVec {
    Model **data;
    unsigned size;
    unsigned cap;
    Model *&operator[](int i) { return data[i]; }
};

/* A small object on the court (a pebble, a bottle, a mushroom ..) that the ball or a player can knock away. */
struct CourtProp : B_0001f06c {
    int state;             /* 0x03c */
    Vec4 pos;              /* 0x040 */
    char pad050[0x60 - 0x50];
    Mat4 mat;              /* 0x060 */
    int type;              /* 0x0a0 0: with its own animation, 1: a plain model */
    char pad0a4[0xb0 - 0xa4];
    B_00056b98 body;       /* 0x0b0 */
    B_00056b98 burst;      /* 0x260 */
    int unk410;            /* 0x410 */
    char pad414[4];
    Model *shadow;         /* 0x418 */
    Model *model;          /* 0x41c */
    Model *burstModel;     /* 0x420 */
    char pad424[4];
    int kind;              /* 0x428 from 1 */
    int startFrame;        /* 0x42c */
    int unk430;            /* 0x430 */
    char pad434;
    unsigned char unk435;  /* 0x435 */
    unsigned char unk436;  /* 0x436 */
    unsigned char unk437;  /* 0x437 */
    char pad438[0x450 - 0x438];
    int unk450;            /* 0x450 */
    int effect;            /* 0x454 */
    unsigned char unk458;  /* 0x458 */
    unsigned char unk459;  /* 0x459 */
    char pad45a[2];
    int unk45c;            /* 0x45c */
    int unk460;            /* 0x460 */
    CourtProp(int type, int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern const Mat4 DAT_002bc410;     /* identity */
extern const char *DAT_002f173c[];  /* models, by kind */
extern const char *DAT_002f1940[];  /* models that burst */
extern const char *DAT_002f1b94[];  /* folders of the pictures */
extern const char *DAT_002f1dac[];  /* animations of the burst */
extern const char *DAT_002f22c0[];  /* shadow models */
extern const char *DAT_002f27d4[];
extern const char *DAT_002f2978[];
extern const char DAT_002f2ab0[];   /* "eff01" */
extern ModelVec DAT_0034a2f0;
extern ModelVec DAT_0034a308;
extern int DAT_0034a314;

struct False {};

extern "C" {
int FUN_00014934(const char *a, const char *b);
int FUN_0002fe80(void *skel, const char *name);
Model *FUN_000535d8(void *mem);
void FUN_000537bc(Model *m, const char *name, const char *pictures, const char *c, const char *d, int e, int f);
void FUN_000573a0(B_00056b98 *b, int a, const char *name, int c, int d);
void FUN_00146698(ModelVec *v, Model *const *x, False f);
}

static inline int Find(B_00056b98 *b, const char *name)
{
    return b->rig->skel != 0 ? FUN_0002fe80(b->rig->skel, name) : -1;
}

static inline void Append(ModelVec *v, Model *const &x, False)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        FUN_00146698(v, &x, False());
}

static inline void Push(ModelVec *v, Model *const &x) { Append(v, x, False()); }

static inline Model *NewModel(void)
{
    Model *m = (Model *)operator new(48);
    if (m != 0)
        m = FUN_000535d8(m);
    return m;
}

CourtProp::CourtProp(int t, int k) : state(0), mat(DAT_002bc410)
{
    unk410 = -1;
    shadow = 0;
    model = 0;
    burstModel = 0;
    startFrame = -1;
    unk430 = 0;
    unk435 = 1;
    unk436 = 1;
    unk437 = 0;
    unk450 = -1;
    unk458 = 0;
    unk459 = 0;
    unk45c = -1;
    unk460 = -1;
    type = t;
    kind = k;
    if (type == 0) {
        for (unsigned i = 0; i < DAT_0034a2f0.size; i++) {
            if (FUN_00014934(DAT_002f173c[kind - 1], DAT_0034a2f0[i]->name) == 0) {
                model = DAT_0034a2f0[i];
                break;
            }
        }
        for (unsigned i = 0; i < DAT_0034a2f0.size; i++) {
            if (FUN_00014934(DAT_002f1940[kind - 1], DAT_0034a2f0[i]->name) == 0) {
                burstModel = DAT_0034a2f0[i];
                break;
            }
        }
        if (model == 0) {
            model = NewModel();
            FUN_000537bc(model, DAT_002f173c[kind - 1], DAT_002f1b94[kind - 1], 0, 0, 0, 0);
            Push(&DAT_0034a2f0, model);
        }
        if (kind == 1 || kind == 23 || kind == 24 || kind == 25 || kind == 11 || kind == 15) {
            if (burstModel == 0) {
                burstModel = NewModel();
                FUN_000537bc(burstModel, DAT_002f1940[kind - 1], DAT_002f1b94[kind - 1], 0, 0, 0, 0);
                Push(&DAT_0034a2f0, burstModel);
            }
            burst.SetModel(burstModel);
            FUN_000573a0(&burst, 0, DAT_002f1dac[k - 1], 0, 0);
        }
        body.SetModel(model);
        for (unsigned i = 0; i < DAT_0034a308.size; i++) {
            if (FUN_00014934(DAT_002f22c0[kind - 1], DAT_0034a308[i]->name) == 0) {
                shadow = DAT_0034a308[i];
                break;
            }
        }
        if (shadow == 0) {
            shadow = NewModel();
            FUN_000537bc(shadow, DAT_002f22c0[kind - 1], DAT_002f2978[kind - 1], DAT_002f27d4[kind - 1], DAT_002f2978[kind - 1], 0, 0);
            Push(&DAT_0034a308, shadow);
        }
    } else if (type == 1) {
        for (unsigned i = 0; i < DAT_0034a2f0.size; i++) {
            if (FUN_00014934(DAT_002f173c[kind - 1], DAT_0034a2f0[i]->name) == 0) {
                model = DAT_0034a2f0[i];
                break;
            }
        }
        if (model == 0) {
            model = NewModel();
            FUN_000537bc(model, DAT_002f173c[kind - 1], DAT_002f1b94[kind - 1], 0, 0, 0, 0);
            Push(&DAT_0034a2f0, model);
        }
        body.SetModel(model);
        for (unsigned i = 0; i < DAT_0034a308.size; i++) {
            if (FUN_00014934(DAT_002f22c0[kind - 1], DAT_0034a308[i]->name) == 0) {
                shadow = DAT_0034a308[i];
                break;
            }
        }
        if (shadow == 0) {
            shadow = NewModel();
            FUN_000537bc(shadow, DAT_002f22c0[kind - 1], DAT_002f2978[kind - 1], DAT_002f27d4[kind - 1], DAT_002f2978[kind - 1], 0, 0);
            Push(&DAT_0034a308, shadow);
        }
    }
    if (kind == 1 || (unsigned)(kind - 23) < 3)
        effect = Find(&burst, DAT_002f2ab0);
    DAT_0034a314++;
}
