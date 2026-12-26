/* HSTMATCH module=hstp_trans_main.prx start=0x000fb550 end=0x000fbaf4 symbol=FUN_000fb550 lang=c++ */
/* Reconstruction by an AI agent: port of emote_draw_000f5e5c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the balloons over the characters' heads: a picture from the sheet (kind 16 is animated), smaller with the distance to the camera, faded in and out, with an optional digit. */
#pragma inline_depth(8)

#define BALLOON_COUNT 16
#define KIND_ANIMATED 16
#define KIND_SOLID 17
#define FADE_FRAMES 5

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
} __attribute__((aligned(4)));

struct Model;

struct Sheet { char pad00[0x48]; };

struct Balloon {
    unsigned char shown;                /* 0x00 */
    int kind;                           /* 0x04 picture on the sheet */
    Model *model;                       /* 0x08 */
    int bone;                           /* 0x0c */
    int time;                           /* 0x10 */
    int duration;                       /* 0x14 */
    Vec4 offset;                        /* 0x20 from the bone, in pixels */
    int number;                         /* 0x30 0: no digit */
};

struct BalloonSet {
    int unk00;
    Sheet still;                        /* 0x04 */
    Sheet animated;                     /* 0x4c */
    char pad94[0xc];
    Balloon balloon[BALLOON_COUNT];     /* 0xa0 */
};

struct Camera {
    char pad000[0x1d0];
    Vec4 pos;                           /* 0x1d0 */
};

struct Screen;

extern Camera *DAT_003da704;
extern Screen DAT_003ba4b0;
extern const Mat4 DAT_003d4510;
extern float DAT_0037ef4c, DAT_0037ef50, DAT_0037ef54, DAT_0037ef58, DAT_0037ef5c, DAT_0037ef60, DAT_0037ef64;
extern float DAT_0037da78;

extern "C" {
Mat4 FUN_00055d60(Model *, int);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_00051138(Screen *, Camera *);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00051d38(Sheet *, float);
void FUN_00051e30(Sheet *, int, int, int, int, int, int);
void FUN_00052354(Sheet *, Color, float, float, float, float, float, float, float, float, float);
void FUN_000522c0(Sheet *);
int FUN_0000d548(int);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline float Distance(const Vec4 &a, const Vec4 &b) { return Length(a - b); }
static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055d60(model, bone).r3; }
static inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }

static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

static inline void DrawCell(Sheet *sheet, const Color &color, float u, float v, float du, float dv, float x, float y, float w, float h, float z)
{
    FUN_00052354(sheet, color, u, v, x, y, u + du, v + dv, x + w, y + h, z);
}

extern "C" void FUN_000fb550(BalloonSet *self)
{
    for (unsigned i = 0; i < BALLOON_COUNT; i++) {
        if (!self->balloon[i].shown)
            continue;
        Vec4 pos = BonePosition(self->balloon[i].model, self->balloon[i].bone);
        Vec4 eye;
        eye.x = DAT_003da704->pos.x;
        eye.y = DAT_003da704->pos.y;
        eye.z = DAT_003da704->pos.z;
        eye.w = DAT_003da704->pos.w;
        float distance = Distance(pos, eye);
        pos.y -= 0.5f;
        pos.w = 1.0f;
        FUN_00051138(&DAT_003ba4b0, DAT_003da704);
        FUN_00022570(&pos, &DAT_003d4510, &pos);
        if (!(pos.w > 0.0f))
            continue;
        FUN_000224c0(&pos, &pos, 1.0f / pos.w);
        pos.x -= 1808.0f;
        pos.y -= 1912.0f;

        Sheet *sheet;
        if (self->balloon[i].kind != KIND_ANIMATED)
            sheet = &self->still;
        else
            sheet = &self->animated;
        int alpha = 128;
        float u, v;
        if (self->balloon[i].kind != KIND_ANIMATED) {
            u = 64.0f * (float)(self->balloon[i].kind % 8);
            v = 64.0f * (float)(self->balloon[i].kind / 8);
        } else {
            u = 64.0f * (float)((3000 - self->balloon[i].time) / 2 % 7);
            v = 0.0f;
        }
        if (self->balloon[i].time < FADE_FRAMES)
            alpha *= (float)self->balloon[i].time / 5.0f;
        else if (self->balloon[i].time > self->balloon[i].duration - FADE_FRAMES)
            alpha *= (float)(self->balloon[i].duration - self->balloon[i].time) / 5.0f;
        if (self->balloon[i].kind == KIND_SOLID)
            alpha = 128;

        float t = Clamp((distance - DAT_0037ef54) / (DAT_0037ef58 - DAT_0037ef54), DAT_0037ef60, DAT_0037ef64);
        float scale = Lerp(DAT_0037ef4c, DAT_0037ef50, t);
        float z = pos.z + DAT_0037ef5c;
        pos.x -= 0.5f * (64.0f * scale);
        pos.y -= 64.0f * scale;
        pos.x += self->balloon[i].offset.x * scale;
        pos.y += self->balloon[i].offset.y * scale;
        FUN_00051d38(sheet, DAT_0037da78);
        FUN_00051e30(sheet, 0, 0, 480, 272, 0, 0);
        DrawCell(sheet, Color(128, 128, 128, alpha), u, v, 64.0f, 64.0f, pos.x, pos.y, 64.0f * scale, 64.0f * scale, z);
        int number = self->balloon[i].number;
        if (number) {
            float w = 15.0f, h = 21.0f;
            float dx = 39.0f * scale;
            float dy = 19.0f * scale;
            float nu = 321.0f + 15.0f * (float)(FUN_0000d548(number) % 5);
            float nv = 1.0f + 21.0f * (float)(FUN_0000d548(number) / 5);
            FUN_00052354(sheet, number > 0 ? Color(74, 35, 31, alpha) : Color(25, 59, 25, alpha), nu, nv, pos.x + dx, pos.y + dy,
                         nu + w, nv + h, pos.x + dx + w * scale, pos.y + dy + h * scale, z);
        }
        FUN_000522c0(sheet);
    }
}
