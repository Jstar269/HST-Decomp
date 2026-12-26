/* HSTMATCH module=EBOOT.BIN start=0x0023ed34 end=0x0023fad8 symbol=__ct__10C_0023fad8Fi lang=c++ */
/* Reconstruction by an AI agent from the disassembly (same helpers as gimmick_ctor_0024b5a0.cpp); exact match verified; names and types await human review. */
/* Constructor of a living thing beside a court (dog, pigeon, train ...): takes its model and its three motions from the lists
   that all of them share, loads what is missing, and looks up the bones that carry its shadow and its effects. */
#include "hst/gimmick_parts.h"

struct GameData {
    char pad0000[0x1360];
    int seed;               /* 0x1360 */
};

class C_0023fad8 : public B_0001f06c {
public:
    unsigned char side;     /* 0x03c */
    unsigned char firstSide; /* 0x03d */
    int unk40;
    int unk44;
    bool unk48;
    int unk4c;
    int unk50;
    bool unk54;
    char pad055[0x60 - 0x55];
    B_00056b98 body;        /* 0x060 */
    Model *model;           /* 0x210 */
    char pad214[0x220 - 0x214];
    Mat4 mat;               /* 0x220 */
    int kind;               /* 0x260 */
    char pad264[4];
    bool unk268;
    char pad269[0x2a0 - 0x269];
    int unk2a0;
    int unk2a4;
    int unk2a8;
    char pad2ac[0x2c8 - 0x2ac];
    Vec4 speed;             /* 0x2c8 */
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    char pad2e8[0x300 - 0x2e8];
    bool unk300;
    bool unk301;
    int rootBone;           /* 0x304 */
    int shadowBone;         /* 0x308 */
    int effectBones[6];     /* 0x30c */
    int unk324;
    bool unk328;
    bool unk329;
    bool unk32a;
    int unk32c;
    C_0023fad8(int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern "C" {
int FUN_00014934(const char *a, const char *b);
Model *FUN_000535d8(void *mem);
void FUN_000537bc(Model *m, const char *file, const char *folder, int a, int b, int c, int d);
void FUN_00146698(Vec<Model *> *v, Model *const *x, False f);
Clip *FUN_00055dd0(void *mem);
void FUN_00055eac(Clip *clip, const char *file, int play);
void FUN_000b42b4(Vec<Clip *> *v, Clip *const *x, False f);
void FUN_000031f0(Name *name, const char *text);
void FUN_000041ec(Name *name, const Name *from);
void FUN_00004138(Name *name, int flag);
void FUN_0023e500(Vec<Name> *v, const Name *x, False f);
void FUN_0005743c(B_00056b98 *body, int slot, Clip *clip, int flag);
void FUN_000573a0(B_00056b98 *body, int slot, const char *file, int a, int b);
void FUN_0005ec14(B_00056b98 *body, int slot, const char *path, const char *folder, int a, int b, int c, int d);
int FUN_0002fe80(void *skel, const char *bone);
extern GameData *DAT_003402a0;
extern Vec<Model *> DAT_0034a6d0;
extern Vec<Clip *> DAT_0034a6e8;
extern Vec<Name> DAT_0034a700;
extern int DAT_0034a70c;
extern const char *DAT_002f6054[];      /* models */
extern const char *DAT_002f6380[];      /* folders of the pictures */
extern const char *DAT_002f79cc[];      /* motions: standing */
extern const char *DAT_002f703c[];      /* running */
extern const char *DAT_002f7f04[];      /* walking */
extern const char *DAT_002f8254[];      /* folders or files of the texture animation */
extern const char *DAT_002f8348;
extern const char *DAT_002f8394;
extern Mat4 DAT_002bc410;               /* unit matrix */
extern char DAT_002f8398[];             /* "Root" */
extern char DAT_002f83a0[];             /* "shadow" */
extern char DAT_002f83a8[];             /* "eff01" */
extern char DAT_002f83b0[];
extern char DAT_002f83b8[];
extern char DAT_002f83c0[];
extern char DAT_002f83c8[];
extern char DAT_002f83d0[];             /* "eff06" */
extern char DAT_002f83d8[];             /* "SANPO:Bip01Pelvis" */
}

static inline int FindBone(B_00056b98 *b, const char *name)
{
    return b->rig->skel != 0 ? FUN_0002fe80(b->rig->skel, name) : -1;
}

static inline int Random(int n)
{
    int seed = DAT_003402a0->seed * 0x343fd + 0x269ec3;
    DAT_003402a0->seed = seed;
    return ((seed >> 16) & 0x7fff) % n;
}

static inline void Grow(Vec<Model *> *v, Model *const &x, AtEnd) { FUN_00146698(v, &x, False()); }
static inline void Grow(Vec<Clip *> *v, Clip *const &x, AtEnd) { FUN_000b42b4(v, &x, False()); }
static inline void Grow(Vec<Name> *v, const Name &x, AtEnd) { FUN_0023e500(v, &x, False()); }
static inline void Push(Vec<Model *> *v, Model *const &x)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        Grow(v, x, AtEnd());
}

static inline void Push(Vec<Clip *> *v, Clip *const &x)
{
    if (v->size < v->cap) {
        v->size++;
        (*v)[v->size - 1] = x;
    } else
        Grow(v, x, AtEnd());
}

static inline void Push(Vec<Name> *v, const Name &x)
{
    if (v->size < v->cap) {
        Name *p = &v->data[v->size];
        if (p != 0)
            FUN_000041ec(p, &x);
        v->size++;
    } else
        Grow(v, x, AtEnd());
}

#define FIND_MOTION(clip, FILES)                                         \
    for (int i = 0; i < DAT_0034a6e8.size; i++) {                   \
        if (FUN_00014934(FILES[k], DAT_0034a700[i].c_str()) == 0)        \
            clip = DAT_0034a6e8[i];                                      \
    }                                                                    \
    if (clip == 0) {                                                     \
        Clip *c = (Clip *)operator new(sizeof(Clip));                    \
        if (c != 0)                                                      \
            c = FUN_00055dd0(c);                                         \
        clip = c;                                                        \
        FUN_00055eac(c, FILES[k], 0);                                    \
        Push(&DAT_0034a6e8, clip);                                       \
        Name name;                                                       \
        FUN_000031f0(&name, FILES[k]);                                   \
        Push(&DAT_0034a700, name);                                       \
        FUN_00004138(&name, -1);                                         \
    }

C_0023fad8::C_0023fad8(int k)
    : unk40(0), unk44(0), unk48(true), unk4c(-1), unk50(0), unk54(true), model(0), kind(0), unk268(false), unk2a0(0), unk2a4(0),
      unk2a8(0), unk2d8(-1), unk2dc(-1), unk2e0(0), unk2e4(0), unk300(false), unk301(false), unk324(0), unk328(false),
      unk329(false), unk32a(false), unk32c(-1)
{
    for (int i = 0; i < DAT_0034a6d0.size; i++) {
        if (FUN_00014934(DAT_002f6054[k], DAT_0034a6d0[i]->name) == 0) {
            model = DAT_0034a6d0[i];
            break;
        }
    }
    if (model == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_000535d8(m);
        model = m;
        if (k == 22) {
            if (Random(100) < 10)
                FUN_000537bc(model, DAT_002f8348, DAT_002f6380[k], 0, 0, 0, 0);
            else
                FUN_000537bc(model, DAT_002f6054[k], DAT_002f6380[k], 0, 0, 0, 0);
        } else {
            FUN_000537bc(model, DAT_002f6054[k], DAT_002f6380[k], 0, 0, 0, 0);
        }
        Push(&DAT_0034a6d0, model);
    }
    kind = k;
    body.SetModel(model);
    Clip *stay = 0;
    FIND_MOTION(stay, DAT_002f79cc)
    Clip *run = 0;
    FIND_MOTION(run, DAT_002f703c)
    Clip *walk = 0;
    FIND_MOTION(walk, DAT_002f7f04)
    FUN_0005743c(&body, 0, stay, 0);
    FUN_0005743c(&body, 1, run, 0);
    FUN_0005743c(&body, 2, walk, 0);
    if (kind == 14)
        FUN_000573a0(&body, 3, DAT_002f8394, 0, 0);
    side = Random(100) < 50;
    firstSide = side;
    DAT_0034a70c++;
    mat = DAT_002bc410;
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.0f;
    speed.w = 0.0f;
    rootBone = 0;
    shadowBone = 0;
    if (kind == 36)
        FUN_0005ec14(&body, 0, DAT_002f8254[k], DAT_002f6380[k], 0, 0, 0, 0);
    if (kind == 41)
        FUN_0005ec14(&body, 0, DAT_002f8254[k], DAT_002f6380[k], 0, 0, 0, 0);
    if (kind == 44)
        FUN_0005ec14(&body, 0, DAT_002f8254[k], DAT_002f6380[k], 0, 0, 0, 0);
    if (kind == 1 || kind == 5 || kind == 15 || kind == 18 || kind == 32 || kind == 21 || kind == 23) {
        rootBone = FindBone(&body, DAT_002f8398);
        shadowBone = FindBone(&body, DAT_002f83a0);
    }
    if (kind == 2 || kind == 3 || kind == 9 || kind == 10 || kind == 12 || kind == 19 || kind == 22 || kind == 24 || kind == 16 ||
        kind == 0) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
    } else if (kind == 26) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
        effectBones[1] = FindBone(&body, DAT_002f83b0);
    } else if (kind == 28) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
        effectBones[1] = FindBone(&body, DAT_002f83b0);
        effectBones[2] = FindBone(&body, DAT_002f83b8);
        effectBones[3] = FindBone(&body, DAT_002f83c0);
        effectBones[4] = FindBone(&body, DAT_002f83c8);
        effectBones[5] = FindBone(&body, DAT_002f83d0);
    } else if (kind == 14) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
    } else if (kind == 40) {
        effectBones[0] = FindBone(&body, DAT_002f83d8);
    } else if (kind == 44) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
    } else if (kind == 37) {
        effectBones[0] = FindBone(&body, DAT_002f83a8);
    }
}
