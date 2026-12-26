/* HSTMATCH module=hstp_trans_main.prx start=0x00090494 end=0x00090ad0 symbol=FUN_00090494 lang=c++ data=0x00378960 */
/* Reconstruction by an AI agent: port of ball_state_step_0008ea50.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

#define BULK_OF_BOUND 5u        /* entries of the ground speed and bounce tables */
#define OUT_MARGIN 5.0f         /* distance outside the court area at which the rally ends */
#define COURT_HALF_X 7.4863997f
#define COURT_HALF_Z 11.8871994f
#define FRAME_TIME 0.0333333351f

#define BALL_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0008f568(DAT_00378890, text, DAT_003788e0, line); for (;;) {} } } while (0)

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
extern CourtView *DAT_003e95e0;
extern void *DAT_003f3b1c;
extern int DAT_0037c3dc;
extern float DAT_003ea5f0[];
extern float DAT_003ea604[];
extern RuleObj *DAT_003e1e84;
extern Scene *DAT_003e19f0;
extern void *DAT_003e1f60;
extern GroundRow DAT_003972c4[];

GroundEntry *FUN_00290230(void *, int);
void FUN_000c567c(float);
void FUN_000c57a8(float);
void FUN_000c58a8(float);
void FUN_000921cc(Ball *, int);
void FUN_00055be8(void *, Vec4);
void FUN_00091e14(Ball *, int, int);
void FUN_000920b8(Ball *, int);
void FUN_000e0d70(RuleObj *);
void FUN_000e0eb4(RuleObj *, bool, int);
void FUN_001c3cb0(Obj *, BallBounce *, Vec4);
void FUN_00100a38(void *, BallBounce *, Vec4);
void FUN_000c5cc0(Ball *, Vec4 *, Vec4 *, int *, float, float, float, float);
float fabsf(float);
void FUN_0008f568(const char *, ...);
extern const char DAT_00378890[];   /* assertion "%s" failed: file "%s", line %d */
extern const char DAT_003788e0[];   /* Ball.cpp */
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
        inside = DAT_003972c4[b->ground].deadInside != 0;
    return DAT_003972c4[b->ground].dead || inside;
}

extern "C" void FUN_00090494(Ball *self)
{
    if (self->unk260 != DAT_003e95e0->mode) {
        self->unk260 = DAT_003e95e0->mode;
        GroundEntry *e = FUN_00290230(DAT_003f3b1c, self->unk260);
        BALL_ASSERT(e != 0, "pParam != 0", 303);
        int speed = e->speed;
        int bounce = e->bounce;
        BALL_ASSERT(1 <= speed && speed <= BULK_OF_BOUND, "1 <= indexE && indexE <= BULK_OF(g_CommonShotParameter.m_Bound)", 308);
        BALL_ASSERT(1 <= bounce && bounce <= BULK_OF_BOUND, "1 <= indexM && indexM <= BULK_OF(g_CommonShotParameter.m_Fast)", 309);
        int level;
        switch (e->level) {
        case 0: level = 0; break;
        case 1: level = 1; break;
        case 2: level = 2; break;
        default: BALL_ASSERT(false, "false", 324);
        }
        DAT_0037c3dc = (level + 3) % 3;
        FUN_000c567c(DAT_003ea5f0[speed]);
        FUN_000c57a8(DAT_003ea604[bounce]);
        FUN_000c58a8(DAT_003ea604[bounce]);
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
        FUN_000921cc(self, 1);
        FUN_00055be8(self->sound, self->pos);
        if (self->unk284) {
            if (self->unk1d4 == 1) {
                self->unk1d4 = 0;
                FUN_00091e14(self, self->unk268, 0);
                FUN_000920b8(self, 1);
            }
            FUN_000e0d70(DAT_003e1e84);
        }
        if (self->unk22c == 4) {
            if (self->unk1d0)
                FUN_00091e14(self, self->unk268, self->unk004);
        }
        if (self->unk004 == 1) {
            if (self->unk22c == 4 && !self->unk284) {
                const BallBounce *b = &self->bounce;
                FUN_000e0eb4(DAT_003e1e84, !Dead(b->pos, b), -1);
                FUN_000920b8(self, 1);
            }
            if (DAT_003e19f0->sound)
                FUN_001c3cb0(DAT_003e19f0->sound, &self->bounce, self->vel);
            if (DAT_003e1f60)
                FUN_00100a38(DAT_003e1f60, &self->bounce, self->vel);
        } else if (self->unk22c == 4) {
            Range areaMin, areaMax;
            areaMin.x = DAT_003e95e0->minX;
            areaMin.z = DAT_003e95e0->minZ;
            areaMax.x = DAT_003e95e0->maxX;
            areaMax.z = DAT_003e95e0->maxZ;
            BALL_ASSERT(areaMin.x <= areaMax.x, "areaMin.x <= areaMax.x", 434);
            BALL_ASSERT(areaMin.z <= areaMax.z, "areaMin.z <= areaMax.z", 435);
            Range lo = areaMin;
            Range hi = areaMax;
            lo.x -= OUT_MARGIN;
            hi.x += OUT_MARGIN;
            lo.z -= OUT_MARGIN;
            hi.z += OUT_MARGIN;
            float x = self->pos.x;
            float z = self->pos.z;
            if (x < lo.x || x > hi.x || z < lo.z || z > hi.z)
                FUN_000e0eb4(DAT_003e1e84, 1, -1);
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
                FUN_000c5cc0(self, &from, &to, &f, 0.0f, self->unk120, self->unk124, FRAME_TIME);
            }
            if (self->unk004 == 3)
                FUN_000e0eb4(DAT_003e1e84, 0, -1);
        }
        break;
    }
    }
}
