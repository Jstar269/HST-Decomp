/* HSTMATCH module=EBOOT.BIN start=0x0008ea50 end=0x0008ef40 symbol=FUN_0008ea50 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One step of the ball: takes over the ground of the court when it changes, moves the ball along its route, reports a
   bounce in or out of the court, and shows the trail once the rally is long enough. */
#include "hst/avatar_route.h"
#include "hst/ball.h"
#include "hst/court_view.h"
#include "hst/rule_obj.h"
#include "hst/scene.h"

struct Vec4 {
    float x, y, z, w;
    Vec4(const BallVec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

#define OUT_MARGIN 5.0f         /* distance outside the court area at which the rally ends */
#define COURT_HALF_X 7.4863997f
#define COURT_HALF_Z 11.8871994f
#define FRAME_TIME 0.0333333351f

struct Range {
    float x, z;
};

struct GroundEntry {
    char pad00[10];
    short level;            /* 0x0a */
    short speed;            /* 0x0c */
    short bounce;           /* 0x0e */
};

/* Effect of a service that lands on a ground. */
struct GroundRow {
    char pad00[0xc];
    unsigned char dead;     /* 0x0c */
    signed char deadInside; /* 0x0d */
    char pad0e[2];
};

extern "C" {
extern CourtView *DAT_003402a0;
extern void *DAT_0034a7ec;
extern int DAT_002d5a8c;
extern float DAT_003412b0[];
extern float DAT_003412c4[];
extern RuleObj *DAT_00338b44;
extern Scene *DAT_003386b0;
extern void *DAT_00338c20;
extern GroundRow DAT_002ef1d0[];

GroundEntry *FUN_0027edbc(void *, int);
void FUN_000c1fdc(float);
void FUN_000c2074(float);
void FUN_000c210c(float);
void FUN_00090560(Ball *, int);
void FUN_000550c8(void *, Vec4);
void FUN_00090214(Ball *, int, int);
void FUN_0009044c(Ball *, int);
void FUN_000dcc6c(RuleObj *);
void FUN_000dcd6c(RuleObj *, bool, int);
void FUN_001b5ff0(Obj *, BallBounce *, Vec4);
void FUN_000fb2d0(void *, BallBounce *, Vec4);
void FUN_000c24f0(Ball *, Vec4 *, Vec4 *, int *, float, float, float, float);
float fabsf(float);
}

inline unsigned char InCourt(const BallBouncePos &p)
{
    if (fabsf(p.v[0]) <= COURT_HALF_X && fabsf(p.v[2]) <= COURT_HALF_Z)
        return 1;
    return 0;
}

inline bool Dead(BallBouncePos p, const BallBounce *b)
{
    bool inside = false;
    if (InCourt(p))
        inside = DAT_002ef1d0[b->ground].deadInside != 0;
    return DAT_002ef1d0[b->ground].dead || inside;
}

extern "C" void FUN_0008ea50(Ball *self)
{
    if (self->unk260 != DAT_003402a0->mode) {
        self->unk260 = DAT_003402a0->mode;
        GroundEntry *e = FUN_0027edbc(DAT_0034a7ec, self->unk260);
        int speed = e->speed;
        int bounce = e->bounce;
        int level;
        switch (e->level) {
        case 0: level = 0; break;
        case 1: level = 1; break;
        case 2: level = 2; break;
        }
        DAT_002d5a8c = (level + 3) % 3;
        FUN_000c1fdc(DAT_003412b0[speed]);
        FUN_000c2074(DAT_003412c4[bounce]);
        FUN_000c210c(DAT_003412c4[bounce]);
    }
    if (self->unk264 > 0) {
        self->unk264--;
        return;
    }
    switch (self->unk22c) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
    case 4: {
        FUN_00090560(self, 1);
        FUN_000550c8(self->sound, self->pos);
        if (self->unk284) {
            if (self->unk1d4 == 1) {
                self->unk1d4 = 0;
                FUN_00090214(self, self->unk268, 0);
                FUN_0009044c(self, 1);
            }
            FUN_000dcc6c(DAT_00338b44);
        }
        if (self->unk22c == 4) {
            if (self->unk1d0)
                FUN_00090214(self, self->unk268, self->unk004);
        }
        if (self->unk004 == 1) {
            if (self->unk22c == 4 && !self->unk284) {
                const BallBounce *b = &self->bounce;
                FUN_000dcd6c(DAT_00338b44, !Dead(b->pos, b), -1);
                FUN_0009044c(self, 1);
            }
            if (DAT_003386b0->sound)
                FUN_001b5ff0(DAT_003386b0->sound, &self->bounce, self->vel);
            if (DAT_00338c20)
                FUN_000fb2d0(DAT_00338c20, &self->bounce, self->vel);
        } else if (self->unk22c == 4) {
            Range areaMin, areaMax;
            areaMin.x = DAT_003402a0->minX;
            areaMin.z = DAT_003402a0->minZ;
            areaMax.x = DAT_003402a0->maxX;
            areaMax.z = DAT_003402a0->maxZ;
            Range lo = areaMin;
            Range hi = areaMax;
            lo.x -= OUT_MARGIN;
            hi.x += OUT_MARGIN;
            lo.z -= OUT_MARGIN;
            hi.z += OUT_MARGIN;
            float x = self->pos.x;
            float z = self->pos.z;
            if (x < lo.x || x > hi.x || z < lo.z || z > hi.z)
                FUN_000dcd6c(DAT_00338b44, 1, -1);
        }
        if (self->unk22c == 4) {
            int trail = 0;
            if (self->unk288 > 10)
                trail = 1;
            if (trail) {
                Vec4 from(self->pos);
                Vec4 to(from);
                to.z += 0.001f * (from.z < 0.0f ? -1 : 1);
                int f = self->unk134;
                FUN_000c24f0(self, &from, &to, &f, 0.0f, self->unk120, self->unk124, FRAME_TIME);
            }
            if (self->unk004 == 3)
                FUN_000dcd6c(DAT_00338b44, 0, -1);
        }
        break;
    }
    }
}
