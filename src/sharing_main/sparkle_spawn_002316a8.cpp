/* HSTMATCH module=hstp_trans_main.prx start=0x002316a8 end=0x00231970 symbol=FUN_002316a8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Start up to `count` sparkles in the free slots of a sparkle box: they appear in turn near the left and the right edge
   at a random height and drift outwards. */
struct Sparkle {
    bool used;                /* 0x00 */
    int image;                /* 0x04 */
    int time;                 /* 0x08 */
    float alpha;              /* 0x0c */
    float size;               /* 0x10 */
    int unk14;                /* 0x14 */
    int x;                    /* 0x18 */
    int y;                    /* 0x1c */
    float speedX;             /* 0x20 */
    float speedY;             /* 0x24 */
    int unk28;                /* 0x28 */
    int unk2c;                /* 0x2c */
};

struct SparkleBox {
    int image;                /* 0x00 */
    int x;                    /* 0x04 */
    int y;                    /* 0x08 */
    int width;                /* 0x0c */
    int height;               /* 0x10 */
    int unk14[3];
    Sparkle sparkles[16];     /* 0x20 */
};

extern unsigned DAT_003ba2c8;         /* random seed */
extern float DAT_003991e4;            /* slowest speed */
extern float DAT_003991e8;            /* fastest speed */
extern float DAT_003991ec;            /* vertical speed at the box edge */

static inline int Rand()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

static inline float RandUnit() { return (float)(unsigned)Rand() * (1.0f / 32768.0f); }
static inline float RandRange(float low, float high) { return low + (high - low) * RandUnit(); }

extern "C" void FUN_002316a8(SparkleBox *self, int count)
{
    int right = Rand() % 2;
    const float edgeSpeed = DAT_003991ec;
    const float slow = DAT_003991e4;
    const float range = DAT_003991e8 - slow;
    for (int i = 0; i < 16 && count > 0; i++) {
        if (!self->sparkles[i].used) {
            self->sparkles[i].used = true;
            const float level = RandRange(0.1f, 0.9f);
            self->sparkles[i].image = self->image;
            self->sparkles[i].time = 0;
            self->sparkles[i].alpha = 1.0f;
            self->sparkles[i].size = RandRange(0.25f, 0.4f);
            self->sparkles[i].unk14 = 0;
            const int width = self->width;
            const float side = right ? 0.9f : 0.1f;
            self->sparkles[i].x = (int)((float)self->x + side * (float)width);
            self->sparkles[i].y = (int)((float)self->y + level * (float)self->height);
            const float speedY = edgeSpeed * (level - 0.5f);
            const float speedX = slow + range * RandUnit();
            const float direction = right ? 1.0f : -1.0f;
            self->sparkles[i].speedX = direction * speedX;
            self->sparkles[i].speedY = speedY;
            self->sparkles[i].unk28 = 0;
            self->sparkles[i].unk2c = 0;
            count--;
            right = !right;
        }
    }
}
