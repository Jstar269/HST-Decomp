/* HSTMATCH module=EBOOT.BIN start=0x0015fe3c end=0x00160058 symbol=FUN_0015fe3c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes wf20261026 and sx3); exact match verified; names and types await human review. */
/* Sets the camera's view angle (degrees, clamped) and moves the camera along its view direction so that the
   subject keeps its size: distance * tan(old / 2) / tan(new / 2). */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Camera {
    unsigned char pad00[0x30];
    Vec4 direction;     /* 0x30 */
    Vec4 position;      /* 0x40 */
    float distance;     /* 0x50 */
    unsigned char pad54[0x80 - 0x54];
    float angle;        /* 0x80 degrees */
};
extern "C" {
extern const float DAT_002de878; /* 20: smallest angle */
extern const float DAT_002de87c; /* 100: largest angle */
float FUN_0000c000(float x); /* tanf */
void FUN_00022498(Vec4 *out, const Vec4 *in, float scale);
void FUN_00022518(Vec4 *out, const Vec4 *in); /* normalize */
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b); /* add */
}
static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}
static inline float HalfTan(float angle)
{
    angle = 0.017453292f * angle / 2.0f;
    return FUN_0000c000(angle);
}

extern "C" void FUN_0015fe3c(float angle, Camera *self)
{
    float next = Clamp(angle, DAT_002de878, DAT_002de87c);
    float distance = self->distance;
    float moved = distance * HalfTan(self->angle);
    Vec4 subject;
    Vec4 offset;
    Vec4 back;
    Vec4 reversed;
    Vec4 position;
    Vec4 scaled_back;
    Vec4 forward;
    Vec4 negated;
    Vec4 unit;
    Vec4 scaled;
    Vec4 sum;
    Vec4 scaled_negated;

    moved = moved / HalfTan(next);

    float length = self->distance;
    negated = Vec4(-self->direction.x, -self->direction.y, -self->direction.z, -self->direction.w);
    FUN_00022498(&scaled_negated, &negated, length);
    reversed = scaled_negated;
    FUN_00022518(&unit, &reversed);
    unit.w = 0.0f;
    back = unit;
    FUN_00022498(&scaled_back, &back, moved);
    offset = scaled_back;
    FUN_00022498(&scaled, &self->direction, self->distance);
    forward = scaled;
    FUN_00022418(&sum, &self->position, &forward);
    subject = sum;
    FUN_00022418(&position, &subject, &offset);
    Vec4 result = position;
    self->position = result;
    self->angle = next;
}
