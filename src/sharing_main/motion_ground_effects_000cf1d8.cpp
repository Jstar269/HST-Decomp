/* HSTMATCH module=hstp_trans_main.prx start=0x000cf1d8 end=0x000d1700 symbol=FUN_000cf1d8 lang=c++ */
/* Reconstruction by an AI agent: port of motion_ground_effects_000cb5dc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Starts the ground effects of one player for the current frame of the motion: every motion has a list of frames, and
   for each motion the bones are fixed here at which an effect appears. */
#pragma exceptions off

#define FindName FUN_000d90ac
#define CompareText FUN_00003314
#define BoneMatrix FUN_00055d60
#define PushMatrix FUN_000d1700
#define CourtSurface FUN_000ce044
#define StartEffect FUN_000d2350
#define IDENTITY DAT_002cc260
#define g_pGame DAT_003e19f0

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v);
} __attribute__((aligned(16)));
struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
};

/* Library string, named after the address of its destructor. */
struct S_00004138 {
    int unk00[3];
    S_00004138(const char *text);
    ~S_00004138();
};
typedef S_00004138 String;

struct NameNode {
    NameNode *left, *right, *parent;
    String name;                /* 0x0c */
    int value;                  /* 0x18 */
};
struct NameIter {
    NameNode *node;
    NameIter() {}
    NameNode *operator->() const { return node; }
};
struct NameMap { int unk00; NameNode *root; int unk08; NameNode *first; };

struct FrameList {
    int *data;
    unsigned size, capacity;
    const int &operator[](unsigned i) const { return data[i]; }
};
struct EffectMotion {           /* 0x18 bytes */
    String name;
    FrameList frames;           /* 0x0c */
};
struct EffectMotionList {
    EffectMotion *data;
    unsigned size, capacity;
    const EffectMotion &operator[](unsigned i) const { return data[i]; }
};

/* Growable array of matrices, named after the address of its destructor. */
class C_000d9824 {
public:
    Mat4 *data;
    unsigned size, capacity;
    C_000d9824() : data(0), size(0), capacity(0) {}
    ~C_000d9824();
    const Mat4 &operator[](unsigned i) const { return data[i]; }
};
struct MatrixList : C_000d9824 {};
#define EFFECT_RANGE 3500.0f

struct Model;
struct Motion { char pad00[0xf0]; int id; char padf4[0x104 - 0xf4]; float frame; };
struct CharModel {
    char pad00[0x58];
    Motion *motion;             /* 0x58 */
};
struct CharaRecord { short chara; char pad02[0x24 - 2]; unsigned char sex; };
struct Player {
    char pad000[0x154];
    CharaRecord *record;        /* 0x154 */
    void *guest;                /* 0x158 */
    char pad15c[0x5bc - 0x15c];
    CharModel *model;           /* 0x5bc */
};
struct Camera { char pad00[0x44]; int id; };
struct Game { char pad00[0x90]; Camera *camera; };
enum { PLAYER_COUNT = 4, CHARA_COUNT = 15 };
struct Effect {
    char pad000[0x1e0];
    NameMap bones[PLAYER_COUNT];            /* 0x1e0 */
    EffectMotionList motions[CHARA_COUNT];  /* 0x220 */
    EffectMotionList other_motions;         /* 0x2d4 */
    NameMap motion_ids;                     /* 0x2e0 */
};

extern "C" {
extern Game *g_pGame;
extern Mat4 IDENTITY;
extern const char DAT_0037c6d4[]; /* "re_pc00_di02" */
extern const char DAT_0037c6e4[]; /* "re_pc00_di_set02" */
extern const char DAT_0037c6f8[]; /* "re_pc01_di_set01" */
extern const char DAT_0037c720[]; /* "re_pc02_di02" */
extern const char DAT_0037c730[]; /* "re_pc02_di_set01" */
extern const char DAT_0037c744[]; /* "re_pc02_di_set02" */
extern const char DAT_0037c758[]; /* "re_pc03_di_set01" */
extern const char DAT_0037c76c[]; /* "re_pc04_di_set01" */
extern const char DAT_0037c780[]; /* "re_pc05_di01" */
extern const char DAT_0037c790[]; /* "re_pc05_di_set01" */
extern const char DAT_0037c7a4[]; /* "re_pc05_di_set02" */
extern const char DAT_0037c7b8[]; /* "re_pc06_di02" */
extern const char DAT_0037c7c8[]; /* "re_pc07_di01" */
extern const char DAT_0037c7d8[]; /* "re_pc09_di_set02" */
extern const char DAT_0037c7ec[]; /* "re_pc10_di_set01" */
extern const char DAT_0037c800[]; /* "re_pc11_di_set02" */
extern const char DAT_0037c814[]; /* "re_pc12_gu_set01" */
extern const char DAT_0037c828[]; /* "re_pc12_di_set01" */
extern const char DAT_0037c83c[]; /* "re_pc13_di01" */
extern const char DAT_0037c84c[]; /* "re_pc13_di_set01" */
extern const char DAT_0037c860[]; /* "re_pc13_di_set02" */
extern const char DAT_0037c874[]; /* "re_pc14_di_set02" */
extern const char DAT_0037c888[]; /* "re_pc999_di03_f" */
extern const char DAT_0037c8a8[]; /* "re_pc999_di_set01_f" */
extern const char DAT_0037c8d0[]; /* "re_pc999_di_set02_f" */
extern const char DAT_0037c898[]; /* "re_pc999_di03_m" */
extern const char DAT_0037c8bc[]; /* "re_pc999_di_set01_m" */
extern const char DAT_0037c8e4[]; /* "re_pc999_di_set02_m" */
extern const char DAT_0037c94c[]; /* "Bip01LToe0" */
extern const char DAT_0037c904[]; /* "Bip01RFoot" */
extern const char DAT_0037c928[]; /* "Bip01Pelvis" */
extern const char DAT_0037c958[]; /* "Bip01RHand9racket00" */
extern const char DAT_0037c9c8[]; /* "Bip01Spine" */
extern const char DAT_0037c980[]; /* "Bip01RThigh" */
extern const char DAT_0037c998[]; /* "Bip01LCalf" */
extern const char DAT_0037c9a4[]; /* "Bip01RCalf" */
extern const char DAT_0037c8f8[]; /* "Bip01LFoot" */
extern const char DAT_0037c9b0[]; /* "Bip01RHand" */
extern const char DAT_0037c910[]; /* "Bip01Spine1" */
NameIter FindName(NameMap *, const String &);
int CompareText(const String &, const char *);
Mat4 BoneMatrix(Motion *, int bone);
void PushMatrix(MatrixList *, const Mat4 &);
int CourtSurface();
void StartEffect(int camera, const Mat4 *, int texture, float range, float, int, float);
}

static inline int MotionId(const Motion *motion) { return motion ? motion->id : -1; }
template <class T> static inline bool Equal(T a, T b) { return a == b; }
template <class T> static inline bool Differ(T a, T b) { return !Equal(a, b); }
static inline int EffectTexture()
{
    if (CourtSurface() == 2)
        return 41;
    if (CourtSurface() == 0)
        return 39;
    return 40;
}

extern "C" void FUN_000cf1d8(Effect *self, Player *player, int side)
{
    if (!Differ(player->guest, (void *)0)) {
        int chara = player->record->chara;
        for (int i = 0; i < self->motions[chara].size; i++) {
            NameNode *id = FindName(&self->motion_ids, self->motions[chara][i].name).node;
            Motion *motion = player->model->motion;
            if (id->value != MotionId(motion))
                continue;
            int frame = (int)motion->frame;
            for (int j = 0; j < self->motions[chara][i].frames.size; j++) {
                if (frame == self->motions[chara][i].frames[j]) {
                    MatrixList mats;
                    if (CompareText(self->motions[chara][i].name, DAT_0037c6d4) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c94c)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c6e4) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c6f8) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c928)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c720) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c730) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c958)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c744) == 0) {
                        NameNode *bone;
                        if (frame == self->motions[chara][i].frames[0])
                            bone = FindName(&self->bones[side], String(DAT_0037c958)).node;
                        else
                            bone = FindName(&self->bones[side], String(DAT_0037c9c8)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c758) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c980)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c76c) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c780) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c790) == 0) {
                        NameNode *bone;
                        if (frame == self->motions[chara][i].frames[0])
                            bone = FindName(&self->bones[side], String(DAT_0037c8f8)).node;
                        else if (frame == self->motions[chara][i].frames[1])
                            bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        else if (frame == self->motions[chara][i].frames[2])
                            bone = FindName(&self->bones[side], String(DAT_0037c8f8)).node;
                        else if (frame == self->motions[chara][i].frames[3])
                            bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c7a4) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c928)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c7b8) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c9b0)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c7c8) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c8f8)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c7d8) == 0 || CompareText(self->motions[chara][i].name, DAT_0037c7ec) == 0 || CompareText(self->motions[chara][i].name, DAT_0037c800) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c814) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c928)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c828) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c910)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c83c) == 0) {
                        if (frame == self->motions[chara][i].frames[0]) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        } else if (frame == self->motions[chara][i].frames[1]) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                            bone = FindName(&self->bones[side], String(DAT_0037c8f8)).node;
                            at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        }
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c84c) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                        bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                        at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c860) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c8f8)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    } else if (CompareText(self->motions[chara][i].name, DAT_0037c874) == 0) {
                        NameNode *bone = FindName(&self->bones[side], String(DAT_0037c958)).node;
                        Mat4 at = IDENTITY;
                        at.r3 = BoneMatrix(motion, bone->value).r3;
                        PushMatrix(&mats, at);
                    }
                    for (int k = 0; k < mats.size; k++) {
                        int texture = EffectTexture();
                        StartEffect(g_pGame->camera->id, &mats[k], texture, EFFECT_RANGE, 1.0f, 1, 0.0f);
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < self->other_motions.size; i++) {
            NameNode *id = FindName(&self->motion_ids, self->other_motions[i].name).node;
            Motion *motion = player->model->motion;
            if (id->value != MotionId(motion))
                continue;
            int frame = (int)motion->frame;
            for (int j = 0; j < self->other_motions[i].frames.size; j++) {
                if (frame == self->other_motions[i].frames[j]) {
                    MatrixList mats;
                    if (player->record->sex != 1) {
                        if (CompareText(self->other_motions[i].name, DAT_0037c888) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        } else if (CompareText(self->other_motions[i].name, DAT_0037c8a8) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c928)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        } else if (CompareText(self->other_motions[i].name, DAT_0037c8d0) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                            bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                            at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        }
                    } else {
                        if (CompareText(self->other_motions[i].name, DAT_0037c898) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c904)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        } else if (CompareText(self->other_motions[i].name, DAT_0037c8bc) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c928)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        } else if (CompareText(self->other_motions[i].name, DAT_0037c8e4) == 0) {
                            NameNode *bone = FindName(&self->bones[side], String(DAT_0037c998)).node;
                            Mat4 at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                            bone = FindName(&self->bones[side], String(DAT_0037c9a4)).node;
                            at = IDENTITY;
                            at.r3 = BoneMatrix(motion, bone->value).r3;
                            PushMatrix(&mats, at);
                        }
                    }
                    for (int k = 0; k < mats.size; k++) {
                        int texture = EffectTexture();
                        StartEffect(g_pGame->camera->id, &mats[k], texture, EFFECT_RANGE, 1.0f, 1, 0.0f);
                    }
                }
            }
        }
    }
}
