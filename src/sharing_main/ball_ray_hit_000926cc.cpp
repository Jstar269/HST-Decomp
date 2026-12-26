/* HSTMATCH module=hstp_trans_main.prx start=0x000926cc end=0x00092cd4 symbol=FUN_000926cc lang=c++ */
/* Reconstruction by an AI agent: port of ball_ray_hit_00090a60.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the reference cast in the test of the ground height (a constant read as a variable), which keeps the two reads apart. */
/* Tests the way of the ball in one step against the court, the stage models and the moving props; tells a prop that it
   was hit and gives the bounce and friction factors of the surface. Returns whether something was hit. */
#pragma inline_depth(8)
#pragma exceptions off

#define NO_HIT 3.40282347e+38f
#define STAGE_MODEL_GROUPS 6
#define PROP_KIND_SOLID_END 150     /* props from this kind on are reported, not collided with */
#define SURFACE_NET 28
#define SURFACE_NET_CORD 49
#define COURT_HALF_WIDTH 5.4863997f
#define COURT_HALF_LENGTH 11.887199f

/* The class is named after the address of its copy constructor. */
struct C_0004c898 {
    float x, y, z, w;
    C_0004c898() {}
    C_0004c898(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    C_0004c898(const C_0004c898 &v);
} __attribute__((aligned(16)));
typedef C_0004c898 HitVec4;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct C_0004c820 {
    Vec4 v[3];
    int type;
    int id;
    C_0004c820(const C_0004c820 &k);
};

struct RayHit {
    C_0004c898 point;       /* 0x00 */
    C_0004c898 normal;      /* 0x10 */
    C_0004c898 side;        /* 0x20 */
    float distance;         /* 0x30 part of the way, NO_HIT for none */
    float unk34;
    int surface;            /* 0x38 */
    int unk3c;
    int unk40;
    C_0004c820 triangle;    /* 0x50 */
};

struct Ray {
    Vec4 origin;            /* 0x00 w is the radius */
    Vec4 way;               /* 0x10 */
};

struct Model;

template <class T> struct List {
    T *data;
    unsigned size;
    unsigned capacity;
    unsigned Size() const { return size; }
    T &operator[](unsigned i) { return data[i]; }
};

struct Gate {
    char pad000[0x444];
    Model *model;           /* 0x444 */
    char pad448[0x454 - 0x448];
    int kind;               /* 0x454 */
};

struct Prop {
    char pad000[0x414];
    Model *model;           /* 0x414 */
};

struct Stage {
    char pad0000[0x4c];
    Model *court;                       /* 0x004c */
    char pad0050[0x110 - 0x50];
    List<Model *> models[STAGE_MODEL_GROUPS]; /* 0x0110 */
    char pad0158[0x138c - 0x158];
    List<Prop *> props;                 /* 0x138c */
    char pad1398[0x13b0 - 0x1398];
    List<Gate *> gates;                 /* 0x13b0 */
};

struct Ball {
    char pad000[0x110];
    float radius;           /* 0x110 */
    float Radius() const { return radius; }
};

struct SurfaceRow {
    unsigned char isCourt;  /* 0x00 */
    float bounce;           /* 0x04 */
    float friction;         /* 0x08 */
    int unkc;
};

extern "C" {
extern const char DAT_00378890[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003788e0[];       /* "Ball" */
extern const char DAT_00378a3c[];       /* "bNet" */
void FUN_0008f568(...);
float fabsf(float);
extern Stage *DAT_003e95e0;
extern const float DAT_00378a38;              /* height of the ground */
extern float DAT_00378884;              /* ball radii around the court that still count as the court */
extern SurfaceRow DAT_003972d0[];
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
Vec4 FUN_0004d78c(const RayHit &, const Ray &);
bool FUN_00056700(Model *, RayHit *, const Ray *, int, int, int, int);
bool FUN_00092468(RayHit *, Model *, const Ray *, const Vec4 *, float);
float FUN_000c5728();
float FUN_000c5828();
void FUN_00236614(Prop *, const Vec4 *, int);
void FUN_00257a18(Gate *, const Vec4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }

extern "C" bool FUN_000926cc(Ball *self, RayHit *hit, float *bounce, float *friction, float *back, const Ray *ray, bool isNet)
{
    if (!isNet) {
        FUN_0008f568(DAT_00378890, DAT_00378a3c, DAT_003788e0, 988);
        for (;;) {}
    }
    *back = 1.0f;
    Vec4 center = ray->origin + ray->way * 0.5f;
    center.w = 1.0f;
    float half = 0.5f * Length(ray->way);
    float size = ray->origin.w;
    float radius = half + size;
    radius *= 1.2f;
    FUN_00056700(DAT_003e95e0->court, hit, ray, 0, 0, 0, 1);
    for (int i = 0; i < STAGE_MODEL_GROUPS; i++) {
        List<Model *> *groups = DAT_003e95e0->models;
        List<Model *> &list = groups[i];
        for (int j = 0; j < list.Size(); j++)
            FUN_00092468(hit, list[j], ray, &center, radius);
    }
    {
        List<Gate *> &list = DAT_003e95e0->gates;
        for (int j = 0; j < list.Size(); j++) {
            Gate *gate = list[j];
            if (gate->kind < PROP_KIND_SOLID_END)
                FUN_00092468(hit, gate->model, ray, &center, radius);
        }
    }
    RayHit other = *hit;
    Gate *hitGate = 0;
    Prop *hitProp = 0;
    {
        List<Gate *> &list = DAT_003e95e0->gates;
        for (int j = 0; j < list.Size(); j++) {
            Gate *gate = list[j];
            if (gate->kind >= PROP_KIND_SOLID_END) {
                if (FUN_00092468(&other, gate->model, ray, &center, radius))
                    hitGate = gate;
            }
        }
    }
    {
        List<Prop *> &list = DAT_003e95e0->props;
        for (int j = 0; j < list.Size(); j++) {
            Prop *prop = list[j];
            if (FUN_00092468(&other, prop->model, ray, &center, radius))
                hitProp = prop;
        }
    }
    if (hitGate || hitProp) {
        if (other.surface == SURFACE_NET || other.surface == SURFACE_NET_CORD)
            *back = -0.8f;
        else
            *back = 0.7f;
        Vec4 way = ray->way;
        if (hitGate)
            FUN_00257a18(hitGate, &way);
        if (hitProp)
            FUN_00236614(hitProp, &way, 0);
    }
    if (hit->distance == NO_HIT) {
        if (ray->origin.y >= (float &)DAT_00378a38) {
            hit->distance = 1.0f;
            hit->unk34 = 0.0f;
            Vec4 end = FUN_0004d78c(*hit, *ray);
            (Vec4 &)hit->point = end;
            hit->normal = hit->point;
            hit->normal.y = DAT_00378a38;
            hit->side = HitVec4(0.0f, -1.0f, 0.0f, 0.0f);
            hit->surface = 0;
        }
    }
    if (hit->distance != NO_HIT) {
        bool onCourt = false;
        if (DAT_003972d0[hit->surface].isCourt) {
            float margin = DAT_00378884 * self->Radius();
            if (fabsf(hit->point.x) <= COURT_HALF_WIDTH + margin && fabsf(hit->point.z) <= COURT_HALF_LENGTH + margin &&
                fabsf(hit->normal.y) <= 0.005f)
                onCourt = true;
        }
        if (onCourt) {
            *bounce = FUN_000c5728();
            *friction = FUN_000c5828();
        } else {
            *bounce = DAT_003972d0[hit->surface].bounce;
            *friction = DAT_003972d0[hit->surface].friction;
        }
    }
    return hit->distance != NO_HIT;
}
