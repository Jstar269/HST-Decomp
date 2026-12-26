/* HSTMATCH module=EBOOT.BIN start=0x000c3728 end=0x000c3a1c symbol=FUN_000c3728 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: a check whose value is thrown away (as a release assert leaves it) splits the block after the first two loads. */
/* Finds where a flying body meets the court: the extra triangles of the court first, when there is a world, then the
   ground plane, with the bounce and the friction of the surface that was hit. */
#pragma inline_depth(8)

#define NO_HIT 3.4028235e38f
#define ASSERT(cond) ((void)(cond))

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void Set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
} __attribute__((aligned(16)));

struct RayHit {
    Vec4 point;                 /* 0x00 */
    Vec4 unk10;
    Vec4 normal;                /* 0x20 */
    float distance;             /* 0x30 part of the way, NO_HIT for none */
    float unk34;
    int surface;                /* 0x38 */
};

struct Ray {
    Vec4 origin;                /* 0x00 w is the radius */
    Vec4 way;                   /* 0x10 */
};

struct World;

struct Body {
    char pad000[0x1d4];
    int hits;                   /* 0x1d4 */
};

/* How each surface throws a body back. */
struct SurfaceParam {
    float bounce;
    float friction;
    float unk8[2];
};

enum { kCourtHard = 0, kCourtClay = 1, kCourtGrass = 2 };

extern "C" {
extern int DAT_002d5a8c;                /* kind of the court */
extern SurfaceParam DAT_002ef1e0[];
extern float DAT_003412e4, DAT_003412ec, DAT_003412f4;
extern float DAT_003412e8, DAT_003412f0, DAT_003412f8;
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 FUN_0004d414(const RayHit &, const Ray &);
bool FUN_000c3a1c(Body *, RayHit *, const Ray *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022418(&a, &a, &b); return a; }

/* Height at the start and at the end of the way. */
static inline void EndHeight(const Ray &ray, float &to, float &from, float *back)
{
    *back = 1.0f;
    float x = ray.origin.x;
    from = ray.origin.y;
    ASSERT(x == x && from == from);
    Vec4 end;
    end.x = x;
    end.y = from;
    end.z = ray.origin.z;
    end.w = ray.origin.w;
    end += ray.way;
    end.w = 1.0f;
    to = end.y;
}

static inline float CourtBounce()
{
    switch (DAT_002d5a8c) {
    case kCourtClay:
        return DAT_003412e4;
    case kCourtHard:
        return DAT_003412ec;
    case kCourtGrass:
        return DAT_003412f4;
    }
    return 0.0f;
}

static inline float CourtFriction()
{
    switch (DAT_002d5a8c) {
    case kCourtClay:
        return DAT_003412e8;
    case kCourtHard:
        return DAT_003412f0;
    case kCourtGrass:
        return DAT_003412f8;
    }
    return 0.0f;
}

/* Friction after the first bounce; the same values. */
static inline float CourtFrictionLater()
{
    switch (DAT_002d5a8c) {
    case kCourtClay:
        return DAT_003412e8;
    case kCourtHard:
        return DAT_003412f0;
    case kCourtGrass:
        return DAT_003412f8;
    }
    return 0.0f;
}

static inline int CourtSurface()
{
    switch (DAT_002d5a8c) {
    case kCourtClay:
        return 12;
    case kCourtHard:
        return 1;
    case kCourtGrass:
        return 34;
    }
    return 0;
}

extern "C" bool FUN_000c3728(Body *self, RayHit *hit, float *bounce, float *friction, float *back, const Ray *ray,
                             World *world)
{
    float to, from;
    EndHeight(*ray, to, from, back);
    if (world) {
        if (FUN_000c3a1c(self, hit, ray)) {
            int surface = hit->surface;
            *bounce = DAT_002ef1e0[surface].bounce;
            *friction = DAT_002ef1e0[surface].friction;
        }
    }
    float ground = -ray->origin.w;
    if (to >= ground) {
        float t = ray->way.y != 0.0f ? (ground - from) / ray->way.y : 0.0f;
        if (t <= hit->distance) {
            hit->distance = t;
            hit->unk34 = 0.0f;
            hit->point = FUN_0004d414(*hit, *ray);
            hit->unk10 = hit->point;
            hit->unk10.y = 0.0f;
            hit->normal = Vec4(0.0f, -1.0f, 0.0f, 0.0f);
            hit->surface = CourtSurface();
            *friction = self->hits <= 0 ? CourtFriction() : CourtFrictionLater();
            *bounce = CourtBounce();
        }
    }
    return NO_HIT != hit->distance;
}
