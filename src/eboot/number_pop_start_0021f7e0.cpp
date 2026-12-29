/* HSTMATCH module=EBOOT.BIN start=0x0021f7e0 end=0x0021fb38 symbol=FUN_0021f7e0 lang=c++ helpers=FUN_0013b394@0x0013b394-0x0013b868 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x0013b394 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
#include "hst/ground_dim.h"

enum { NUMBER_DIGITS = 4 };

struct Point {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct NumberPlate {
    char pad00[0x60];
    float width;                        /* 0x60 */
    float height;                       /* 0x64 */
    char pad68[0x78 - 0x68];
    float scale;                        /* 0x78 */
};

struct Digit {
    unsigned color;                     /* 0x00 */
    char pad04[0x24 - 4];
    int tile;                           /* 0x24 */
    int firstTile;                      /* 0x28 */
    void SetTile(int t) { tile = t; firstTile = t; }
};

/* Row of the sprite table (12 bytes). */
struct DigitDef {
    int group;
    const char *name;
    int tile;                           /* 0x08 tile of the digit 0 */
};

struct Totals {
    char pad00[0x80];
    int points;                         /* 0x80 */
};

/* The number that rises over the court and its shadow. */
struct NumberPop {
    char pad00[0x55];
    unsigned char shown;                /* 0x55 */
    char pad56[2];
    int from;                           /* 0x58 */
    int to;                             /* 0x5c */
    int time;                           /* 0x60 */
    NumberPlate *plate;                 /* 0x64 */
    Digit *digit[2 * NUMBER_DIGITS];    /* 0x68 */
};

extern Totals *DAT_003415a8;
extern float DAT_0034a1e0;
extern float DAT_0034a1e4;
extern float DAT_0034a1f0;
extern float DAT_002f0ae8;
extern float DAT_002f0aec;
extern int DAT_002f0a60;
extern DigitDef DAT_002f09f0[2 * NUMBER_DIGITS];

extern "C" {
void FUN_0013b394(DimGround *self) { DimStep(self); }
double FUN_0000c07c(double, double);
Vec4 *FUN_00022418(Vec4 *, const Point *, const Vec4 *);
void FUN_000ffb3c(Digit *, bool);
void FUN_00103480(NumberPop *);
void FUN_0021fb38(NumberPop *);
void FUN_0021fb70(NumberPop *);
void FUN_0021fb9c(NumberPop *, Vec4 *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline Vec4 Add(const Point &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

static inline unsigned char Red(unsigned c) { return c; }
static inline unsigned char Green(unsigned c) { return c >> 8; }
static inline unsigned char Blue(unsigned c) { return c >> 16; }
static inline unsigned Clear(unsigned c) { return Blue(c) << 16 | Green(c) << 8 | Red(c); }

/* Starts the number at a place of the court: takes the old and the new total and sets the digits of what was won. */
extern "C" void FUN_0021f7e0(NumberPop *self, int from, Point *at)
{
    Point place = *at;
    Totals *totals = DAT_003415a8;
    self->from = from;
    self->to = totals->points;
    FUN_0021fb38(self);
    self->shown = 1;
    self->plate->width = DAT_0034a1e0;
    self->plate->height = DAT_0034a1e4;
    self->plate->scale = Clamp(DAT_0034a1f0, DAT_002f0ae8, DAT_002f0aec);
    FUN_00103480(self);
    Vec4 above = Add(place, Vec4(0.0f, 0.2f, 0.0f, 0.0f));
    FUN_0021fb9c(self, &above);
    self->time = DAT_002f0a60;
    FUN_0021fb70(self);
    int value[2] = { self->from, self->to - self->from };
    for (int i = 0; i < NUMBER_DIGITS; i++) {
        int rest = (int)((double)value[0] / FUN_0000c07c(10.0, (double)i));
        int figure = rest % 10;
        int n = 2 * NUMBER_DIGITS - 1 - i;
        int shadow = NUMBER_DIGITS - 1 - i;
        if (i != 0 && rest <= 0) {
            FUN_000ffb3c(self->digit[n], true);
            FUN_000ffb3c(self->digit[shadow], true);
        } else {
            Digit **digit = &self->digit[n];
            FUN_000ffb3c(*digit, false);
            Digit **dark = &self->digit[shadow];
            FUN_000ffb3c(*dark, false);
            (*digit)->SetTile(figure + DAT_002f09f0[n].tile);
            (*dark)->SetTile(figure + DAT_002f09f0[shadow].tile);
        }
        unsigned color = self->digit[n]->color;
        unsigned darkColor = self->digit[shadow]->color;
        self->digit[n]->color = Clear(color);
        self->digit[shadow]->color = Clear(darkColor);
    }
}
