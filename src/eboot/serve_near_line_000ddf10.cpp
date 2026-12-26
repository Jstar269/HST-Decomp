/* HSTMATCH module=EBOOT.BIN start=0x000ddf10 end=0x000de100 symbol=FUN_000ddf10 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, neighbour of court_in_bounds_000ddd64.cpp; exact match verified; names and types await human review. */
/* One local holds the ball radius and then the two coordinates; the results of the product are passed on field by field. */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));
struct Player {
    char pad000[0x5a0];
    Vec4 side;                          /* 0x5a0 */
};
struct Body {
    char pad000[0x10];
    Vec4 pos;                           /* 0x010 */
    char pad020[0x110 - 0x20];
    float radius;                       /* 0x110 */
    char pad114[0x234 - 0x114];
    int player;                         /* 0x234 */
};
struct Game {
    char pad00[0x70];
    Player *players[6];                 /* 0x70 */
    Body *ball;                         /* 0x88 */
};
struct Court {
    char pad0000[0x1420];
    float sideLine;                     /* 0x1420: widths of the lines */
    float baseLine;                     /* 0x1424 */
};
struct Shot {
    char pad00[0x40];
    Body *ball;                         /* 0x40 */
    char pad44;
    unsigned char singles;              /* 0x45 */
    char pad46[0x63 - 0x46];
    unsigned char onLine;               /* 0x63 */
};

extern "C" {
float fabsf(float);
extern Game *DAT_003386b0;
extern const float DAT_002d279c;        /* 2.7 */
extern Court *DAT_003402a0;
void FUN_00022450(Vec4 *out, const Vec4 *a, const Vec4 *b);
unsigned char FUN_000ddd64(Shot *, const Vec4 *, int serve);
}

inline Vec4 operator*(Vec4 a, Vec4 b)
{
    Vec4 r;
    FUN_00022450(&r, &a, &b);
    return Vec4(r.x, r.y, r.z, r.w);
}

/* Whether the ball lands in the court; notes a landing on one of its lines. */
extern "C" int FUN_000ddf10(Shot *self, int serve)
{
    Vec4 at = self->ball->pos * DAT_003386b0->players[self->ball->player]->side;
    unsigned char in = FUN_000ddd64(self, &at, serve);
    if (!in)
        return 0;
    float value = DAT_003386b0->ball->radius;
    float r = DAT_002d279c * value;
    if (serve) {
        float line = DAT_003402a0->sideLine;
        if (fabsf(at.x) < r + 0.5f * line)
            self->onLine = 1;
    }
    float w = (self->singles || serve) ? 4.5f * 0.9144f : 6.0f * 0.9144f;
    float line = DAT_003402a0->sideLine;
    value = fabsf(at.x);
    if (value > w - (r + line))
        self->onLine = 1;
    float d = serve ? 7.0f * 0.9144f : 13.0f * 0.9144f;
    value = at.z;
    if (value > d - (r + DAT_003402a0->baseLine))
        self->onLine = 1;
    return 1;
}
