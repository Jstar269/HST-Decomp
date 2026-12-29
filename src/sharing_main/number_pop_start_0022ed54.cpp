/* HSTMATCH module=hstp_trans_main.prx start=0x0022ed54 end=0x0022f0ac symbol=FUN_0022ed54 lang=c++ helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of number_pop_start_0021f7e0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/number_pop_start_0021f7e0.cpp. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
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

extern Totals *DAT_003ea8e8;
extern float DAT_003f3510;
extern float DAT_003f3514;
extern float DAT_003f3520;
extern float DAT_00398eb4;
extern float DAT_00398eb8;
extern int DAT_00398e2c;
extern DigitDef DAT_00398dbc[2 * NUMBER_DIGITS];

extern "C" {
void FUN_001469e0(DimGround *self) { DimStep(self); }
double FUN_0000c094(double, double);
Vec4 *FUN_00022440(Vec4 *, const Point *, const Vec4 *);
void FUN_00105470(Digit *, bool);
void FUN_00108dac(NumberPop *);
void FUN_0022f0ac(NumberPop *);
void FUN_0022f0e4(NumberPop *);
void FUN_0022f110(NumberPop *, Vec4 *);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline Vec4 Add(const Point &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

static inline unsigned char Red(unsigned c) { return c; }
static inline unsigned char Green(unsigned c) { return c >> 8; }
static inline unsigned char Blue(unsigned c) { return c >> 16; }
static inline unsigned Clear(unsigned c) { return Blue(c) << 16 | Green(c) << 8 | Red(c); }

/* Starts the number at a place of the court: takes the old and the new total and sets the digits of what was won. */
extern "C" void FUN_0022ed54(NumberPop *self, int from, Point *at)
{
    Point place = *at;
    Totals *totals = DAT_003ea8e8;
    self->from = from;
    self->to = totals->points;
    FUN_0022f0ac(self);
    self->shown = 1;
    self->plate->width = DAT_003f3510;
    self->plate->height = DAT_003f3514;
    self->plate->scale = Clamp(DAT_003f3520, DAT_00398eb4, DAT_00398eb8);
    FUN_00108dac(self);
    Vec4 above = Add(place, Vec4(0.0f, 0.2f, 0.0f, 0.0f));
    FUN_0022f110(self, &above);
    self->time = DAT_00398e2c;
    FUN_0022f0e4(self);
    int value[2] = { self->from, self->to - self->from };
    for (int i = 0; i < NUMBER_DIGITS; i++) {
        int rest = (int)((double)value[0] / FUN_0000c094(10.0, (double)i));
        int figure = rest % 10;
        int n = 2 * NUMBER_DIGITS - 1 - i;
        int shadow = NUMBER_DIGITS - 1 - i;
        if (i != 0 && rest <= 0) {
            FUN_00105470(self->digit[n], true);
            FUN_00105470(self->digit[shadow], true);
        } else {
            Digit **digit = &self->digit[n];
            FUN_00105470(*digit, false);
            Digit **dark = &self->digit[shadow];
            FUN_00105470(*dark, false);
            (*digit)->SetTile(figure + DAT_00398dbc[n].tile);
            (*dark)->SetTile(figure + DAT_00398dbc[shadow].tile);
        }
        unsigned color = self->digit[n]->color;
        unsigned darkColor = self->digit[shadow]->color;
        self->digit[n]->color = Clear(color);
        self->digit[shadow]->color = Clear(darkColor);
    }
}
