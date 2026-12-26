/* HSTMATCH module=EBOOT.BIN start=0x000f5e5c end=0x000f6400 symbol=FUN_000f5e5c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

extern Camera *DAT_003313c4;
extern Screen DAT_00311170;
extern const Mat4 DAT_0032b1d0;
extern float DAT_002d8174, DAT_002d8178, DAT_002d817c, DAT_002d8180, DAT_002d8184, DAT_002d8188, DAT_002d818c;
extern float DAT_002d6ca0;

extern "C" {
Mat4 FUN_00055240(Model *, int);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void FUN_00050824(Screen *, Camera *);
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
void FUN_00051398(Sheet *, float);
void FUN_00051490(Sheet *, int, int, int, int, int, int);
void FUN_00051894(Sheet *, Color, float, float, float, float, float, float, float, float, float);
void FUN_0005185c(Sheet *);
int FUN_0000d530(int);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }
inline float Distance(const Vec4 &a, const Vec4 &b) { return Length(a - b); }
static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055240(model, bone).r3; }
static inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }

static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

static inline void DrawCell(Sheet *sheet, const Color &color, float u, float v, float du, float dv, float x, float y, float w, float h, float z)
{
    FUN_00051894(sheet, color, u, v, x, y, u + du, v + dv, x + w, y + h, z);
}

extern "C" void FUN_000f5e5c(BalloonSet *self)
{
    for (unsigned i = 0; i < BALLOON_COUNT; i++) {
        if (!self->balloon[i].shown)
            continue;
        Vec4 pos = BonePosition(self->balloon[i].model, self->balloon[i].bone);
        Vec4 eye;
        eye.x = DAT_003313c4->pos.x;
        eye.y = DAT_003313c4->pos.y;
        eye.z = DAT_003313c4->pos.z;
        eye.w = DAT_003313c4->pos.w;
        float distance = Distance(pos, eye);
        pos.y -= 0.5f;
        pos.w = 1.0f;
        FUN_00050824(&DAT_00311170, DAT_003313c4);
        FUN_00022548(&pos, &DAT_0032b1d0, &pos);
        if (!(pos.w > 0.0f))
            continue;
        FUN_00022498(&pos, &pos, 1.0f / pos.w);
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

        float t = Clamp((distance - DAT_002d817c) / (DAT_002d8180 - DAT_002d817c), DAT_002d8188, DAT_002d818c);
        float scale = Lerp(DAT_002d8174, DAT_002d8178, t);
        float z = pos.z + DAT_002d8184;
        pos.x -= 0.5f * (64.0f * scale);
        pos.y -= 64.0f * scale;
        pos.x += self->balloon[i].offset.x * scale;
        pos.y += self->balloon[i].offset.y * scale;
        FUN_00051398(sheet, DAT_002d6ca0);
        FUN_00051490(sheet, 0, 0, 480, 272, 0, 0);
        DrawCell(sheet, Color(128, 128, 128, alpha), u, v, 64.0f, 64.0f, pos.x, pos.y, 64.0f * scale, 64.0f * scale, z);
        int number = self->balloon[i].number;
        if (number) {
            float w = 15.0f, h = 21.0f;
            float dx = 39.0f * scale;
            float dy = 19.0f * scale;
            float nu = 321.0f + 15.0f * (float)(FUN_0000d530(number) % 5);
            float nv = 1.0f + 21.0f * (float)(FUN_0000d530(number) / 5);
            FUN_00051894(sheet, number > 0 ? Color(74, 35, 31, alpha) : Color(25, 59, 25, alpha), nu, nv, pos.x + dx, pos.y + dy,
                         nu + w, nv + h, pos.x + dx + w * scale, pos.y + dy + h * scale, z);
        }
        FUN_0005185c(sheet);
    }
}
