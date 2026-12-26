/* HSTMATCH module=hstp_trans_main.prx start=0x0024eecc end=0x0024fc70 symbol=__ct__10C_0024fc70Fi lang=c++ */
/* Reconstruction by an AI agent: port of gimmick_ctor_0023ed34.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of a living thing beside a court (dog, pigeon, train ...): takes its model and its three motions from the lists
   that all of them share, loads what is missing, and looks up the bones that carry its shadow and its effects. */
#include "hst/gimmick_parts.h"

struct GameData {
    char pad0000[0x1360];
    int seed;               /* 0x1360 */
};

class C_0024fc70 : public B_0001f06c {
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
    C_0024fc70(int kind);
    virtual void v1();
};

void *operator new(unsigned int size);

extern "C" {
int FUN_00014934(const char *a, const char *b);
Model *FUN_00054098(void *mem);
void FUN_0005427c(Model *m, const char *file, const char *folder, int a, int b, int c, int d);
void FUN_00151f80(Vec<Model *> *v, Model *const *x, False f);
Clip *FUN_0005697c(void *mem);
void FUN_00056a58(Clip *clip, const char *file, int play);
void FUN_000b75a4(Vec<Clip *> *v, Clip *const *x, False f);
void FUN_000031f0(Name *name, const char *text);
void FUN_000041ec(Name *name, const Name *from);
void FUN_00004138(Name *name, int flag);
void FUN_0024e698(Vec<Name> *v, const Name *x, False f);
void FUN_00058090(B_00056b98 *body, int slot, Clip *clip, int flag);
void FUN_00057ff4(B_00056b98 *body, int slot, const char *file, int a, int b);
void FUN_0005fa04(B_00056b98 *body, int slot, const char *path, const char *folder, int a, int b, int c, int d);
int FUN_0002fea8(void *skel, const char *bone);
extern GameData *DAT_003e95e0;
extern Vec<Model *> DAT_003f3a00;
extern Vec<Clip *> DAT_003f3a18;
extern Vec<Name> DAT_003f3a30;
extern int DAT_003f3a3c;
extern const char *DAT_0039e9c8[];      /* models */
extern const char *DAT_0039ecf4[];      /* folders of the pictures */
extern const char *DAT_003a0340[];      /* motions: standing */
extern const char *DAT_0039f9b0[];      /* running */
extern const char *DAT_003a0878[];      /* walking */
extern const char *DAT_003a0bc8[];      /* folders or files of the texture animation */
extern const char *DAT_003a0cbc;
extern const char *DAT_003a0d08;
extern Mat4 DAT_002cc260;               /* unit matrix */
extern char DAT_003a0d0c[];             /* "Root" */
extern char DAT_003a0d14[];             /* "shadow" */
extern char DAT_003a0d1c[];             /* "eff01" */
extern char DAT_003a0d24[];
extern char DAT_003a0d2c[];
extern char DAT_003a0d34[];
extern char DAT_003a0d3c[];
extern char DAT_003a0d44[];             /* "eff06" */
extern char DAT_003a0d4c[];             /* "SANPO:Bip01Pelvis" */
}

static inline int FindBone(B_00056b98 *b, const char *name)
{
    return b->rig->skel != 0 ? FUN_0002fea8(b->rig->skel, name) : -1;
}

static inline int Random(int n)
{
    int seed = DAT_003e95e0->seed * 0x343fd + 0x269ec3;
    DAT_003e95e0->seed = seed;
    return ((seed >> 16) & 0x7fff) % n;
}

static inline void Grow(Vec<Model *> *v, Model *const &x, AtEnd) { FUN_00151f80(v, &x, False()); }
static inline void Grow(Vec<Clip *> *v, Clip *const &x, AtEnd) { FUN_000b75a4(v, &x, False()); }
static inline void Grow(Vec<Name> *v, const Name &x, AtEnd) { FUN_0024e698(v, &x, False()); }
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
    for (int i = 0; i < DAT_003f3a18.size; i++) {                   \
        if (FUN_00014934(FILES[k], DAT_003f3a30[i].c_str()) == 0)        \
            clip = DAT_003f3a18[i];                                      \
    }                                                                    \
    if (clip == 0) {                                                     \
        Clip *c = (Clip *)operator new(sizeof(Clip));                    \
        if (c != 0)                                                      \
            c = FUN_0005697c(c);                                         \
        clip = c;                                                        \
        FUN_00056a58(c, FILES[k], 0);                                    \
        Push(&DAT_003f3a18, clip);                                       \
        Name name;                                                       \
        FUN_000031f0(&name, FILES[k]);                                   \
        Push(&DAT_003f3a30, name);                                       \
        FUN_00004138(&name, -1);                                         \
    }

C_0024fc70::C_0024fc70(int k)
    : unk40(0), unk44(0), unk48(true), unk4c(-1), unk50(0), unk54(true), model(0), kind(0), unk268(false), unk2a0(0), unk2a4(0),
      unk2a8(0), unk2d8(-1), unk2dc(-1), unk2e0(0), unk2e4(0), unk300(false), unk301(false), unk324(0), unk328(false),
      unk329(false), unk32a(false), unk32c(-1)
{
    for (int i = 0; i < DAT_003f3a00.size; i++) {
        if (FUN_00014934(DAT_0039e9c8[k], DAT_003f3a00[i]->name) == 0) {
            model = DAT_003f3a00[i];
            break;
        }
    }
    if (model == 0) {
        Model *m = (Model *)operator new(sizeof(Model));
        if (m != 0)
            m = FUN_00054098(m);
        model = m;
        if (k == 22) {
            if (Random(100) < 10)
                FUN_0005427c(model, DAT_003a0cbc, DAT_0039ecf4[k], 0, 0, 0, 0);
            else
                FUN_0005427c(model, DAT_0039e9c8[k], DAT_0039ecf4[k], 0, 0, 0, 0);
        } else {
            FUN_0005427c(model, DAT_0039e9c8[k], DAT_0039ecf4[k], 0, 0, 0, 0);
        }
        Push(&DAT_003f3a00, model);
    }
    kind = k;
    body.SetModel(model);
    Clip *stay = 0;
    FIND_MOTION(stay, DAT_003a0340)
    Clip *run = 0;
    FIND_MOTION(run, DAT_0039f9b0)
    Clip *walk = 0;
    FIND_MOTION(walk, DAT_003a0878)
    FUN_00058090(&body, 0, stay, 0);
    FUN_00058090(&body, 1, run, 0);
    FUN_00058090(&body, 2, walk, 0);
    if (kind == 14)
        FUN_00057ff4(&body, 3, DAT_003a0d08, 0, 0);
    side = Random(100) < 50;
    firstSide = side;
    DAT_003f3a3c++;
    mat = DAT_002cc260;
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.0f;
    speed.w = 0.0f;
    rootBone = 0;
    shadowBone = 0;
    if (kind == 36)
        FUN_0005fa04(&body, 0, DAT_003a0bc8[k], DAT_0039ecf4[k], 0, 0, 0, 0);
    if (kind == 41)
        FUN_0005fa04(&body, 0, DAT_003a0bc8[k], DAT_0039ecf4[k], 0, 0, 0, 0);
    if (kind == 44)
        FUN_0005fa04(&body, 0, DAT_003a0bc8[k], DAT_0039ecf4[k], 0, 0, 0, 0);
    if (kind == 1 || kind == 5 || kind == 15 || kind == 18 || kind == 32 || kind == 21 || kind == 23) {
        rootBone = FindBone(&body, DAT_003a0d0c);
        shadowBone = FindBone(&body, DAT_003a0d14);
    }
    if (kind == 2 || kind == 3 || kind == 9 || kind == 10 || kind == 12 || kind == 19 || kind == 22 || kind == 24 || kind == 16 ||
        kind == 0) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
    } else if (kind == 26) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
        effectBones[1] = FindBone(&body, DAT_003a0d24);
    } else if (kind == 28) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
        effectBones[1] = FindBone(&body, DAT_003a0d24);
        effectBones[2] = FindBone(&body, DAT_003a0d2c);
        effectBones[3] = FindBone(&body, DAT_003a0d34);
        effectBones[4] = FindBone(&body, DAT_003a0d3c);
        effectBones[5] = FindBone(&body, DAT_003a0d44);
    } else if (kind == 14) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
    } else if (kind == 40) {
        effectBones[0] = FindBone(&body, DAT_003a0d4c);
    } else if (kind == 44) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
    } else if (kind == 37) {
        effectBones[0] = FindBone(&body, DAT_003a0d1c);
    }
}
