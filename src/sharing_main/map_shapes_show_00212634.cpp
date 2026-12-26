/* HSTMATCH module=hstp_trans_main.prx start=0x00212634 end=0x00212978 symbol=FUN_00212634 lang=c++ */
/* Reconstruction by an AI agent: port of map_shapes_show_00203dcc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Projects one mark of the map to the screen and draws it as a filled shape, an outline or an icon. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));
struct Mat4 { Vec4 r[4]; };

enum { KIND_OUTLINE = 6 };

struct Mark {
    float distance;             /* 0x1c */
    int kind;                   /* 0x20 */
    float scale;                /* 0x24 */
    int unk0c;
};

struct Map {
    char pad000[0x1c];
    Mark marks[(0x388 - 0x1c) / 16];
    char pad37c[0x388 - 0x37c];
    float height;               /* 0x388 */
    char pad38c[0x4f0 - 0x38c];
    Vec4 dir;                   /* 0x4f0 */
    Vec4 origin;                /* 0x500 */
    float nearScale;            /* 0x510 */
    char pad514[4];
    int left;                   /* 0x518 */
    int right;                  /* 0x51c */
};

extern "C" {
extern const Mat4 DAT_002cc260;         /* unit matrix */
extern Mat4 DAT_003d4510;               /* world to screen */
extern int DAT_003972cc;
float FUN_0000ce54(float base, float exponent);
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224e0(Vec4 *out, const Vec4 *v, float s);
void FUN_00022570(Vec4 *out, const Mat4 *m, const Vec4 *v);
void FUN_00022598(Mat4 *out, const Mat4 *a, const Mat4 *b);
void FUN_00211520(Map *, int mark, float scale, int middle, const Vec4 *at);
void FUN_00211c10(Map *, int mark, float scale, int middle, const Vec4 *at);
void FUN_00211ee8(Map *, int mark, float scale, int alpha, const Vec4 *at);
}

static inline int Min(const int &a, const int &b) { return b > a ? a : b; }

extern "C" void FUN_00212634(Map *self, int index, int filled)
{
    Mat4 world = DAT_002cc260;
    FUN_000224e0(&world.r[3], &self->dir, self->marks[index].distance);
    FUN_00022440(&world.r[3], &world.r[3], &self->origin);
    world.r[3].w = 1.0f;
    Vec4 zero(0.0f, 0.0f, 0.0f, 1.0f);
    float scale = self->marks[index].scale * (1.0f - (1.0f - self->nearScale) * self->marks[index].distance);
    Vec4 at;
    Mat4 m;
    Mat4 view;
    const Vec4 *from = DAT_003d4510.r;
    for (int i = 0; i < 4; i++)
        view.r[i] = from[i];
    FUN_00022598(&m, &view, &world);
    FUN_00022570(&at, &m, &zero);
    at.x /= at.w;
    at.y /= at.w;
    if (self->marks[index].kind == KIND_OUTLINE) {
        if (filled)
            FUN_00211c10(self, index, scale, (self->left + self->right) / 2, &at);
        else
            FUN_00211520(self, index, scale * self->height / self->marks[index].scale / 2.0f, (self->left + self->right) / 2, &at);
    } else {
        FUN_00211ee8(self, index, scale, (int)(128.0f * FUN_0000ce54((float)Min(DAT_003972cc, self->right) / 68.0f, 0.5f)), &at);
    }
}
