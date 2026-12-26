/* HSTMATCH module=EBOOT.BIN start=0x0009bbf0 end=0x0009c0e4 symbol=FUN_0009bbf0 lang=c++ data=0x002d45a0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

extern bool DAT_00338711;
extern char DAT_0033877d, DAT_003387d4;
extern int DAT_00338780[3], DAT_003387d8[3];
extern Sprite DAT_0033878c;
extern Camera DAT_003387f0;
extern Camera *DAT_00338714;
extern Game *DAT_003386b0;
extern unsigned DAT_002d5ab0;
extern const Mat4 DAT_002bc410;

extern "C" {
Sprite *FUN_00050fc0(Sprite *);
void FUN_000510c0(void *, int);
void FUN_00000f74(void *, Destructor *, void *);
void FUN_00051398(Sprite *, float);
void FUN_00051490(Sprite *, int, int, int, int, int, int);
void FUN_00051a10(Sprite *, Color, float, float, float, float, float);
void FUN_0005185c(Sprite *);
Camera *FUN_0005b670(Camera *);
void FUN_0005ba00(void *, int);
void FUN_0005c76c(Camera *, float, float, float, float);
void FUN_0005c854(Camera *, int, const Vec4 &, const Vec4 &);
void FUN_0005bc58(Camera *);
int FUN_000b2144(Player *);
int FUN_0002fe80(BoneNames *, const char *);
Mat4 FUN_00055240(Model *, int);
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 &);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
Vec4 *FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00055044(Billboard *, const Mat4 *);
void FUN_0005f1e8(Billboard *, Camera *);
}


static inline int FindBone(Model *model, const char *name)
{
    BoneNames *names = model->skeleton->names;
    return names ? FUN_0002fe80(names, name) : -1;
}

extern "C" void FUN_0009bbf0(Player *self)
{
    if (DAT_00338711) {
        if (!DAT_0033877d) {
            FUN_00050fc0(&DAT_0033878c);
            FUN_00000f74(&DAT_0033878c, FUN_000510c0, DAT_00338780);
            DAT_0033877d = 1;
        }
        FUN_00051398(&DAT_0033878c, 0.0f);
        FUN_00051490(&DAT_0033878c, 0, 0, 480, 272, 0, 0);
        FUN_00051a10(&DAT_0033878c, Color(0, 0, 0, 128), 0.0f, 0.0f, 480.0f, 272.0f, 0.0f);
        FUN_0005185c(&DAT_0033878c);
        if (!DAT_003387d4) {
            FUN_0005b670(&DAT_003387f0);
            FUN_00000f74(&DAT_003387f0, FUN_0005ba00, DAT_003387d8);
            DAT_003387d4 = 1;
        }
        DAT_003387f0.pos = Vec4(0.0f, -1.1f, 3.2f, 1.0f);
        DAT_003387f0.dir = Vec4(0.0f, 0.0f, -1.0f, 0.0f);
        DAT_003387f0.up = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
        FUN_0005c76c(&DAT_003387f0, 0.5f, 0.5f, 0.5f, 1.0f);
        FUN_0005c854(&DAT_003387f0, 0, Vec4(-1.0f, 1.0f, -1.0f, 0.0f), Vec4(0.7f, 0.7f, 0.7f, 0.0f));
        FUN_0005c854(&DAT_003387f0, 1, Vec4(1.0f, -1.0f, 1.0f, 0.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f));
        FUN_0005bc58(&DAT_003387f0);
        self->motion->Draw(&DAT_003387f0);
        return;
    }
    if (DAT_002d5ab0 & 0x200) {
        if (DAT_003386b0->state != 1) {
            self->motion->Draw(DAT_00338714);
            if (FUN_000b2144(self)) {
                Model *model = self->motion->model;
                if (model) {
                    Mat4 m = DAT_002bc410;
                    m.r3 = FUN_00055240(model, FindBone(model, "Bip01Head")).r3;

                    Vec4 shift;
                    FUN_00022548(&shift, &DAT_00338714->world, Vec4(HEAD_X + 0.05f, HEAD_X, 0.0f, 0.0f));
                    FUN_00022418(&m.r3, &m.r3, &shift);
                    m.r2 = -DAT_00338714->dir;
                    FUN_00022518(&m.r2, &m.r2);
                    m.r2.w = 0.0f;
                    FUN_000224f8(&m.r0, &m.r1, &m.r2);
                    FUN_00022518(&m.r0, &m.r0);
                    m.r0.w = 0.0f;
                    FUN_000224f8(&m.r1, &m.r2, &m.r0);
                    m.r3 = m.r3;
                    FUN_00055044(self->billboard, &m);
                    FUN_0005f1e8(self->billboard, DAT_00338714);
                }
            }
        }
    }
}
