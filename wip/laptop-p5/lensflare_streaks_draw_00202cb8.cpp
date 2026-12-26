/* HSTMATCH module=EBOOT.BIN start=0x00202cb8 end=0x002033a8 symbol=FUN_00202cb8 lang=c++ helpers=FUN_002028d8@0x002028d8-0x00202a68 */
/* Reconstruction by an AI agent from the disassembly (types from lensflare_init_002021d4.cpp and angle_table_fill_00202aec.c); exact match verified; names and types await human review. */
enum { FLARE_MAX = 12, STREAK_MAX = 20 };

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
    unsigned Word() const { return *(const unsigned *)this; }
};

struct Vec4 {
    float x, y, z, w;
};

/* Values at the angle + 90 degrees, the angle and the angle - 90 degrees. */
struct Side {
    float a, b, c;
};

struct Flare {
    int state;             /* 0x00 */
    float value;           /* 0x04 */
    unsigned char color[4]; /* 0x08 */
    int unk0c;             /* 0x0c */
};

struct Canvas;

struct LensFlare {
    char pad000[0x10];
    float phase;           /* 0x010 */
    int count;             /* 0x014 */
    char pad018[8];
    Flare flare[FLARE_MAX]; /* 0x020 */
    char pad0e0[8];
    unsigned char bright[4]; /* 0x0e8 */
    unsigned char dark[4]; /* 0x0ec */
    unsigned char color[4]; /* 0x0f0 */
    char pad0f4[4];
    int streaks;           /* 0x0f8 */
    float length[STREAK_MAX]; /* 0x0fc random */
    float stretch[STREAK_MAX]; /* 0x14c */
    Side dirY[STREAK_MAX]; /* 0x19c */
    Side dirX[STREAK_MAX]; /* 0x28c */
    float ratio;           /* 0x37c */
    float slopeMax;        /* 0x380 */
    float slopeMin;        /* 0x384 */
    float slopeNow;        /* 0x388 */
    float slope;           /* 0x38c */
    char pad390[0x4dc - 0x390];
    float valueMax;        /* 0x4dc */
    float valueMin;        /* 0x4e0 */
    char pad4e4[0x524 - 0x4e4];
    Canvas *canvas;        /* 0x524 */
};

#define SCREEN_X (240.0f - 2048.0f)
#define SCREEN_Y (136.0f - 2048.0f)
#define DEPTH 65280.0f
#define TWO_PI 6.2831855f

extern "C" {
extern float DAT_002ef1d4;              /* strength of the streaks, 1 */
extern float DAT_0032b190, DAT_0032b1a4;
float sqrtf(float);
float FUN_0000c6dc(float, float);       /* atan2f */
void FUN_00051398(Canvas *, float);
void FUN_00051490(Canvas *, int, int, int, int, int, int);
void FUN_0005185c(Canvas *);
void FUN_00052154(Canvas *, unsigned, float, float, float, float, float, float, float, float, float, unsigned, unsigned);
}

static inline int Abs(int v)
{
    return v < 0 ? -v : v;
}

/* Mixes the colour and the lengths for the height of the light (the function in front of this one in the program). */
extern "C" void FUN_002028d8(LensFlare *self)
{
    float t = self->phase;
    int k = (int)(162.97466172610083 * t);
    float s = (float)(t / 1.5707963267948966);
    self->color[0] = self->dark[0] + k * (self->bright[0] - self->dark[0]) / 256;
    self->color[1] = self->dark[1] + k * (self->bright[1] - self->dark[1]) / 256;
    self->color[2] = self->dark[2] + k * (self->bright[2] - self->dark[2]) / 256;
    self->slopeNow = self->slopeMin + s * (self->slopeMax - self->slopeMin);
    float g = self->valueMin + s * (self->valueMax - self->valueMin);
    for (int i = 0; i < self->count; i++) {
        if (self->flare[i].state == 6)
            self->flare[i].value = g;
    }
}

/* Draws the streaks around the light of a lens flare; the ones that point away from the middle of the screen are longer. */
extern "C" void FUN_00202cb8(LensFlare *self, int index, int alpha, const Vec4 *at, float size)
{
    Vec4 pos = *at;
    if (DAT_002ef1d4 == 0.0f)
        return;
    int dx = (int)(pos.x - 2048.0f);
    int dy = (int)(pos.y - 2048.0f);
    float distance = sqrtf((float)(dx * dx + dy * dy));
    if (distance > 226.0f)
        distance = 226.0f;
    float angle = (float)(3.14159265358979323846 + FUN_0000c6dc((float)dy, (float)dx));
    if (angle < 0.0f)
        angle += TWO_PI;
    else if (angle > TWO_PI)
        angle -= TWO_PI;
    int away = (int)(angle * self->streaks / TWO_PI);
    for (int i = 0; i < self->streaks; i++) {
        int d = i - away;
        self->stretch[i] = 1.0f;
        if (d > self->streaks / 2)
            d -= self->streaks;
        else if (d < -self->streaks / 2)
            d += self->streaks;
        int near = self->streaks / 2 - Abs(d);
        if (near > 0)
            self->stretch[i] += near * distance / (self->slope * (self->streaks / 2));
    }
    Color outer(0, 0, 0, 0);
    Color inner(self->color[0] * self->flare[index].color[0] / 255, self->color[1] * self->flare[index].color[1] / 255,
                self->color[2] * self->flare[index].color[2] / 255, (int)(alpha * DAT_002ef1d4));
    float scaleX = DAT_0032b190 / 410.29f;
    float scaleY = DAT_0032b1a4 / 410.29f;
    size = size / 2.0f / 2.0f;
    float ratio = (float)(self->ratio * (0.2f + 0.8f * self->phase / 1.5707963267948966));
    float centerX = pos.x + SCREEN_X;
    float centerY = pos.y + SCREEN_Y;
    FUN_00051398(self->canvas, 0.0f);
    FUN_00051490(self->canvas, 0, 0, 480, 272, 0, 0);
    float lastX, lastY, sideX, sideY;
    for (int i = 0; i < self->streaks; i++) {
        float length = DAT_002ef1d4 * (size * (self->length[i] * self->stretch[i]));
        if (length * scaleX > 1024.0f)
            length = 1024.0f / scaleX;
        float width = length / ratio;
        if (width > size / 2.0f)
            width = size / 2.0f;
        float x0 = pos.x + (float)(int)(scaleX * (self->dirX[i].a * width)) + SCREEN_X;
        float y0 = pos.y + (float)(int)(scaleY * (self->dirY[i].a * width)) + SCREEN_Y;
        float x1 = pos.x + (float)(int)(scaleX * (self->dirX[i].b * length)) + SCREEN_X;
        float y1 = pos.y + (float)(int)(scaleY * (self->dirY[i].b * length)) + SCREEN_Y;
        float x2 = pos.x + (float)(int)(scaleX * (self->dirX[i].c * width)) + SCREEN_X;
        float y2 = pos.y + (float)(int)(scaleY * (self->dirY[i].c * width)) + SCREEN_Y;
        if (i > 0) {
            FUN_00052154(self->canvas, outer.Word(), lastX, lastY, DEPTH, sideX, sideY, DEPTH, x0, y0, DEPTH,
                         outer.Word(), outer.Word());
            FUN_00052154(self->canvas, outer.Word(), sideX, sideY, DEPTH, x0, y0, DEPTH, x1, y1, DEPTH, outer.Word(),
                         outer.Word());
        }
        FUN_00052154(self->canvas, outer.Word(), x0, y0, DEPTH, centerX, centerY, DEPTH, x1, y1, DEPTH, inner.Word(),
                     outer.Word());
        FUN_00052154(self->canvas, inner.Word(), centerX, centerY, DEPTH, x1, y1, DEPTH, x2, y2, DEPTH, outer.Word(),
                     outer.Word());
        lastX = x1;
        lastY = y1;
        sideX = x2;
        sideY = y2;
    }
    FUN_0005185c(self->canvas);
}
