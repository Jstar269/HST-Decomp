/* HSTMATCH module=EBOOT.BIN start=0x001d630c end=0x001d688c symbol=FUN_001d630c lang=c++ */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

/* Camera, lights and ambient colour that build_view (0x2530b8) reads. */
struct ViewSetup {
    Vec4 eye;
    Vec4 target;
    char pad20[0x10];
    Vec4 dir1;
    Vec4 dir2;
    Vec4 color1;
    Vec4 color2;
    Vec4 ambient;
    void SetEye(Vec4 v) { eye = v; }
    void SetTarget(Vec4 v) { target = v; }
    void SetDir1(Vec4 v) { dir1 = v; }
    void SetDir2(Vec4 v) { dir2 = v; }
    void SetColor1(Vec4 v) { color1 = v; }
    void SetColor2(Vec4 v) { color2 = v; }
    void SetAmbient(Vec4 v) { ambient = v; }
};

struct Scene {
    char pad000[0x200];
    float fov;                          /* 0x200 */
    char pad204[0x10];
    float tanHalfFov;                   /* 0x214 */
};

struct MenuLady {
    char pad000[0x490];
    ViewSetup view;                     /* 0x490 */
};

struct CsvReader;

extern "C" {
extern void *DAT_003386c8;
extern Scene *DAT_003313c4;
extern char DAT_002c6eb8[], DAT_002c6ea0[], DAT_002c6e88[], DAT_002c6e68[], DAT_002c6e48[], DAT_002c6e28[], DAT_002c6e14[], DAT_002c6dfc[], DAT_002c6de4[], DAT_002c6dcc[], DAT_002c6db4[], DAT_002c6d9c[], DAT_002c6d84[], DAT_002c6d6c[], DAT_002c6d54[], DAT_002c6d3c[], DAT_002c6d24[], DAT_002c6d0c[], DAT_002c6cf4[], DAT_002c6ce0[], DAT_002c6ccc[], DAT_002c6cb8[];
CsvReader *FUN_0008d9a0(void *);
float FUN_000657e4(CsvReader *, char *, int);
float FUN_0000c000(float);
void FUN_002530b8(ViewSetup *, Scene *);
}

inline void setFov(Scene *scene, float fov)
{
    scene->fov = fov;
    scene->tanHalfFov = FUN_0000c000(0.008726646f * fov);
}

/* Read the menu character's camera, lights and ambient colour from the settings table and build the view. */
extern "C" void FUN_001d630c(MenuLady *self)
{
    CsvReader *csv = FUN_0008d9a0(DAT_003386c8);
    float eyeX = FUN_000657e4(csv, DAT_002c6eb8, 2);
    float eyeY = FUN_000657e4(csv, DAT_002c6ea0, 2);
    float eyeZ = FUN_000657e4(csv, DAT_002c6e88, 2);
    float targetX = FUN_000657e4(csv, DAT_002c6e68, 2);
    float targetY = FUN_000657e4(csv, DAT_002c6e48, 2);
    float targetZ = FUN_000657e4(csv, DAT_002c6e28, 2);
    float fov = FUN_000657e4(csv, DAT_002c6e14, 2);
    float dir1X = FUN_000657e4(csv, DAT_002c6dfc, 2);
    float dir1Y = FUN_000657e4(csv, DAT_002c6de4, 2);
    float dir1Z = FUN_000657e4(csv, DAT_002c6dcc, 2);
    float color1R = FUN_000657e4(csv, DAT_002c6db4, 2) / 255.0f;
    float color1G = FUN_000657e4(csv, DAT_002c6d9c, 2) / 255.0f;
    float color1B = FUN_000657e4(csv, DAT_002c6d84, 2) / 255.0f;
    float dir2X = FUN_000657e4(csv, DAT_002c6d6c, 2);
    float dir2Y = FUN_000657e4(csv, DAT_002c6d54, 2);
    float dir2Z = FUN_000657e4(csv, DAT_002c6d3c, 2);
    float color2R = FUN_000657e4(csv, DAT_002c6d24, 2) / 255.0f;
    float color2G = FUN_000657e4(csv, DAT_002c6d0c, 2) / 255.0f;
    float color2B = FUN_000657e4(csv, DAT_002c6cf4, 2) / 255.0f;
    float ambientR = FUN_000657e4(csv, DAT_002c6ce0, 2) / 255.0f;
    float ambientG = FUN_000657e4(csv, DAT_002c6ccc, 2) / 255.0f;
    float ambientB = FUN_000657e4(csv, DAT_002c6cb8, 2) / 255.0f;
    self->view.SetEye(Vec4(eyeX, eyeY, eyeZ, 1.0f));
    self->view.SetTarget(Vec4(targetX, targetY, targetZ, 1.0f));
    setFov(DAT_003313c4, fov);
    self->view.SetDir1(Vec4(dir1X, dir1Y, dir1Z, 0.0f));
    self->view.SetDir2(Vec4(dir2X, dir2Y, dir2Z, 0.0f));
    self->view.SetColor1(Vec4(color1R, color1G, color1B, 1.0f));
    self->view.SetColor2(Vec4(color2R, color2G, color2B, 1.0f));
    self->view.SetAmbient(Vec4(ambientR, ambientG, ambientB, 1.0f));
    FUN_002530b8(&self->view, DAT_003313c4);
}
