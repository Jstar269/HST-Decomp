/* HSTMATCH module=EBOOT.BIN start=0x000c24f0 end=0x000c29bc symbol=FUN_000c24f0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/body_obj.h"

#define HALF_PI 1.5707964f
#define KMH_TO_MS 0.27777779f
#define TICK 0.033333335f       /* 1/30 s */
#define HALF_TICK 0.016666668f

extern "C" {
extern Float4Rows DAT_002bc410;     /* start value of the body's matrices */
extern const float DAT_002d5a90;    /* shortest flight time */
extern float DAT_00341120;
float sqrtf(float);
float FUN_0000bc34(float);          /* cosf */
float FUN_0000bf34(float);          /* sinf */
float FUN_0000cb44(float);          /* logf */
float FUN_0000c820(float);          /* expf */
void FUN_00022434(Float4 *, const Float4 *, const Float4 *);        /* a - b */
void FUN_00022518(Float4 *, const Float4 *);                        /* normalize */
void FUN_000224f8(Float4 *, const Float4 *, const Float4 *);        /* cross */
void FUN_00022548(Float4 *, const Float4Rows *, const Float4 *);    /* matrix * vector */
void FUN_0004d268(Float4Rows *, const Float4Rows *);                /* inverse */
void FUN_000c35d0(BodyObj *, Float4 *);
}

static inline void SetRow(Float4 &row, Float4 v)
{
    row = v;
}

static inline void SetTranslation(Float4Rows &m, const Float4 &v)
{
    m.r3 = v;
}

static inline const float &Max(const float &a, const float &b)
{
    return a < b ? b : a;
}

/* Launches the body from one point to another with linear drag: builds the frame whose z axis points at the target,
   works out the flight time from the speed (or from the height alone when both are zero), rounds it to a tick and sets
   the start velocity that lands on the target. */
extern "C" void FUN_000c24f0(BodyObj *self, const Float4 *fromArg, const Float4 *toArg, float speed, float value1,
                             float value2, const int *valueArg, float time)
{
    float velX, velY, velZ;
    float driftY, driftX;
    Float4 from = *fromArg;
    Float4 to = *toArg;
    self->unk120 = value1;
    self->unk124 = value2;
    self->unk134 = *valueArg;
    float spin = 0.0f;
    self->unk12c = spin * FUN_0000bc34(HALF_PI);
    self->unk130 = spin * FUN_0000bf34(HALF_PI);
    from.w = 1.0f;
    to.w = 1.0f;
    speed *= KMH_TO_MS;

    self->block50 = DAT_002bc410;
    Float4 dir;
    FUN_00022434(&dir, &to, &from);
    SetRow(self->block50.r2, dir);
    FUN_00022518(&self->block50.r1, &self->block50.r1);
    self->block50.r1.w = 0.0f;
    FUN_000224f8(&self->block50.r0, &self->block50.r1, &self->block50.r2);
    FUN_00022518(&self->block50.r0, &self->block50.r0);
    self->block50.r0.w = 0.0f;
    FUN_000224f8(&self->block50.r2, &self->block50.r0, &self->block50.r1);
    SetTranslation(self->block50, self->block50.r3);
    FUN_0004d268(&self->block90, &self->block50);

    float start = 0.0f;
    float fromY = from.y;
    Float4 diff;
    FUN_00022434(&diff, &to, &from);
    float toY = to.y;
    float dist = sqrtf(diff.x * diff.x + diff.z * diff.z);
    float drag = self->drag;
    float mass = DAT_00341120;
    float k = drag / mass;
    float accel = self->gravity + self->unk120;
    driftX = self->unk124 * k;
    driftY = -accel * k;
    if (start == speed && time <= 0.0f) {
        time = sqrtf(accel * (-2.0f * (toY - fromY))) / accel;
    } else {
        if (time <= 0.0f)
            time = k * -FUN_0000cb44(1.0f - (dist - start) / (k * speed));
        time = TICK * (int)((HALF_TICK + time) / TICK) - 3.3333337e-05f;
        time = Max(DAT_002d5a90, time);
    }
    float decay = -mass / drag;
    velZ = (dist - start) / (k * (1.0f - FUN_0000c820(time * decay)));
    velY = (toY - fromY + driftY * time) / (k * (1.0f - FUN_0000c820(time * decay))) - driftY;
    velX = (start + driftX * time) / (k * (1.0f - FUN_0000c820(time * decay))) - driftX;
    self->vec40.x = velX;
    self->vec40.y = velY;
    self->vec40.z = velZ;
    self->vec30 = from;
    self->vec10 = self->vec30;
    FUN_00022548(&self->vec20, &self->block50, &self->vec40);
    FUN_000c35d0(self, &self->vec20);
    self->unk128 = 0;
    self->unk04 = 0;
    self->unk1d0 = 0;
    self->counter = 0;
}
