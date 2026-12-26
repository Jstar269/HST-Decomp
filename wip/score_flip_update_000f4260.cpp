/* HSTMATCH module=EBOOT.BIN start=0x000f4260 end=0x000f4c9c symbol=FUN_000f4260 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; NEAR MISS (29 words): retail loads DAT_002d812c above the alpha store before it and the lui of the second DAT_00338b44 before the first digit; everything else is exact. The twin 0xf9954 has the same size. Names and types await human review. */
/* One frame of the score board: slides the board in, turns the digits that changed over like the leaves of a flip clock and lights the lamp next to them. */
#pragma inline_depth(8)
extern "C" float fabsf(float);

#define SPRITE_COUNT 84
#define SPRITE_DIGIT 46         /* four for each player: old tens and ones, new tens and ones */
#define SPRITE_LAMP_LEFT 54     /* one for each player */
#define SPRITE_LAMP_RIGHT 56
#define FIRST_SMALL_SPRITE 68
#define SMALL_SCALE 0.4f
#define BLINK_FRAMES 60
#define SLIDE_START 20
#define SLIDE_RATE 0.3f
#define SLIDE_DISTANCE 128.0f
#define PERCENT(x) ((x) * 128 / 100)

struct Sprite {
    unsigned color;             /* 0x00 alpha, blue, green, red */
    short x0, y0;               /* 0x04 */
    short x1, y1;               /* 0x08 */
    char pad0c[0x18];
    int frame;                  /* 0x24 */
    int last_frame;             /* 0x28 */

    void SetFrame(int f) { frame = f; last_frame = f; }
    void SetRed(unsigned char v) { color = v | (color & ~0xff); }
    void SetGreen(unsigned char v) { color = (v << 8) | (color & ~0xff00); }
    void SetBlue(unsigned char v) { color = (v << 16) | (color & ~0xff0000); }
    void SetAlpha(unsigned char v) { color = (v << 24) | (color & 0xffffff); }
};

struct Layer {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x7c];
    float x;                    /* 0x80 */
};

struct ScoreBoard {
    char pad000[0x68];
    Sprite *sprite[SPRITE_COUNT];   /* 0x068 */
    Layer *layer;               /* 0x1b8 */
    char pad1bc[8];
    int time;                   /* 0x1c4 */
    float slide;                /* 0x1c8 1 away from the screen, 0 in place */
    short x[2][2];              /* 0x1cc for each player: tens, ones */
    short y[2][2];              /* 0x1d4 */
    bool changed[2][2];         /* 0x1dc */
    char pad1e0[0x1c];
    short other_x[2];           /* 0x1fc */
    short other_y[2];           /* 0x200 */
    char pad204[0x14];
    unsigned char show_all;     /* 0x218 */
};

/* One step of a leaf: offsets of its corners and its alpha in per cent. */
struct Leaf {
    short x0, y0;
    short x1, y1;
    short alpha;
};

struct SpriteDef {
    int layer;
    const char *name;
    int frame;
};

struct Match {
    char pad00[0xb8];
    int games[2];               /* 0xb8 */
    char padc0[4];
    int points[2];              /* 0xc4 */
};

extern Match *DAT_00338b44;
extern SpriteDef DAT_002d7cf4[SPRITE_COUNT];
extern const Leaf DAT_002c0b30[10][2];
extern const unsigned char DAT_002c0bf8[BLINK_FRAMES];
extern const unsigned char DAT_002c0c34[];
extern int DAT_002d812c;                /* frame on which the leaves start to turn */
extern int DAT_002d8130;                /* first and last step of the leaves */
extern unsigned DAT_002d8134;
extern int DAT_002d8138;                /* first and last step of the lamp */
extern unsigned DAT_002d813c;

extern "C" {
void FUN_00103128(ScoreBoard *);
Sprite *FUN_000f4c9c(ScoreBoard *, int);
}

static inline void SetDigit(Sprite *sprite, int first, int value)
{
    sprite->SetFrame(first + value % 10);
}

/* The body of FUN_000ede98: a step towards the goal, or the goal itself once it is near enough. */
static inline float Approach(float value, float goal, float rate, float limit)
{
    float d = goal - value;
    if (fabsf(d) >= limit)
        value = value + rate * d;
    else
        value = goal;
    return value;
}

static inline int Clamp(const int &v, const int &lo, const unsigned &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline void Place(ScoreBoard *self, int id, const Leaf *leaf, const short &x, const short &y)
{
    float scale = 1.0f;
    if (id >= FIRST_SMALL_SPRITE)
        scale = SMALL_SCALE;
    FUN_000f4c9c(self, id)->x0 = x + leaf->x0 * scale;
    FUN_000f4c9c(self, id)->y0 = y + leaf->y0;
    FUN_000f4c9c(self, id)->x1 = x + leaf->x1 * scale;
    FUN_000f4c9c(self, id)->y1 = y + leaf->y1;
    FUN_000f4c9c(self, id)->color = (unsigned char)PERCENT(leaf->alpha) << 24 | FUN_000f4c9c(self, id)->color & 0xffffff;
}

/* Moves one leaf of a digit; without a player it is one of the digits that both share. */
static inline void Turn(ScoreBoard *self, int player, int digit, int half, const Leaf *leaf)
{
    if (player < 0) {
        int id = digit + half;
        if ((digit == 66 || digit == 72) && !self->show_all)
            FUN_000f4c9c(self, id)->color = FUN_000f4c9c(self, id)->color & 0xffffff;
        else
            Place(self, id, leaf, self->other_x[half], self->other_y[half]);
    } else if (self->changed[player][half]) {
        int id = digit + half;
        Place(self, id, leaf, self->x[player][half], self->y[player][half]);
    }
}

extern "C" void FUN_000f4260(ScoreBoard *self)
{
    FUN_00103128(self);
    if (self->time >= SLIDE_START)
        self->slide = Approach(self->slide, 0.0f, SLIDE_RATE, 0.0f);
    self->layer->x = (float)(int)(SLIDE_DISTANCE * self->slide);
    self->layer->Update();

    for (int i = 0; i < 2; i++) {
        self->sprite[i]->SetAlpha(PERCENT(DAT_002c0bf8[self->time % (unsigned)BLINK_FRAMES]));
        if (DAT_002d812c == self->time) {
            SetDigit(self->sprite[SPRITE_DIGIT + 2 + 4 * i], DAT_002d7cf4[SPRITE_DIGIT + 2 + 4 * i].frame, DAT_00338b44->games[i]);
            SetDigit(self->sprite[SPRITE_DIGIT + 3 + 4 * i], DAT_002d7cf4[SPRITE_DIGIT + 3 + 4 * i].frame, DAT_00338b44->points[i]);
            self->changed[i][0] = self->sprite[SPRITE_DIGIT + 4 * i]->frame != self->sprite[SPRITE_DIGIT + 2 + 4 * i]->frame;
            self->changed[i][1] = self->sprite[SPRITE_DIGIT + 1 + 4 * i]->frame != self->sprite[SPRITE_DIGIT + 3 + 4 * i]->frame;
        }
        for (int j = 0; j < 2; j++) {
            int step = Clamp(self->time - DAT_002d812c, DAT_002d8130, DAT_002d8134);
            int id = SPRITE_DIGIT + 4 * i + 2 * j;
            const Leaf *leaf = &DAT_002c0b30[step][j];
            Turn(self, i, id, 0, leaf);
            Turn(self, i, id, 1, leaf);
        }
        if (self->changed[i][0] || self->changed[i][1]) {
            int step = Clamp(self->time - DAT_002d812c, DAT_002d8138, DAT_002d813c);
            int id = self->changed[i][0] ? SPRITE_LAMP_LEFT + i : SPRITE_LAMP_RIGHT + i;
            unsigned char light = DAT_002c0c34[step];
            self->sprite[id]->SetRed(light * 243 / 100);
            self->sprite[id]->SetGreen(light * 222 / 100);
            self->sprite[id]->SetBlue(light * 20 / 100);
            self->sprite[id]->SetAlpha(light * 51 / 100 + 51);
        }
    }
    ++self->time;
}
