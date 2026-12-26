/* HSTMATCH module=hstp_trans_main.prx start=0x0021aed0 end=0x0021c298 symbol=FUN_0021aed0 lang=c++ rodata=0x002d9900 */
/* Reconstruction by an AI agent: port of ai_hit_place_0020c360.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* PlayerAI: chooses the place where the computer player meets the ball. Tries a smash first, then draws one of nine ways
   to choose the place from the weights of the AI parameters until one works, and at last moves the place to the side of
   the forehand and adds a random error. */
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Mul FUN_00022478
#include "hst/player_ai.h"

/* Character record; the lengths are in centimetres. */
struct CharaRecord {
    char pad00[0x24];
    float reachDown;        /* 0x24 */
    char pad28[4];
    float reachSide;        /* 0x2c */
};

extern "C" {
extern Rules *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern Vec4 DAT_003e1aa0;               /* place of the smash; w is above zero when it is set */
extern const float DAT_002cfcb8;
extern float DAT_003ea540, DAT_003ea5dc;
extern float DAT_00397ad4, DAT_00397ad8, DAT_00397adc, DAT_00397ae0, DAT_00397ae4, DAT_00397ae8, DAT_00397aec;
extern const char DAT_003978bc[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003978fc[];       /* "PlayerAI.cpp" */
extern const char DAT_00397a44[];       /* "false" */
extern const char DAT_00397af0[];       /* "smash\n" */
extern const char DAT_00397afc[];       /* "%d: go forward\n" */
extern const char DAT_00397b0c[];       /* "%d: keep the depth\n" */
extern const char DAT_00397b1c[];       /* "%d: service line\n" */
extern const char DAT_00397b30[];       /* "%d: base line\n" */
extern const char DAT_00397b44[];       /* "%d: short move\n" */
extern const char DAT_00397b54[];       /* "%d: forehand\n" */
extern const char DAT_00397b60[];       /* "%d: match the height\n" */
extern const char DAT_00397b70[];       /* "%d: high hit\n" */
extern const char DAT_00397b80[];       /* "%d: strong shot\n" */
extern const char DAT_00397b90[];       /* "???\n" */
extern const char DAT_00397b98[];       /* " match the forehand\n" */
void *FUN_000114c0(void *, int, unsigned);
unsigned FUN_0001342c(void);
float FUN_000a9ec0(PlayerAI *);
int FUN_000aa268(PlayerAI *, PathPoint *, Ball *, const Vec4 &, int, int);
int FUN_000aa494(PlayerAI *, PathPoint *, Ball *, const Vec4 &, int, float, float);
int FUN_000aa6e0(PlayerAI *, PathPoint *, Ball *, const Vec4 &, int, float);
int FUN_000aa8d4(PlayerAI *, PathPoint *, Ball *, float, int);
int FUN_000aaa74(PlayerAI *, const Vec4 *, int);
float FUN_000aacac(float, PlayerAI *);
int FUN_000ab60c(PlayerAI *, const Vec4 *);
void FUN_000b01d8(PlayerAI *, float *, float *, float *, float *, int, int, const Vec4 &);
CharaRecord *FUN_000b6e80(PlayerAI *);
int FUN_000dfc74(Rules *, int);
int FUN_000e1f50(Rules *, const Vec4 *, int);
float FUN_001703f0(CharaRecord *, Racket *);
float FUN_001709a0(CharaRecord *, int);
float FUN_00170a30(CharaRecord *, int, Racket *);
void FUN_002164c4(const char *, ...);
float FUN_0021c298(PlayerAI *);
AIParam *FUN_002248ac(PlayerAI *);
AIParam *FUN_0022492c(PlayerAI *);
float sqrtf(float);
}

/* Ways to choose the place of the hit. */
enum {
    PLACE_FORWARD,
    PLACE_KEEP_DEPTH,
    PLACE_SERVICE_LINE,
    PLACE_BASE_LINE,
    PLACE_SHORT_MOVE,
    PLACE_FOREHAND,
    PLACE_HEIGHT,
    PLACE_HIGH_HIT,
    PLACE_STRONG,
    PLACE_COUNT
};

/* Lengths of the court in metres. */
#define SERVICE_LINE 6.4007998f
#define BASE_LINE 11.8871994f

#define CENTIMETRE 0.01f
#define FRAMES_PER_SECOND 30.0f

static inline float Max(const float &a, float b) { return a > b ? a : b; }
/* The same for the sum of two rows of whole numbers. */
static inline float MaxOdds(const float &a, int sum)
{
    return a > sum ? a : sum;
}
static inline const float &MaxRef(const float &a, const float &b) { return a < b ? b : a; }
static inline const float &MinRef(const float &a, const float &b) { return b < a ? b : a; }

static inline float Rand01(void) { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float RandRange(float lo, float hi)
{
    return lo + 4.656613e-10f * (hi - lo) * (float)(int)(FUN_0001342c() & 0xfffff800);
}
static inline bool Chance(float rate) { return Rand01() < 0.01f * rate; }

static inline float GroundLength2(const Vec4 &v) { return v.x * v.x + v.z * v.z; }

/* The place set for the smash, if there is one. */
static inline const Vec4 *SmashPlace(void) { return DAT_003e1aa0.w > 0.0f ? &DAT_003e1aa0 : 0; }

extern "C" bool FUN_0021aed0(PlayerAI *self, Vec4 *out)
{
    char enabled[PLACE_COUNT];
    Ball *ball = DAT_003e19f0->ball;
    *out = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    const BallTrack &track = ball->track;
    float reach = FUN_000aacac(CENTIMETRE * DAT_003ea5dc, self);
    bool found, canShift, canTurn;
    canTurn = canShift = true;
    found = false;
    float shift = 0.8f * (reach * self->HandSign());
    int frame = -1;
    self->placed = 1;
    self->noPlace = 0;
    self->tooLow = 0;
    self->inRange = 0;
    self->strong = 0;
    self->smash = 0;
    self->forehand = 1;

    PathPoint hit;
    bool coming = false;
    for (int i = ball->frame; i < track.path.Size(); i++) {
        hit = track.path.At(i);
        if (hit.pos.z * self->dir.z < 0.0f) {
            coming = true;
            break;
        }
    }
    if (!coming) {
        *out = self->pos;
        return 1;
    }

    if (!(unsigned char)FUN_000dfc74(DAT_003e1e84, 4)) {
        if (Chance(Max(DAT_00397ad4, FUN_0022492c(self)->smash + FUN_002248ac(self)->smash))) {
            const Vec4 *place = SmashPlace();
            if (place) {
                bool in = true;
                if (track.bounces.Size() > 0) {
                    Vec4 bounce = track.bounces.At(0).pos;
                    bounce *= DAT_003e19f0->player.list[self->number ^ 1]->Dir();
                    if (!FUN_000e1f50(DAT_003e1e84, &bounce, DAT_003e1e84->rally == 1))
                        in = false;
                }
                if (in && FUN_000aa268(self, &hit, ball, *place, 0, 0) && FUN_000aaa74(self, &hit.pos, hit.frame) >= 0) {
                    FUN_002164c4(DAT_00397af0);
                    found = true;
                    *out = *place;
                    canShift = false;
                    canTurn = false;
                    out->y = hit.pos.y;
                    frame = hit.frame;
                    self->forehand = 1;
                    self->smash = 1;
                }
            }
        }
    }

    if (!found) {
        FUN_000114c0(enabled, 1, sizeof(enabled));
        if (self->pos.z > -SERVICE_LINE || self->plan == 4 || self->plan == 5) {
            enabled[PLACE_BASE_LINE] = 0;
            enabled[PLACE_HEIGHT] = 0;
            enabled[PLACE_HIGH_HIT] = 0;
        }
        if (DAT_003e1e84->rally == 1) {
            enabled[PLACE_FORWARD] = 0;
            enabled[PLACE_SERVICE_LINE] = 0;
        }
        int total = 0;
        for (int i = 0; i < PLACE_COUNT; i++) {
            if (enabled[i])
                total += MaxOdds(DAT_00397ad8, FUN_0022492c(self)->place[i] + FUN_002248ac(self)->place[i]);
        }
        float vx = ball->speed.x, vz = ball->speed.z;
        float speed = MaxRef(DAT_00397adc, sqrtf(vx * vx + vz * vz) / FRAMES_PER_SECOND);
        int margin = -FUN_000a9ec0(self) / speed;

        for (int n = 0; n < PLACE_COUNT; n++) {
            if (total <= 0)
                break;
            int roll = total * Rand01();
            int way;
            for (way = 0; way < PLACE_COUNT - 1; way++) {
                if (enabled[way]) {
                    roll -= MaxOdds(DAT_00397ae0, FUN_0022492c(self)->place[way] + FUN_002248ac(self)->place[way]);
                    if (roll < 0)
                        break;
                }
            }
            if (n == 0) {
                switch (self->plan) {
                case 1:
                case 2:
                    if (self->unk8c8 == 1 && enabled[PLACE_STRONG])
                        way = PLACE_STRONG;
                    break;
                }
            }

            switch (way) {
            case PLACE_FORWARD:
                if (FUN_000aa8d4(self, &hit, ball, DAT_002cfcb8, margin)) {
                    FUN_002164c4(DAT_00397afc, n);
                    found = true;
                    *out = hit.pos;
                    canTurn = false;
                    frame = hit.frame;
                }
                break;
            case PLACE_KEEP_DEPTH:
                if (FUN_000aa8d4(self, &hit, ball, self->pos.z, margin)) {
                    FUN_002164c4(DAT_00397b0c, n);
                    found = true;
                    *out = hit.pos;
                    frame = hit.frame;
                }
                break;
            case PLACE_SERVICE_LINE:
                if (FUN_000aa8d4(self, &hit, ball, -SERVICE_LINE, margin)) {
                    FUN_002164c4(DAT_00397b1c, n);
                    found = true;
                    *out = hit.pos;
                    frame = hit.frame;
                }
                break;
            case PLACE_BASE_LINE:
                if (FUN_000aa8d4(self, &hit, ball, -BASE_LINE, margin)) {
                    FUN_002164c4(DAT_00397b30, n);
                    found = true;
                    *out = hit.pos;
                    frame = hit.frame;
                }
                break;
            case PLACE_SHORT_MOVE:
                if (FUN_000aa268(self, &hit, ball, self->pos * self->dir, 1, margin)) {
                    FUN_002164c4(DAT_00397b44, n);
                    found = true;
                    *out = hit.pos;
                    canTurn = false;
                    frame = hit.frame;
                }
                break;
            case PLACE_FOREHAND: {
                Vec4 pos = self->pos;
                float dx = 0.8f * (reach * self->HandSign());
                pos.x += dx;
                pos *= self->dir;
                if (FUN_000aa268(self, &hit, ball, pos, 1, margin)) {
                    FUN_002164c4(DAT_00397b54, n);
                    found = true;
                    *out = hit.pos;
                    canShift = false;
                    canTurn = false;
                    out->x -= dx * self->dir.x;
                    frame = hit.frame;
                    self->forehand = 1;
                }
                break;
            }
            case PLACE_HEIGHT: {
                float x, z, low, high;
                FUN_000b01d8(self, &x, &z, &low, &high, 0, 0, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
                if (FUN_000aa494(self, &hit, ball, self->pos * self->dir, margin, low, high)) {
                    FUN_002164c4(DAT_00397b60, n);
                    found = true;
                    *out = hit.pos;
                    frame = hit.frame;
                }
                break;
            }
            case PLACE_HIGH_HIT: {
                float x, z, low, high;
                FUN_000b01d8(self, &x, &z, &low, &high, 0, 0, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
                if (FUN_000aa6e0(self, &hit, ball, self->pos * self->dir, margin, 5.0f * CENTIMETRE + z)) {
                    FUN_002164c4(DAT_00397b70, n);
                    found = true;
                    *out = hit.pos;
                    frame = hit.frame;
                }
                break;
            }
            case PLACE_STRONG: {
                float scale = 1.0f - 0.5f * (0.01f * FUN_001709a0(FUN_000b6e80(self), 0));
                float dx = CENTIMETRE * FUN_000b6e80(self)->reachSide;
                dx = scale * dx;
                dx *= self->HandSign();
                float best = 3.4028235e+38f;
                for (int i = 0; i < 2; i++) {
                    Vec4 pos = self->pos;
                    pos.x += dx;
                    pos *= self->dir;
                    if (FUN_000aa268(self, &hit, ball, pos, 1, margin)) {
                        Vec4 place = hit.pos;
                        place.x -= dx * self->dir.x;
                        float dist = GroundLength2(place - self->pos * self->dir);
                        if (best > dist) {
                            best = dist;
                            found = true;
                            *out = place;
                            canShift = false;
                    canTurn = false;
                            frame = hit.frame;
                            self->forehand = i == 0;
                        }
                    }
                    dx = -dx;
                }
                if (found) {
                    FUN_002164c4(DAT_00397b80, n);
                    self->strong = 1;
                }
                break;
            }
            default:
                FUN_002164c4(DAT_003978bc, DAT_00397a44, DAT_003978fc, 2753);
                for (;;)
                    ;
            }
            if (found) {
                frame += margin;
                break;
            }
            enabled[way] = 0;
            total -= MaxOdds(DAT_00397ae4, FUN_0022492c(self)->place[way] + FUN_002248ac(self)->place[way]);
            float back = 0.01f * FUN_00170a30(FUN_000b6e80(self), 0, self->racket);
            margin = back / (0.01f * FUN_001703f0(FUN_000b6e80(self), self->racket));
        }

        if (!found) {
            self->noPlace = 1;
            if (FUN_000aa268(self, &hit, ball, self->pos * self->dir, 0, 0)) {
                int sign = hit.pos.x * self->dir.x - self->pos.x < 0.0f ? -1 : 1;
                float side = sign * FUN_000aacac(CENTIMETRE * DAT_003ea5dc, self);
                Vec4 place = hit.pos;
                place.x -= side * self->dir.x;
                bool ok = FUN_000aaa74(self, &place, hit.frame) >= 0;
                float rate = MaxOdds(DAT_00397ae8, FUN_0022492c(self)->unk94 + FUN_002248ac(self)->unk94);
                bool use;
                if (rate == 1.0f) {
                    use = ok;
                } else {
                    use = true;
                    if (!ok)
                        self->unk804 = 1;
                }
                if (use) {
                    *out = hit.pos;
                    found = true;
                    canTurn = false;
                    frame = hit.frame;
                    FUN_002164c4(DAT_00397b90);
                }
            }
        }
    }

    if (found) {
        if (canTurn && !self->IsForehand(out->x * self->dir.x - self->pos.x)) {
            float rate = MaxOdds(DAT_00397aec, FUN_0022492c(self)->foreFrames + FUN_002248ac(self)->foreFrames);
            if (FUN_000aaa74(self, out, frame) >= (int)(FRAMES_PER_SECOND * rate / FRAMES_PER_SECOND)) {
                out->x -= shift * self->dir.x;
                canShift = false;
                self->forehand = 1;
                FUN_002164c4(DAT_00397b98);
            }
        }
        *out *= self->dir;
        if (canShift) {
            float dx = out->x - self->pos.x;
            float side = 0.8f * reach;
            int sign = dx < 0.0f ? -1 : 1;
            out->x -= side * sign;
            self->forehand = self->IsForehand(dx);
        }
        if (self->plan == 4 || self->plan == 5) {
            if (out->z < self->pos.z - 30.0f * CENTIMETRE)
                self->plan = 0;
        }
        float error = FUN_0021c298(self);
        *out += Vec4(RandRange(-error, error), 0.0f, RandRange(-error, error), 0.0f);
        out->z = MinRef(out->z, DAT_002cfcb8);
        float down = -(CENTIMETRE * FUN_000b6e80(self)->reachDown);
        float limit = 1.0f - 0.01f * DAT_003ea540;
        limit *= down;
        if (out->y < limit)
            self->tooLow = 1;
        if (FUN_000ab60c(self, out))
            self->inRange = 1;
    }
    return found;
}
