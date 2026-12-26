/* HSTMATCH module=EBOOT.BIN start=0x000ffdb4 end=0x001004f4 symbol=FUN_000ffdb4 lang=c++ data=0x002d8a30 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Draws one chip of a sheet: transforms its two corners, tints it, looks up its texture rectangle (a missing chip is reported once and hidden), applies the flips and quarter turns, and emits it into the shared or the sheet's own list, clipped if asked. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define GE_SCISSOR1 0xd4000000U
#define GE_SCISSOR2 0xd5000000U
#define FULL_SCISSOR2 (GE_SCISSOR2 | (0x110 << 10) | 0x1e0)

enum {
    CHIP_HIDDEN = 3,
    CHIP_MISSING = 2,
    CHIP_CLIP_FIRST = 0x200,
    CHIP_CLIP = 0x600,
    CHIP_TURN_LEFT = 0x800,
    CHIP_TURN_RIGHT = 0x1000,
    CHIP_FLIP_BOTH = 0x2000,
    CHIP_FLIP_Y = 0x4000,
    CHIP_FLIP_X = 0x8000,
    CHIP_CHANGED = 0xf800
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Sprite { char pad00[0x48]; };

struct ClipRect { short x1, y1, x2, y2; };

struct Chip;
struct SharedList;

extern "C" {
void FUN_00051478(SharedList *list, u32 command);
}

struct ChipOwner {
    virtual void Unk08();
    virtual void Unk0c();
    virtual void SetHidden(int hidden); /* slot 0x10 */
};

struct Chip {
    u32 color;                          /* 0x00 */
    short x1, y1;                       /* 0x04 */
    short x2, y2;                       /* 0x08 */
    short z;                            /* 0x0c */
    u16 flags;                          /* 0x0e */
    const char *name;                   /* 0x10 */
    const Mat4 *matrix;                 /* 0x14 */
    const float *alpha;                 /* 0x18 */
    char pad1c[4];
    ChipOwner *owner;                   /* 0x20 */
    int id;                             /* 0x24 */
    bool IsClipped() const { return (flags & CHIP_CLIP) != 0; }
    bool IsFirstClip() const { return (flags & CHIP_CLIP_FIRST) != 0; }
};

/* The list that the sheets share: a sprite, the texture it is set to and the two clip rectangles. */
struct SharedList {
    Sprite sprite;                      /* 0x00 */
    int texture;                        /* 0x48 */
    ClipRect clip[2];                   /* 0x4c */

    void SetClip(Chip *chip)
    {
        if (chip->IsClipped()) {
            u8 rect = !chip->IsFirstClip();
            int x2 = clip[rect].x2;
            int y2 = clip[rect].y2;
            FUN_00051478(this, clip[rect].y1 << 10 | GE_SCISSOR1 | clip[rect].x1);
            FUN_00051478(this, y2 << 10 | GE_SCISSOR2 | x2);
        }
    }
    void ResetClip(Chip *chip)
    {
        if (chip->IsClipped()) {
            FUN_00051478(this, GE_SCISSOR1);
            FUN_00051478(this, FULL_SCISSOR2);
        }
    }
};

struct Sheet {
    virtual void Unk08();
    virtual const char *GetChipName(int id);                                        /* slot 0x0c */
    virtual bool GetChipRect(int id, float *u1, float *v1, float *u2, float *v2);   /* slot 0x10 */
    char pad04[0x48];
    int texture;                        /* 0x4c negative: the sheet has a list of its own */
};

extern SharedList DAT_0033a680;

extern "C" {
void FUN_00051490(Sheet *, int, int, int, int, int, int *);
void FUN_00051580(SharedList *, int);
Vec4 *FUN_00022548(Vec4 *, const Mat4 *, const Vec4 *);
int FUN_000143b0(char *, const char *, ...);
void FUN_0010a6f0(const char *, int);
void FUN_00100584(SharedList *, const Chip *);
Vec4 *FUN_0006de18(Vec4 *, float, float, float, float);
void FUN_00100538(SharedList *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *);
void FUN_001004f4(SharedList *, const Chip *);
void FUN_00052690(void *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0005185c(Sheet *);
}

static inline Vec4 ToVec4(u32 color, float alpha)
{
    float a = (float)(color >> 24 & 0xff) * alpha / 128.0f;
    return Vec4((float)(color & 0xff) / 255.0f, (float)(color >> 8 & 0xff) / 255.0f, (float)(color >> 16 & 0xff) / 255.0f, a);
}
static inline Vec4 ToVec4(u32 color)
{
    return Vec4((float)(color & 0xff) / 255.0f, (float)(color >> 8 & 0xff) / 255.0f, (float)(color >> 16 & 0xff) / 255.0f, (float)(color >> 24 & 0xff) / 128.0f);
}

extern "C" void FUN_000ffdb4(Sheet *self, Chip *chip)
{
    if (chip->flags & CHIP_HIDDEN)
        return;
    if (self->texture < 0) {
        FUN_00051490(self, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    } else if (DAT_0033a680.texture != self->texture) {
        DAT_0033a680.texture = self->texture;
        FUN_00051580(&DAT_0033a680, self->texture);
    }
    Vec4 a((float)chip->x1, (float)chip->y1, (float)chip->z, 1.0f);
    Vec4 b((float)chip->x2, (float)chip->y2, (float)chip->z, 1.0f);
    if (chip->matrix) {
        FUN_00022548(&a, chip->matrix, &a);
        FUN_00022548(&b, chip->matrix, &b);
    }
    Vec4 color;
    if (chip->alpha)
        color = ToVec4(chip->color, *chip->alpha);
    else
        color = ToVec4(chip->color);
    Vec4 uv1(0.0f, 0.0f, 1.0f, 0.0f);
    Vec4 uv2(0.0f, 0.0f, 1.0f, 0.0f);
    int id = chip->id;
    bool found = self->GetChipRect(id, &uv1.x, &uv1.y, &uv2.x, &uv2.y);
    if (!found) {
        chip->flags |= CHIP_MISSING;
        if (chip->owner)
            chip->owner->SetHidden(1);
        char message[128];
        const char *name = chip->name;
        FUN_000143b0(message, "ERROR: Chip not found. (%s:%s)", name, self->GetChipName(id));
        FUN_0010a6f0(message, 0);
    }
    if (chip->flags & CHIP_CHANGED) {
        float u1 = uv1.x, v1 = uv1.y, u2 = uv2.x, v2 = uv2.y;
        if (chip->flags & CHIP_FLIP_X) {
            uv1.x = u2;
            uv2.x = u1;
        } else if (chip->flags & CHIP_FLIP_Y) {
            uv1.y = v2;
            uv2.y = v1;
        } else if (chip->flags & CHIP_FLIP_BOTH) {
            uv1.x = u2;
            uv1.y = v2;
            uv2.x = u1;
            uv2.y = v1;
        }
        if (chip->flags & CHIP_TURN_LEFT) {
            Vec4 right, left, first, second;
            FUN_00100584(&DAT_0033a680, chip);
            FUN_0006de18(&right, b.x, a.y, a.z, 1.0f);
            FUN_0006de18(&left, a.x, b.y, a.z, 1.0f);
            FUN_0006de18(&first, uv2.x, uv1.y, 1.0f, 0.0f);
            FUN_0006de18(&second, uv1.x, uv2.y, 1.0f, 0.0f);
            FUN_00100538(&DAT_0033a680, &first, &a, &second, &b, &uv2, &right, &color);
            FUN_00100538(&DAT_0033a680, &first, &a, &uv1, &left, &second, &b, &color);
            FUN_001004f4(&DAT_0033a680, chip);
            return;
        }
        if (chip->flags & CHIP_TURN_RIGHT) {
            Vec4 right, left, first, second;
            FUN_00100584(&DAT_0033a680, chip);
            FUN_0006de18(&right, b.x, a.y, a.z, 1.0f);
            FUN_0006de18(&left, a.x, b.y, a.z, 1.0f);
            FUN_0006de18(&first, uv2.x, uv1.y, 1.0f, 0.0f);
            FUN_0006de18(&second, uv1.x, uv2.y, 1.0f, 0.0f);
            FUN_00100538(&DAT_0033a680, &second, &a, &first, &b, &uv1, &right, &color);
            FUN_00100538(&DAT_0033a680, &second, &a, &uv2, &left, &first, &b, &color);
            FUN_001004f4(&DAT_0033a680, chip);
            return;
        }
    }
    if (self->texture < 0) {
        FUN_00052690(self, &uv1, &a, &uv2, &b, &color);
        FUN_0005185c(self);
    } else {
        DAT_0033a680.SetClip(chip);
        FUN_00052690(&DAT_0033a680, &uv1, &a, &uv2, &b, &color);
        DAT_0033a680.ResetClip(chip);
    }
}
