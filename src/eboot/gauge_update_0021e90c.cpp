/* HSTMATCH module=EBOOT.BIN start=0x0021e90c end=0x0021f06c symbol=FUN_0021e90c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (helpers from set_counter_digits_0021df6c.c, update_bar_rects_0021e090.cpp and node_pct_0021e14c.cpp, which this one has inline); exact match verified; names and types await human review. */
typedef unsigned char u8;

enum { ROWS = 3, LEVEL_MAX = 30, SOUND_COUNT_UP = 24, BLINK_FRAMES = 60 };

struct Picture {
    char pad00[0x24];
    int cell[2];           /* 0x24 */
};

struct Digits {
    Picture *tens;         /* 0x00 */
    Picture *ones;         /* 0x04 */
    char pad08[0x18 - 8];
};

struct Bar {
    char pad00[4];
    short x0;              /* 0x04 */
    short y0;
    short x1;              /* 0x08 */
    short y1;
};

struct Layer {
    virtual void m0();
    virtual void SetHidden(int hidden);
};

struct Fade {
    char pad00[0x78];
    float left;            /* 0x78 */
};

/* The "level up" sign. */
struct Sign {
    virtual void m0();
    virtual void m1();
    virtual void Update();
    char pad04[0x64 - 4];
    int timer;             /* 0x64 negative when not running */
    char pad68[0x70 - 0x68];
    Fade *fade;            /* 0x70 */
    bool IsDone() const { return timer < 0 || fade->left <= 0.0f; }
};

struct Gauge {
    char pad000[0x60];
    Digits digit[ROWS];    /* 0x060 */
    Bar *gain;             /* 0x0a8 */
    Layer *layer[ROWS];    /* 0x0ac */
    Picture *next[ROWS * 3]; /* 0x0b8 */
    char pad0dc[0x16c - 0xdc];
    Sign *sign;            /* 0x16c */
    char pad170[0x1c8 - 0x170];
    int row;               /* 0x1c8 the row that is shown */
    int level;             /* 0x1cc */
    float percent;         /* 0x1d0 */
    float width;           /* 0x1d4 */
    char pad1d8[0x1e5 - 0x1d8];
    u8 levelUp;            /* 0x1e5 */
    char pad1e6[2];
    int unk1e8;            /* 0x1e8 */
    int blink;             /* 0x1ec */
    int rangeMin;          /* 0x1f0 */
    int rangeMax;          /* 0x1f4 */
    int source;            /* 0x1f8 */
    int target;            /* 0x1fc */
    int value;             /* 0x200 */
    int extra;             /* 0x204 */
    char pad208[4];
    int sound;             /* 0x20c */
};

struct BarSlot {
    Bar *bar;
    int pad04[5];
};

struct GaugeBars {
    char pad00[0x68];
    BarSlot slot[ROWS];    /* 0x68 */
};

struct DigitCells {
    int unk00[2];
    int tens;              /* 0x08 */
    int unk0c[2];
    int ones;              /* 0x14 */
    int unk18[12];
};

struct SmallCells {
    int cell;              /* 0x00 */
    int unk04[2];
};

struct Pad {
    char pad00[0x8b];
    signed char unk8b0 : 2;
    signed char skip : 2;
};

struct SoundPlayer;

extern "C" {
extern Pad *DAT_002cfc8c;
extern DigitCells DAT_002f0694[];
extern SmallCells DAT_002f07b0[];
extern float DAT_002f086c, DAT_002f0870; /* 0 and 1 */
extern float DAT_002f0874, DAT_002f0878; /* 0 and 1 */
extern SoundPlayer DAT_0034179c;
void FUN_000ffb3c(Picture *, int hidden);
void FUN_00103128(Gauge *);
int FUN_001b1c44(SoundPlayer *, int);
void FUN_001b1f84(SoundPlayer *, int *);
void FUN_0021de38(Gauge *);
void FUN_0021e520(Gauge *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

static inline float ClampGain(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline void SetCell(Picture *picture, int cell)
{
    picture->cell[0] = cell;
    picture->cell[1] = cell;
}

static inline void SetLevel(Gauge *self, int n)
{
    if (n != -1)
        self->level = n + 1;
    for (int i = 0; i < ROWS; i++) {
        if (n == -1) {
            FUN_000ffb3c(self->digit[i].tens, 1);
            SetCell(self->digit[i].ones, DAT_002f0694[i].ones + 10);
        } else {
            int hidden = self->level < 10;
            if (!hidden)
                hidden = i != self->row;
            FUN_000ffb3c(self->digit[i].tens, hidden);
            SetCell(self->digit[i].tens, self->level / 10 + DAT_002f0694[i].tens);
            SetCell(self->digit[i].ones, self->level % 10 + DAT_002f0694[i].ones);
        }
    }
}

static inline void SetPercent(Gauge *self, float percent)
{
    if (self->level == LEVEL_MAX)
        self->percent = 100.0f;
    else
        self->percent = percent;
    for (int i = 0; i < ROWS; i++) {
        float t = Clamp(self->percent / 100.0f, DAT_002f086c, DAT_002f0870);
        Bar *bar = ((GaugeBars *)self)->slot[i].bar;
        bar->x1 = (short)((float)bar->x0 + self->width * t);
    }
}

static inline void SetExtra(Gauge *self, int extra)
{
    self->extra = extra;
    float ratio = 100.0f * (float)(self->value + self->extra - self->rangeMin) / (float)(self->rangeMax - self->rangeMin);
    Bar *bar = self->gain;
    if (bar != 0) {
        ratio = ratio / 100.0f;
        float t = ClampGain(ratio, DAT_002f0874, DAT_002f0878);
        bar->x1 = (short)(int)((float)bar->x0 + self->width * t);
    }
}

/* Runs the gauge of a frame: the points count up to their new value, at the end of the range the next level starts, and
   the level blinks while the points still to come are enough for one more. */
extern "C" void FUN_0021e90c(Gauge *self)
{
    self->levelUp = 0;
    if (self->sign) {
        self->sign->Update();
        if (!self->sign->IsDone()) {
            FUN_0021e520(self);
            return;
        }
    }
    if (self->value < self->target && self->level != LEVEL_MAX) {
        bool skip = !DAT_002cfc8c->skip;
        if (self->sound < 0)
            self->sound = FUN_001b1c44(&DAT_0034179c, SOUND_COUNT_UP);
        do {
            float speed = (float)(self->rangeMax - self->rangeMin) / self->width;
            int left = self->target - self->value;
            float step = (float)left <= speed ? left : (int)speed;
            self->value += step;
            SetPercent(self, (float)(self->value - self->rangeMin) * 100.0f / (float)(self->rangeMax - self->rangeMin));
            if (self->value >= self->rangeMax) {
                self->levelUp = 1;
                FUN_0021de38(self);
                self->unk1e8 = 0;
                self->layer[self->row]->SetHidden(0);
                int at = self->row * 3;
                FUN_000ffb3c(self->next[at], self->level < 10);
                SetCell(self->next[at], self->level / 10 + DAT_002f07b0[at].cell);
                SetCell(self->next[at + 1], self->level % 10 + DAT_002f07b0[at + 1].cell);
                FUN_000ffb3c(self->digit[self->row].tens, 1);
                FUN_000ffb3c(self->digit[self->row].ones, 1);
                FUN_0021e520(self);
                if (self->level != LEVEL_MAX)
                    self->value--;
                break;
            }
        } while (skip && self->value < self->target);
        if (self->value >= self->target)
            SetExtra(self, 0);
    }
    if (self->value >= self->target) {
        self->source = self->target;
        if (self->sound >= 0) {
            FUN_001b1f84(&DAT_0034179c, &self->sound);
            self->sound = -1;
        }
        if (self->extra > 0 && self->value + self->extra >= self->rangeMax) {
            self->blink = (self->blink + 1) % BLINK_FRAMES;
            if (self->blink == BLINK_FRAMES / 2)
                SetLevel(self, -1);
            else if (self->blink == 0)
                SetLevel(self, self->level - 1);
        } else {
            self->blink = 0;
            SetLevel(self, self->level - 1);
        }
    }
    FUN_00103128(self);
}
