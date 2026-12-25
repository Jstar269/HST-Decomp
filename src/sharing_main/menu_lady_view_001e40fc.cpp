/* HSTMATCH module=hstp_trans_main.prx start=0x001e40fc end=0x001e467c symbol=FUN_001e40fc lang=c++ */
/* Hand-written reconstruction: port of menu_lady_view_001d630c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern void *DAT_003e1a08;
extern Scene *DAT_003da704;
extern char DAT_002d729c[], DAT_002d7284[], DAT_002d726c[], DAT_002d724c[], DAT_002d722c[], DAT_002d720c[], DAT_002d71f8[], DAT_002d71e0[], DAT_002d71c8[], DAT_002d71b0[], DAT_002d7198[], DAT_002d7180[], DAT_002d7168[], DAT_002d7150[], DAT_002d7138[], DAT_002d7120[], DAT_002d7108[], DAT_002d70f0[], DAT_002d70d8[], DAT_002d70c4[], DAT_002d70b0[], DAT_002d709c[];
CsvReader *FUN_0008f17c(void *);
float FUN_00066bb0(CsvReader *, char *, int);
float FUN_0000c018(float);
void FUN_0026340c(ViewSetup *, Scene *);
}

inline void setFov(Scene *scene, float fov)
{
    scene->fov = fov;
    scene->tanHalfFov = FUN_0000c018(0.008726646f * fov);
}

/* Read the menu character's camera, lights and ambient colour from the settings table and build the view. */
extern "C" void FUN_001e40fc(MenuLady *self)
{
    CsvReader *csv = FUN_0008f17c(DAT_003e1a08);
    float eyeX = FUN_00066bb0(csv, DAT_002d729c, 2);
    float eyeY = FUN_00066bb0(csv, DAT_002d7284, 2);
    float eyeZ = FUN_00066bb0(csv, DAT_002d726c, 2);
    float targetX = FUN_00066bb0(csv, DAT_002d724c, 2);
    float targetY = FUN_00066bb0(csv, DAT_002d722c, 2);
    float targetZ = FUN_00066bb0(csv, DAT_002d720c, 2);
    float fov = FUN_00066bb0(csv, DAT_002d71f8, 2);
    float dir1X = FUN_00066bb0(csv, DAT_002d71e0, 2);
    float dir1Y = FUN_00066bb0(csv, DAT_002d71c8, 2);
    float dir1Z = FUN_00066bb0(csv, DAT_002d71b0, 2);
    float color1R = FUN_00066bb0(csv, DAT_002d7198, 2) / 255.0f;
    float color1G = FUN_00066bb0(csv, DAT_002d7180, 2) / 255.0f;
    float color1B = FUN_00066bb0(csv, DAT_002d7168, 2) / 255.0f;
    float dir2X = FUN_00066bb0(csv, DAT_002d7150, 2);
    float dir2Y = FUN_00066bb0(csv, DAT_002d7138, 2);
    float dir2Z = FUN_00066bb0(csv, DAT_002d7120, 2);
    float color2R = FUN_00066bb0(csv, DAT_002d7108, 2) / 255.0f;
    float color2G = FUN_00066bb0(csv, DAT_002d70f0, 2) / 255.0f;
    float color2B = FUN_00066bb0(csv, DAT_002d70d8, 2) / 255.0f;
    float ambientR = FUN_00066bb0(csv, DAT_002d70c4, 2) / 255.0f;
    float ambientG = FUN_00066bb0(csv, DAT_002d70b0, 2) / 255.0f;
    float ambientB = FUN_00066bb0(csv, DAT_002d709c, 2) / 255.0f;
    self->view.SetEye(Vec4(eyeX, eyeY, eyeZ, 1.0f));
    self->view.SetTarget(Vec4(targetX, targetY, targetZ, 1.0f));
    setFov(DAT_003da704, fov);
    self->view.SetDir1(Vec4(dir1X, dir1Y, dir1Z, 0.0f));
    self->view.SetDir2(Vec4(dir2X, dir2Y, dir2Z, 0.0f));
    self->view.SetColor1(Vec4(color1R, color1G, color1B, 1.0f));
    self->view.SetColor2(Vec4(color2R, color2G, color2B, 1.0f));
    self->view.SetAmbient(Vec4(ambientR, ambientG, ambientB, 1.0f));
    FUN_0026340c(&self->view, DAT_003da704);
}
