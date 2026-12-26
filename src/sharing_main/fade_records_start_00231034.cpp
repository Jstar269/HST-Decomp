/* HSTMATCH module=hstp_trans_main.prx start=0x00231034 end=0x002314f8 symbol=FUN_00231034 lang=c++ bss=0x003f3590 */
/* Reconstruction by an AI agent: port of fade_records_start_00221ac0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Starts up to `n` free sprites: each waits a random time and gets a random size, angle and turn, by turns in the upper
   right and in the lower left part of the area. */
struct Sprite;

struct Rec {
    unsigned char active; /* 0x00 */
    Sprite *sprite;       /* 0x04 */
    int count;            /* 0x08 starts below zero: frames until the sprite appears */
    float alpha;          /* 0x0c */
    float scale;          /* 0x10 */
    float angle;          /* 0x14 */
    int x;                /* 0x18 */
    int y;                /* 0x1c */
    int unk20;
    int unk24;
    int unk28;
    float spin;           /* 0x2c */
};

struct Obj {
    Sprite *sprite;       /* 0x00 */
    int x;                /* 0x04 area in which the sprites appear */
    int y;                /* 0x08 */
    int width;            /* 0x0c */
    int height;           /* 0x10 */
    char pad14[0x20 - 0x14];
    Rec recs[16];         /* 0x20 */
};

#define DEG_TO_RAD (3.14159265f / 180.0f)

extern "C" {
extern unsigned DAT_003ba2c8; /* random seed */
extern const float DAT_003991b8, DAT_003991bc, DAT_003991c0, DAT_003991c4;
}

static inline float Random()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (float)((DAT_003ba2c8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

static inline float Random(float lo, float hi)
{
    return lo + (hi - lo) * Random();
}

static inline float Mix(float a, float b, float t) { return a + (b - a) * t; }

extern "C" void FUN_00231034(Obj *self, int n)
{
    static int upper;   /* the next sprite goes to the upper right, else to the lower left */
    float scaleMin = DAT_003991b8;
    float scaleRange = DAT_003991bc - scaleMin;
    float spinMin = DAT_003991c0;
    float spinRange = DAT_003991c4 - spinMin;
    for (int i = 0; i < 16 && n > 0; i++) {
        if (!self->recs[i].active) {
            self->recs[i].active = 1;
            self->recs[i].sprite = self->sprite;
            self->recs[i].count = (int)-(30.0f * Random(0.0f, 1.0f));
            self->recs[i].alpha = 0.0f;
            self->recs[i].scale = scaleMin + scaleRange * Random();
            self->recs[i].angle = DEG_TO_RAD * Random(0.0f, 90.0f);
            int side = upper;
            if (side) {
                self->recs[i].x = (int)((float)self->x + (float)self->width * Random(0.6f, 1.0f));
                self->recs[i].y = (int)((float)self->y + (float)self->height * Random(0.0f, 0.4f));
            } else {
                self->recs[i].x = (int)((float)self->x + (float)self->width * Random(0.0f, 0.4f));
                self->recs[i].y = (int)((float)self->y + (float)self->height * Random(0.6f, 1.0f));
            }
            float spin = DEG_TO_RAD * (spinMin + spinRange * Random());
            self->recs[i].unk20 = 0;
            self->recs[i].unk24 = 0;
            self->recs[i].unk28 = 0;
            upper = !side;
            self->recs[i].spin = spin;
            n--;
        }
    }
}
