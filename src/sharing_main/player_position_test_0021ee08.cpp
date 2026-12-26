/* HSTMATCH module=hstp_trans_main.prx start=0x0021ee08 end=0x0021f37c symbol=FUN_0021ee08 lang=c++ */
/* Reconstruction by an AI agent: port of player_position_test_002101cc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
extern "C" float fabsf(float);

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Model;
struct Ball;

struct Player {
    char pad000[0x144];
    int side;              /* 0x144 */
    char pad148[0x4e8 - 0x148];
    int unk4e8;            /* 0x4e8 */
    char pad4ec[0x580 - 0x4ec];
    Vec4 pos;              /* 0x580 */
    Vec4 last;             /* 0x590 */
    Vec4 dir;              /* 0x5a0 sign of the player's half of the court */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;          /* 0x5bc */
    char pad5c0[0x869 - 0x5c0];
    unsigned char unk869;  /* 0x869 */
    char pad86a[0x880 - 0x86a];
    float unk880;          /* 0x880 */
};

struct Game {
    char pad00[0x70];
    Player *player[4];     /* 0x70 */
    char pad80[8];
    Ball *ball;            /* 0x88 */
};

extern "C" {
extern Game *DAT_003e19f0;
const Vec4 *FUN_0009575c(Model *);
bool FUN_000a9f70(Player *, Ball *);
int FUN_000aae88(Player *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022478(&r, &a, &b);
    return r;
}

static inline float Side(const Vec4 &v, float side) { return v.x * side; }

/* Tests a condition on the sideways position of the player and the opponent; unknown codes are true. */
extern "C" unsigned char FUN_0021ee08(Player *self, int code)
{
    unsigned char result = 0;
    Player *opponent = DAT_003e19f0->player[self->side ^ 1];
    float own;
    float x;
    float side = self->dir.x;
    x = FUN_0009575c(opponent->model)->x;
    x *= side;
    own = self->pos.x;
    bool hit = FUN_000a9f70(self, DAT_003e19f0->ball);
    switch (code) {
    default:
        result = 1;
        break;
    case 209:
        result = x < own;
        break;
    case 210:
        result = own < x;
        break;
    case 211: {
        float side = self->dir.x;
        result = Side((opponent->pos - opponent->last) * opponent->dir, side) < 0.0f;
        break;
    }
    case 212: {
        float side = self->dir.x;
        result = Side((opponent->pos - opponent->last) * opponent->dir, side) > 0.0f;
        break;
    }
    case 231:
        result = hit;
        break;
    case 232:
        result = hit;
        break;
    case 233:
        result = hit;
        break;
    case 234:
        result = !hit;
        break;
    case 235:
        result = !hit;
        break;
    case 236:
        result = !hit;
        break;
    case 237:
        result = hit;
        break;
    case 238:
        result = hit;
        break;
    case 239:
        result = !hit;
        break;
    case 240:
        result = !hit;
        break;
    case 241:
        result = FUN_000aae88(self, &self->pos);
        break;
    case 242:
        result = FUN_000aae88(self, &self->pos);
        break;
    case 243:
        result = FUN_000aae88(self, &self->pos);
        break;
    case 244:
        result = !FUN_000aae88(self, &self->pos);
        break;
    case 245:
        result = !FUN_000aae88(self, &self->pos);
        break;
    case 246:
        result = !FUN_000aae88(self, &self->pos);
        break;
    case 247:
        result = 0;
        break;
    case 248:
        result = 0;
        break;
    case 249:
        result = 0;
        break;
    case 251:
        result = x > 0.0f;
        break;
    case 252:
        result = x < 0.0f;
        break;
    case 253:
        result = opponent->unk4e8 == 11;
        break;
    case 254:
        if (self->unk869 != 0 && self->unk880 > self->pos.x && self->unk880 > 2.6148f)
            result = 1;
        break;
    case 255:
        if (self->unk869 != 0 && self->unk880 < self->pos.x && self->unk880 < -2.6148f)
            result = 1;
        break;
    case 256:
    case 257:
        result = fabsf(self->pos.z) < 6.4007998f && fabsf(opponent->pos.z) < 6.4007998f;
        break;
    }
    return result;
}
