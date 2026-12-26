/* HSTMATCH module=EBOOT.BIN start=0x00090a60 end=0x0009103c symbol=FUN_00090a60 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the reference cast in the test of the ground height (a constant read as a variable), which keeps the two reads apart. */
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
struct C_0004c644 {
    float x, y, z, w;
    C_0004c644() {}
    C_0004c644(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    C_0004c644(const C_0004c644 &v);
} __attribute__((aligned(16)));
typedef C_0004c644 HitVec4;

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct C_0004c5cc {
    Vec4 v[3];
    int type;
    int id;
    C_0004c5cc(const C_0004c5cc &k);
};

struct RayHit {
    C_0004c644 point;       /* 0x00 */
    C_0004c644 normal;      /* 0x10 */
    C_0004c644 side;        /* 0x20 */
    float distance;         /* 0x30 part of the way, NO_HIT for none */
    float unk34;
    int surface;            /* 0x38 */
    int unk3c;
    int unk40;
    C_0004c5cc triangle;    /* 0x50 */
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
float fabsf(float);
extern Stage *DAT_003402a0;
extern const float DAT_002d2824;              /* height of the ground */
extern float DAT_002d279c;              /* ball radii around the court that still count as the court */
extern SurfaceRow DAT_002ef1dc[];
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
Vec4 FUN_0004d414(const RayHit &, const Ray &);
bool FUN_00055b54(Model *, RayHit *, const Ray *, int, int, int, int);
bool FUN_000907fc(RayHit *, Model *, const Ray *, const Vec4 *, float);
float FUN_000c2028();
float FUN_000c20c0();
void FUN_002270a0(Prop *, const Vec4 *, int);
void FUN_00247810(Gate *, const Vec4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }

extern "C" bool FUN_00090a60(Ball *self, RayHit *hit, float *bounce, float *friction, float *back, const Ray *ray)
{
    *back = 1.0f;
    Vec4 center = ray->origin + ray->way * 0.5f;
    center.w = 1.0f;
    float half = 0.5f * Length(ray->way);
    float size = ray->origin.w;
    float radius = half + size;
    radius *= 1.2f;
    FUN_00055b54(DAT_003402a0->court, hit, ray, 0, 0, 0, 1);
    for (int i = 0; i < STAGE_MODEL_GROUPS; i++) {
        List<Model *> *groups = DAT_003402a0->models;
        List<Model *> &list = groups[i];
        for (int j = 0; j < list.Size(); j++)
            FUN_000907fc(hit, list[j], ray, &center, radius);
    }
    {
        List<Gate *> &list = DAT_003402a0->gates;
        for (int j = 0; j < list.Size(); j++) {
            Gate *gate = list[j];
            if (gate->kind < PROP_KIND_SOLID_END)
                FUN_000907fc(hit, gate->model, ray, &center, radius);
        }
    }
    RayHit other = *hit;
    Gate *hitGate = 0;
    Prop *hitProp = 0;
    {
        List<Gate *> &list = DAT_003402a0->gates;
        for (int j = 0; j < list.Size(); j++) {
            Gate *gate = list[j];
            if (gate->kind >= PROP_KIND_SOLID_END) {
                if (FUN_000907fc(&other, gate->model, ray, &center, radius))
                    hitGate = gate;
            }
        }
    }
    {
        List<Prop *> &list = DAT_003402a0->props;
        for (int j = 0; j < list.Size(); j++) {
            Prop *prop = list[j];
            if (FUN_000907fc(&other, prop->model, ray, &center, radius))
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
            FUN_00247810(hitGate, &way);
        if (hitProp)
            FUN_002270a0(hitProp, &way, 0);
    }
    if (hit->distance == NO_HIT) {
        if (ray->origin.y >= (float &)DAT_002d2824) {
            hit->distance = 1.0f;
            hit->unk34 = 0.0f;
            Vec4 end = FUN_0004d414(*hit, *ray);
            (Vec4 &)hit->point = end;
            hit->normal = hit->point;
            hit->normal.y = DAT_002d2824;
            hit->side = HitVec4(0.0f, -1.0f, 0.0f, 0.0f);
            hit->surface = 0;
        }
    }
    if (hit->distance != NO_HIT) {
        bool onCourt = false;
        if (DAT_002ef1dc[hit->surface].isCourt) {
            float margin = DAT_002d279c * self->Radius();
            if (fabsf(hit->point.x) <= COURT_HALF_WIDTH + margin && fabsf(hit->point.z) <= COURT_HALF_LENGTH + margin &&
                fabsf(hit->normal.y) <= 0.005f)
                onCourt = true;
        }
        if (onCourt) {
            *bounce = FUN_000c2028();
            *friction = FUN_000c20c0();
        } else {
            *bounce = DAT_002ef1dc[hit->surface].bounce;
            *friction = DAT_002ef1dc[hit->surface].friction;
        }
    }
    return hit->distance != NO_HIT;
}
