/* HSTMATCH module=hstp_trans_main.prx start=0x000fc33c end=0x000fcc4c symbol=FUN_000fc33c lang=c++ */
/* Reconstruction by an AI agent: port of effect_slots_draw_000f6c48.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the short-lived pictures that hang on a bone or stand at a point: projects each one, fades it in and out, sizes it by distance, shakes it, and draws it through the layout or as a cell of a sheet. */
#pragma inline_depth(8)

#define SLOT_COUNT 32

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 &operator=(const Vec4 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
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

struct Random {
    unsigned seed;
    Random(unsigned s) : seed(s) {}
    float Next()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (1.0f / 32768.0f) * (float)(seed >> 16 & 0x7fff);
    }
    float Between(float lo, float hi) { return lo + (hi - lo) * Next(); }
};

struct Model;
struct Sheet;
struct Screen;

struct Picture {
    char pad00[0x24];
    int first;                          /* 0x24 */
    int last;                           /* 0x28 */
    void Show(int n)
    {
        first = n;
        last = n;
    }
};

struct Pane {
    char pad00[0x30];
    Mat4 matrix;                        /* 0x30 */
    char pad70[8];
    float alpha;                        /* 0x78 */
    void SetScale(float x, float y, float z)
    {
        matrix.r0.x = x;
        matrix.r1.y = y;
        matrix.r2.z = z;
    }
};

struct Layout {
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Unk10();
    virtual void Draw();                /* slot 0x14 */
};

/* One kind of picture. */
struct Kind {
    float fade_out;                     /* 0x00 added to the common value */
    float fade_in;                      /* 0x04 */
    float shake;                        /* 0x08 */
    int unk0c;
    float x, y, z;                      /* 0x10 offset on the screen */
    float unk1c;
    int frames;                         /* 0x20 */
    int interval;                       /* 0x24 */
    unsigned char loop;                 /* 0x28 */
};

struct Slot {
    unsigned char used;                 /* 0x00 */
    int kind;                           /* 0x04 */
    int sheet;                          /* 0x08 */
    Model *model;                       /* 0x0c null: stands at pos */
    int bone;                           /* 0x10 */
    char pad14[0xc];
    Vec4 pos;                           /* 0x20 */
    int time;                           /* 0x30 counts down */
    int duration;                       /* 0x34 */
    int seed;                           /* 0x38 */
    char pad3c[4];
};

struct SlotSet {
    Layout *layout;                     /* 0x000 */
    Sheet **sheets;                     /* 0x004 */
    char pad008[8];
    int unk10;                          /* 0x010 */
    Pane *pane;                         /* 0x014 */
    Picture *info;                      /* 0x018 */
    Picture *ground;                    /* 0x01c */
    int info_first;                     /* 0x020 */
    int ground_first;                   /* 0x024 */
    char pad028[8];
    Slot slot[SLOT_COUNT];              /* 0x030 */
    Kind **kinds;                       /* 0x830 */
    char pad834[8];
    float life;                         /* 0x83c */
    float fade_out;                     /* 0x840 */
    float fade_in;                      /* 0x844 */
    float size;                         /* 0x848 */
    float near_scale;                   /* 0x84c */
    float far_scale;                    /* 0x850 */
    float near_distance;                /* 0x854 */
    float far_distance;                 /* 0x858 */
    int kinds_per_sheet;                /* 0x85c */
    float sheet_w, sheet_h;             /* 0x860 */
    float cell_w, cell_h;               /* 0x868 */
    unsigned char use_depth;            /* 0x870 */
};

struct Camera {
    char pad000[0x1d0];
    Vec4 pos;                           /* 0x1d0 */
};

extern Camera *DAT_003da704;
extern Screen DAT_003ba4b0;
extern const Mat4 DAT_003d4510;
extern float DAT_0037ef68, DAT_0037ef6c;
extern short DAT_0037ef70;
extern int DAT_0037ef74, DAT_0037ef78, DAT_0037ef7c, DAT_0037ef80, DAT_0037ef84, DAT_0037ef88, DAT_0037ef8c;

extern "C" {
Mat4 FUN_00055d60(Model *, int);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_00051138(Screen *, Camera *);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_001090f4(Layout *, short);
void FUN_00108dac(Layout *);
void FUN_00051d38(Sheet *, float);
void FUN_00051e30(Sheet *, int, int, int, int, int, int);
void FUN_00052354(Sheet *, Color, float, float, float, float, float, float, float, float, float);
void FUN_000522c0(Sheet *);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline float Distance(const Vec4 &a, const Vec4 &b) { return Length(a - b); }
static inline Vec4 BonePosition(Model *model, int bone) { return FUN_00055d60(model, bone).r3; }
static inline float Clamp(float v, const float &lo, const float &hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float Clamp(float v, const int &lo, const int &hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline void Limit(float &r, float v, const int &lo, const int &hi)
{
    if (v < lo)
        r = lo;
    else
        r = v > hi ? hi : v;
}
static inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }


extern "C" void FUN_000fc33c(SlotSet *self)
{
    for (unsigned i = 0; i < SLOT_COUNT; i++) {
        if (!self->slot[i].used)
            continue;
        int kind = self->slot[i].kind;
        Vec4 pos;
        if (self->slot[i].model)
            pos = FUN_00055d60(self->slot[i].model, self->slot[i].bone).r3;
        else
            pos = self->slot[i].pos;
        Vec4 eye;
        eye = DAT_003da704->pos;
        float distance = Distance(pos, eye);
        pos.w = 1.0f;
        FUN_00051138(&DAT_003ba4b0, DAT_003da704);
        FUN_00022570(&pos, &DAT_003d4510, &pos);
        if (!(pos.w > 0.0f))
            continue;
        FUN_000224c0(&pos, &pos, 1.0f / pos.w);
        pos.x -= 1808.0f;
        pos.y -= 1912.0f;
        float w = self->cell_w, h = self->cell_h;
        float alpha = 1.0f;
        float dx = 0.5f * w * self->size, dy = h * self->size;
        Kind *k = self->kinds[kind];
        float ox = k->x, oy = k->y, depth = k->z;
        pos.x -= dx - ox;
        pos.y -= dy - oy;
        if (!(-64.0f < pos.x && pos.x < 544.0f && -64.0f < pos.y && pos.y < 336.0f))
            continue;

        float fade_in = self->fade_in + k->fade_in;
        float fade_out = self->fade_out + k->fade_out;
        if (self->slot[i].time < fade_in && fade_in > 0.0f)
            alpha *= self->slot[i].time / fade_in;
        else if (self->slot[i].time > self->slot[i].duration - fade_out && fade_out > 0.0f)
            alpha *= (self->slot[i].duration - self->slot[i].time) / fade_out;

        float t = Clamp((distance - self->near_distance) / (self->far_distance - self->near_distance), DAT_0037ef68, DAT_0037ef6c);
        float u, v, z, size;
        size = self->size * Lerp(self->near_scale, self->far_scale, t);
        float shake = k->shake;
        if (shake > 0.0f) {
            Random random(self->slot[i].seed + i);
            pos.x -= shake * random.Between(-0.5f, 0.5f);
            pos.y -= shake * random.Between(0.0f, 1.0f);
            size *= random.Between(0.8f, 1.2f);
        }

        if (self->layout) {
            self->info->Show(self->info_first + kind);
            self->ground->Show(self->ground_first + self->slot[i].sheet);
            self->pane->matrix.r0.x = size;
            self->pane->matrix.r1.y = size;
            self->pane->matrix.r2.z = 1.0f;
            self->pane->matrix.r3 = pos;
            self->pane->alpha = alpha;
            if (self->use_depth)
                FUN_001090f4(self->layout, (short)Clamp(pos.z + depth, DAT_0037ef74, DAT_0037ef78));
            else
                FUN_001090f4(self->layout, DAT_0037ef70);
            FUN_00108dac(self->layout);
            if (self->use_depth)
                FUN_001090f4(self->layout, (short)Clamp(pos.z + depth, DAT_0037ef7c, DAT_0037ef80));
            else
                FUN_001090f4(self->layout, DAT_0037ef70);
            self->layout->Draw();
        } else {
            Sheet *sheet = self->sheets[self->slot[i].sheet];
            Limit(z, pos.z + depth, DAT_0037ef84, DAT_0037ef88);
            Kind *anim = self->kinds[kind];
            int interval = anim->interval;
            if (anim->frames > 1) {
                int frame = (self->slot[i].duration - self->slot[i].time) / interval;
                if (anim->loop)
                    kind += frame % anim->frames;
                else
                    kind += Clamp(frame, DAT_0037ef8c, anim->frames - 1);
            }
            int columns = (int)(self->sheet_w / self->cell_w);
            u = w * (float)(kind % columns);
            v = h * (float)(kind / columns);
            FUN_00051d38(sheet, (float)self->unk10);
            FUN_00051e30(sheet, 0, 0, 480, 272, 0, 0);
            FUN_00052354(sheet, Color(128, 128, 128, (unsigned)(128.0f * alpha)), u, v, pos.x, pos.y, u + w, v + h, pos.x + w * size, pos.y + h * size, (float)(int)z);
            FUN_000522c0(sheet);
        }
    }
}
