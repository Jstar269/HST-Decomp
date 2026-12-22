/* HSTMATCH module=EBOOT.BIN start=0x0010d74c end=0x0010d93c symbol=FUN_0010d74c lang=c++ */

extern "C" {

typedef struct Self Self;
typedef struct TargetA TargetA;
typedef struct TargetB TargetB;

struct Vec4 {
    float x, y, z, w;
};
struct Vec2 { float x, y; };
struct Bounds { short a, b, c, d; };

struct TargetA {
    char pad[0x40];
    struct Vec2 position;
    char pad48[0x50 - 0x48];
    unsigned short f50;
    char pad52[0x70 - 0x52];
    struct Vec2 extent;
};

struct TargetB {
    char pad[0x5e];
    struct Bounds bounds;
};

struct Self {
    char pad[0x7c];
    float f7c;          // 0x7c (124)
    float f80;          // 0x80 (128)
    char pad84[0x94 - 0x84];
    float f94;          // 0x94 (148)
    char pad98[0xb0 - 0x98];
    float fb0;          // 0xb0 (176)
    float fb4;          // 0xb4 (180)
    char padb8[0xd0 - 0xb8];
    struct Vec2 position; // 0xd0
    unsigned short fd8; // 0xd8 (216)
    short pad_da;       // 0xda
    float fdc;          // 0xdc (220)
    float fe0;          // 0xe0 (224)
    struct Vec2 extent; // 0xe4
    char padec[0xf8 - 0xec];
    int ff8;            // 0xf8 (248)
    short f_fc;         // 0xfc (252)
    short f_fe;         // 0xfe (254)
    char pad100[4];
    short f104;         // 0x104 (260)
    short pad106;
    float f108;         // 0x108 (264)
    float f10c;         // 0x10c (268)
    float f110;         // 0x110 (272)
    float f114;         // 0x114 (276)
    char pad118[0x120 - 0x118];
    struct Vec4 color;  // 0x120 (288)
    struct Bounds bounds; // 0x130
    int f138;           // 0x138 (312)
    float f13c;         // 0x13c (316)
    float f140;         // 0x140 (320)
    unsigned char f144; // 0x144 (324)
    unsigned char f145; // 0x145 (325)
    char pad146[2];
    float f148;         // 0x148 (328)
    char pad14c;
    unsigned char f14d; // 0x14d (333)
};

extern TargetB *DAT_00310fc4;
extern TargetA *DAT_0034176c;

void FUN_00102490(void);
void FUN_00042ff4(void *obj, float val);
void FUN_00197464(TargetA *obj, struct Vec4 *color);
void FUN_00197458(TargetA *obj, float x, float y);
void FUN_00198228(TargetA *obj, int id, bool flag);
void FUN_0010d74c(Self *self);

void FUN_0010d74c(Self *self)
{
    FUN_00102490();
    if (self->f144 == 0) {
    switch (self->f145) {
    case 0:

    FUN_00042ff4(DAT_00310fc4, self->f148);

    float t1 = self->f80 * self->f108;
    float factor = self->f114;
    float t3 = factor * t1;
    float t2 = self->f94 * self->f10c;
    float t4 = factor * t2;
    float fdc = self->f110 * t3;
    short x = self->f_fc;
    short y = self->f_fe;

    unsigned char inc = 1;
    if (factor < 1.0f) {
        // inc = 1
    } else {
        inc = 0;
    }
    self->position.x = self->fb0 + (float)x * self->f80;
    self->position.y = self->fb4 + (float)(short)(y + inc) * self->f94;
    self->fd8 = self->f104;
    self->fdc = fdc;
    self->fe0 = t4;
    self->extent.x = self->f13c;
    self->extent.y = self->f140;

    if (self->ff8 != 0) {
        struct Vec4 color;
        color.x = self->color.x;
        color.y = self->color.y;
        color.z = self->color.z;
        color.w = self->color.w;
        color.w = color.w * self->f7c;

        FUN_00197464(DAT_0034176c, &color);

        TargetA *a = DAT_0034176c;
        a->position = self->position;
        a->f50 = self->fd8;

        FUN_00197458(DAT_0034176c, self->fdc, self->fe0);

        a = DAT_0034176c;
        a->extent = self->extent;

        TargetB *b = DAT_00310fc4;
        b->bounds = self->bounds;

        bool flag = (self->f14d != 0);
        if (!flag) {
            flag = (self->f138 == 1);
        }
        FUN_00198228(DAT_0034176c, self->ff8, flag);
    }
    break;
    }
}
}
}
// near miss from lane ag3 (unreviewed)
// 2026-12-05: 72/124 differ, 123 emitted words. The single-case state switch,
// individual color stores and typed pair/bounds groupings align the middle
// block; initial control-flow polarity, float scheduling and batched copies
// remain different. C99 variant and an explicit switch default did not improve.
// Provisional types and the empty inc branch require cleanup before installation.
// near miss from lane terraflex-20261205 (unreviewed)
