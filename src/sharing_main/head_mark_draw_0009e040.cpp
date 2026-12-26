/* HSTMATCH module=hstp_trans_main.prx start=0x0009e040 end=0x0009e534 symbol=FUN_0009e040 lang=c++ data=0x0037aa10 */
/* Reconstruction by an AI agent: port of head_mark_draw_0009bbf0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the player's model, with a fixed test camera on a black screen when the debug view is on, and the billboard over the head turned to the camera. */
#pragma exceptions off

/* The retail x is 0xbecccccc, one step short of -0.4f: a sum, not a literal. */
#define HEAD_X -0.45f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) : r(red), g(green), b(blue), a(alpha) {}
} __attribute__((aligned(4)));

struct Sprite { char pad00[0x48]; };

struct Camera {
    char pad000[0x110];
    Mat4 world;                         /* 0x110 */
    char pad150[0x1d0 - 0x150];
    Vec4 pos;                           /* 0x1d0 */
    Vec4 dir;                           /* 0x1e0 */
    Vec4 up;                            /* 0x1f0 */
};

struct BoneNames;

struct Skeleton {
    char pad00[8];
    BoneNames *names;                   /* 0x08 */
};

struct Model {
    char pad00[0x8c];
    Skeleton *skeleton;                 /* 0x8c */
};

struct MotionModel {
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Draw(Camera *camera);  /* slot 0x10 */
    char pad04[0x58 - 0x4];
    Model *model;                       /* 0x58 */
};

struct Billboard;

struct Player {
    char pad000[0x5bc];
    MotionModel *motion;                /* 0x5bc */
    char pad5c0[0x780 - 0x5c0];
    Billboard *billboard;               /* 0x780 */
};

struct Game {
    char pad00[0x3c];
    int state;                          /* 0x3c */
};

typedef void Destructor(void *, int);

extern bool DAT_003e1a51;
extern char DAT_003e1ac8, DAT_003e1b20;
extern int DAT_003e1acc[3], DAT_003e1b24[3];
extern Sprite DAT_003e1ad8;
extern Camera DAT_003e1b30;
extern Camera *DAT_003e1a54;
extern Game *DAT_003e19f0;
extern unsigned DAT_0037c440;
extern const Mat4 DAT_002cc260;

extern "C" {
Sprite *FUN_000518d4(Sprite *);
void FUN_000519d4(void *, int);
void FUN_00000f74(void *, Destructor *, void *);
void FUN_00051d38(Sprite *, float);
void FUN_00051e30(Sprite *, int, int, int, int, int, int);
void FUN_000524d0(Sprite *, Color, float, float, float, float, float);
void FUN_000522c0(Sprite *);
Camera *FUN_0005c2f8(Camera *);
void FUN_0005c688(void *, int);
void FUN_0005d3f4(Camera *, float, float, float, float);
void FUN_0005d580(Camera *, int, const Vec4 &, const Vec4 &);
void FUN_0005c8e0(Camera *);
int FUN_000b515c(Player *);
int FUN_0002fea8(BoneNames *, const char *);
Mat4 FUN_00055d60(Model *, int);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 &);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00055b64(Billboard *, const Mat4 *);
void FUN_0005ffd8(Billboard *, Camera *);
}


static inline int FindBone(Model *model, const char *name)
{
    BoneNames *names = model->skeleton->names;
    return names ? FUN_0002fea8(names, name) : -1;
}

extern "C" void FUN_0009e040(Player *self)
{
    if (DAT_003e1a51) {
        if (!DAT_003e1ac8) {
            FUN_000518d4(&DAT_003e1ad8);
            FUN_00000f74(&DAT_003e1ad8, FUN_000519d4, DAT_003e1acc);
            DAT_003e1ac8 = 1;
        }
        FUN_00051d38(&DAT_003e1ad8, 0.0f);
        FUN_00051e30(&DAT_003e1ad8, 0, 0, 480, 272, 0, 0);
        FUN_000524d0(&DAT_003e1ad8, Color(0, 0, 0, 128), 0.0f, 0.0f, 480.0f, 272.0f, 0.0f);
        FUN_000522c0(&DAT_003e1ad8);
        if (!DAT_003e1b20) {
            FUN_0005c2f8(&DAT_003e1b30);
            FUN_00000f74(&DAT_003e1b30, FUN_0005c688, DAT_003e1b24);
            DAT_003e1b20 = 1;
        }
        DAT_003e1b30.pos = Vec4(0.0f, -1.1f, 3.2f, 1.0f);
        DAT_003e1b30.dir = Vec4(0.0f, 0.0f, -1.0f, 0.0f);
        DAT_003e1b30.up = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
        FUN_0005d3f4(&DAT_003e1b30, 0.5f, 0.5f, 0.5f, 1.0f);
        FUN_0005d580(&DAT_003e1b30, 0, Vec4(-1.0f, 1.0f, -1.0f, 0.0f), Vec4(0.7f, 0.7f, 0.7f, 0.0f));
        FUN_0005d580(&DAT_003e1b30, 1, Vec4(1.0f, -1.0f, 1.0f, 0.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f));
        FUN_0005c8e0(&DAT_003e1b30);
        self->motion->Draw(&DAT_003e1b30);
        return;
    }
    if (DAT_0037c440 & 0x200) {
        if (DAT_003e19f0->state != 1) {
            self->motion->Draw(DAT_003e1a54);
            if (FUN_000b515c(self)) {
                Model *model = self->motion->model;
                if (model) {
                    Mat4 m = DAT_002cc260;
                    m.r3 = FUN_00055d60(model, FindBone(model, "Bip01Head")).r3;

                    Vec4 shift;
                    FUN_00022570(&shift, &DAT_003e1a54->world, Vec4(HEAD_X + 0.05f, HEAD_X, 0.0f, 0.0f));
                    FUN_00022440(&m.r3, &m.r3, &shift);
                    m.r2 = -DAT_003e1a54->dir;
                    FUN_00022540(&m.r2, &m.r2);
                    m.r2.w = 0.0f;
                    FUN_00022520(&m.r0, &m.r1, &m.r2);
                    FUN_00022540(&m.r0, &m.r0);
                    m.r0.w = 0.0f;
                    FUN_00022520(&m.r1, &m.r2, &m.r0);
                    m.r3 = m.r3;
                    FUN_00055b64(self->billboard, &m);
                    FUN_0005ffd8(self->billboard, DAT_003e1a54);
                }
            }
        }
    }
}
