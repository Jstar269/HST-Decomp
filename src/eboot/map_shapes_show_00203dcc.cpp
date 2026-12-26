/* HSTMATCH module=EBOOT.BIN start=0x00203dcc end=0x00204110 symbol=FUN_00203dcc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern const Mat4 DAT_002bc410;         /* unit matrix */
extern Mat4 DAT_0032b1d0;               /* world to screen */
extern int DAT_002ef1d8;
float FUN_0000ce3c(float base, float exponent);
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224b8(Vec4 *out, const Vec4 *v, float s);
void FUN_00022548(Vec4 *out, const Mat4 *m, const Vec4 *v);
void FUN_00022570(Mat4 *out, const Mat4 *a, const Mat4 *b);
void FUN_00202cb8(Map *, int mark, float scale, int middle, const Vec4 *at);
void FUN_002033a8(Map *, int mark, float scale, int middle, const Vec4 *at);
void FUN_00203680(Map *, int mark, float scale, int alpha, const Vec4 *at);
}

static inline int Min(const int &a, const int &b) { return b > a ? a : b; }

extern "C" void FUN_00203dcc(Map *self, int index, int filled)
{
    Mat4 world = DAT_002bc410;
    FUN_000224b8(&world.r[3], &self->dir, self->marks[index].distance);
    FUN_00022418(&world.r[3], &world.r[3], &self->origin);
    world.r[3].w = 1.0f;
    Vec4 zero(0.0f, 0.0f, 0.0f, 1.0f);
    float scale = self->marks[index].scale * (1.0f - (1.0f - self->nearScale) * self->marks[index].distance);
    Vec4 at;
    Mat4 m;
    Mat4 view;
    const Vec4 *from = DAT_0032b1d0.r;
    for (int i = 0; i < 4; i++)
        view.r[i] = from[i];
    FUN_00022570(&m, &view, &world);
    FUN_00022548(&at, &m, &zero);
    at.x /= at.w;
    at.y /= at.w;
    if (self->marks[index].kind == KIND_OUTLINE) {
        if (filled)
            FUN_002033a8(self, index, scale, (self->left + self->right) / 2, &at);
        else
            FUN_00202cb8(self, index, scale * self->height / self->marks[index].scale / 2.0f, (self->left + self->right) / 2, &at);
    } else {
        FUN_00203680(self, index, scale, (int)(128.0f * FUN_0000ce3c((float)Min(DAT_002ef1d8, self->right) / 68.0f, 0.5f)), &at);
    }
}
