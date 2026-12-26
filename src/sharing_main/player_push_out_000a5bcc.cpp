/* HSTMATCH module=hstp_trans_main.prx start=0x000a5bcc end=0x000a6868 symbol=FUN_000a5bcc lang=c++ data=0x0037ab7c */
/* Reconstruction by an AI agent: port of player_push_out_000a3460.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Where a player ends up who wants to walk from one place to another: keeps them on their part of the court, lets them slide along the walls and props in the way and, when they stand on a prop they can set off, sets it off with the fitting motion. */
#pragma inline_depth(8)

#define NO_HIT 3.4028235e38f
#define PI 3.1415927f
#define STAGE_MODEL_GROUPS 6
#define PROP_KIND_SOLID_END 150     /* props from this kind on do not stop anybody */
#define BODY_WIDTH 0.37f            /* part of the height of the locator's scale */
#define MOTION_NONE 32767
#define FOOT_REACH 0.099999994f     /* how far below the feet a prop is still stood on */

/* Player::state */
#define PLAYER_STATE_4 4
#define PLAYER_STATE_5 5

/* Surfaces a player reacts to */
#define SURFACE_13 13
#define SURFACE_28 28
#define SURFACE_43 43
#define SURFACE_49 49

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Triangle {
    Vec4 v[3];
    int type;
    int id;
};

struct RayHit {
    Vec4 point;                 /* 0x00 */
    Vec4 unk10;
    Vec4 normal;                /* 0x20 */
    float distance;             /* 0x30 part of the way, NO_HIT for none */
    float unk34;
    int surface;                /* 0x38 */
    int unk3c;
    int unk40;
    Triangle triangle;          /* 0x50 */
    bool IsHit() const { return NO_HIT != distance; }
    RayHit() : distance(NO_HIT), unk34(0.0f), unk3c(0), unk40(0) {}
};

struct Ray {
    Vec4 origin;                /* 0x00 w is the radius */
    Vec4 way;                   /* 0x10 */
    Ray(const Vec4 &from, const Vec4 &to_go, float radius) : origin(from), way(to_go) { origin.w = radius; }
    Vec4 Middle() const;
    float Reach() const;
};

template <class T> struct List {
    T *data;
    unsigned size;
    unsigned capacity;
    unsigned Size() const { return size; }
    T &operator[](unsigned i) { return data[i]; }
};

struct Track {
    char pad00[0xf0];
    int motion;                 /* 0xf0 */
};

struct Model {
    char pad00[0x58];
    Track *track;               /* 0x58 */
    int Motion() const { return track ? track->motion : -1; }
};

struct Gate {
    char pad000[0x444];
    Model *model;               /* 0x444 */
    char pad448[0x454 - 0x448];
    int kind;                   /* 0x454 */
};

struct Prop {
    char pad000[0x414];
    Model *model;               /* 0x414 */
    char pad418[0x428 - 0x418];
    int kind;                   /* 0x428 */
};

struct Stage {
    char pad0000[0x110];
    List<Model *> models[STAGE_MODEL_GROUPS]; /* 0x0110 */
    char pad0158[0x1340 - 0x158];
    float min_x;                        /* 0x1340 half of the court players may walk on */
    float max_x;
    float min_z;
    float max_z;
    char pad1350[0x138c - 0x1350];
    List<Prop *> props;                 /* 0x138c */
    char pad1398[0x13b0 - 0x1398];
    List<Gate *> gates;                 /* 0x13b0 */
};

struct Step {
    char pad00[0x1c];
    float held;                 /* 0x1c */
    char pad20[0x34 - 0x20];
};

struct Player {
    char pad000[0x3c];
    int state;                  /* 0x03c */
    char pad040[0x148 - 0x40];
    int slot;                   /* 0x148 */
    char pad14c[0x454 - 0x14c];
    float yaw;                  /* 0x454 */
    char pad458[0x460 - 0x458];
    bool unk460;
    bool unk461;
    char pad462[0x4da - 0x462];
    bool pushed;                /* 0x4da */
    char pad4db[0x5a0 - 0x4db];
    Vec4 scale;                 /* 0x5a0 */
    char pad5b0[0x5b9 - 0x5b0];
    signed char prop;           /* 0x5b9 */
    char pad5ba[0x5bc - 0x5ba];
    Model *model;               /* 0x5bc */
    char pad5c0[0x6c0 - 0x5c0];
    Step steps[2];              /* 0x6c0 */
    int first_step;             /* 0x728 */
    int last_step;              /* 0x72c */
    bool IsHeld() const
    {
        for (int i = first_step; i <= last_step; i++)
            if (steps[i].held != 0.0f)
                return true;
        return false;
    }
};

struct SlotRecord {
    int unk00;
    int props_hit;              /* 0x04 */
    char pad08[0x5c - 8];
};

struct Records {
    char pad00[0x98];
    SlotRecord slots[4];        /* 0x98 */
};

struct Match {
    char pad00[0xa0];
    Records *records;               /* 0xa0 */
};

extern "C" {
void FUN_00097e3c(const char *, ...);
extern const char DAT_0037a6cc[];         /* "assertion ..." */
extern const char DAT_0037a704[];         /* "Player.cpp" */
extern const char DAT_0037aa74[];         /* "pc_locator" */
extern Stage *DAT_003e95e0;
extern Match *DAT_003e19f0;
extern bool DAT_003e19f8;
extern float DAT_0037ab78;
Mat4 FUN_00056008(Track *, const char *);
float FUN_0000c9dc(float, float);       /* fmodf */
float FUN_00022e6c(float);              /* sqrtf */
float FUN_00022500(const Vec4 *, const Vec4 *);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 FUN_0004d78c(const RayHit &, const Ray &);
bool FUN_000a5968(RayHit *, Model *, const Ray *, const Vec4 *, float);
void FUN_000b520c(Player *, int);
void FUN_00236614(Prop *, const Vec4 *, int);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022478(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator*(float s, const Vec4 &a) { return a * s; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022440(&a, &a, &b); return a; }
inline Vec4 &operator*=(Vec4 &a, const Vec4 &b) { FUN_00022478(&a, &a, &b); return a; }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_00022500(&a, &b); }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline void Normalize(Vec4 &v) { FUN_00022540(&v, &v); v.w = 0.0f; }
inline void Cross(Vec4 &out, const Vec4 &a, const Vec4 &b) { FUN_00022520(&out, &a, &b); }

inline Vec4 Ray::Middle() const
{
    Vec4 middle = origin + way * 0.5f;
    middle.w = 1.0f;
    return middle;
}
inline float Ray::Reach() const
{
    float half = 0.5f * Length(way);
    float radius = origin.w;
    float reach = half + radius;
    reach *= 1.2f;
    return reach;
}

static inline void Swap(float &a, float &b)
{
    float t = a;
    a = b;
    b = t;
}

static inline float WrapAngle(float a)
{
    return a > PI ? FUN_0000c9dc(PI + a, 2.0f * PI) - PI : a < -PI ? PI + FUN_0000c9dc(a - PI, 2.0f * PI) : a;
}

static inline float FullAngle(float a)
{
    a = WrapAngle(a);
    if (a < 0.0f)
        a += 2.0f * PI;
    return a;
}

static inline bool Between(float v, float lo, float hi) { return lo < v && v < hi; }

/* Axes of a wall: out of it, up and along it; the place is the caller's. */
static inline void MakeWallAxes(Mat4 &m, const Vec4 &out, const Vec4 &way, const Vec4 &pos)
{
    m.r0 = out;
    m.r2 = way;
    m.r0.y = 0.0f;
    Normalize(m.r0);
    Cross(m.r1, m.r2, m.r0);
    Normalize(m.r1);
    Cross(m.r2, m.r0, m.r1);
    m.r3 = pos;
}

extern "C" Vec4 FUN_000a5bcc(Player *self, Vec4 want, Vec4 last)
{
    Vec4 aim = want;
    float height = want.y;
    Vec4 areaMin(DAT_003e95e0->min_x, 0.0f, DAT_003e95e0->min_z, 0.0f);
    Vec4 areaMax(DAT_003e95e0->max_x, 0.0f, DAT_003e95e0->max_z, 0.0f);
    if (!(areaMin.x <= areaMax.x)) {
        FUN_00097e3c(DAT_0037a6cc, "areaMin.x <= areaMax.x", DAT_0037a704, 6840);
        for (;;) {}
    }
    if (!(areaMin.z <= areaMax.z)) {
        FUN_00097e3c(DAT_0037a6cc, "areaMin.z <= areaMax.z", DAT_0037a704, 6841);
        for (;;) {}
    }
    areaMin *= self->scale;
    areaMax *= self->scale;
    if (areaMin.x > areaMax.x)
        Swap(areaMin.x, areaMax.x);
    if (areaMin.z > areaMax.z)
        Swap(areaMin.z, areaMax.z);
    areaMax.z = -2.0f;

    bool outside = false;
    if (want.x < areaMin.x) {
        want.x = areaMin.x;
        outside = true;
    } else if (want.x > areaMax.x) {
        want.x = areaMax.x;
        outside = true;
    }
    if (want.z < areaMin.z) {
        want.z = areaMin.z;
        outside = true;
    } else if (want.z > areaMax.z) {
        want.z = areaMax.z;
        outside = true;
    }
    if (outside && self->IsHeld()) {
        want.x = last.x;
        want.z = last.z;
    }

    float radius = BODY_WIDTH * (100.0f * Length(FUN_00056008(self->model->track, DAT_0037aa74).r0));
    Vec4 from = last * self->scale;
    Vec4 way = want * self->scale - from;
    bool stopped = false;
    for (int i = 0; i < 2; i++) {
        RayHit hit;
        from.y = DAT_0037ab78;
        way.y = 0.0f;
        Ray ray(from, way, radius);
        Vec4 middle = ray.Middle();
        float reach = ray.Reach();
        if (!DAT_003e19f8) {
            for (int group = 0; group < STAGE_MODEL_GROUPS; group++) {
                List<Model *> *groups = DAT_003e95e0->models;
                List<Model *> &list = groups[group];
                for (int j = 0; j < list.Size(); j++)
                    FUN_000a5968(&hit, list[j], &ray, &middle, reach);
            }
        }
        List<Gate *> &gates = DAT_003e95e0->gates;
        for (int j = 0; j < gates.Size(); j++) {
            Gate *gate = gates[j];
            if (gate->kind < PROP_KIND_SOLID_END)
                FUN_000a5968(&hit, gate->model, &ray, &middle, reach);
        }
        if (hit.IsHit()) {
            hit.distance *= 0.99f;
            stopped = true;
            from = FUN_0004d78c(hit, ray);
            from.y = DAT_0037ab78;
            from.w = 1.0f;
            if (i == 1)
                break;
            Mat4 wall;
            MakeWallAxes(wall, hit.normal, ray.way, wall.r3);
            way = ((1.0f - hit.distance) * Dot(ray.way, wall.r2)) * wall.r2;
            way.y = 0.0f;
            way.w = 0.0f;
        } else {
            from += way;
            break;
        }
    }
    if (stopped) {
        from.y = 0.0f;
        want = from * self->scale;
    }

    if ((self->state == PLAYER_STATE_4 || self->state == PLAYER_STATE_5) && !self->unk461 && !self->unk460) {
        RayHit hit;
        Prop *prop = 0;
        int index = -1;
        Vec4 above = from;
        Vec4 below = from;
        below.y -= FOOT_REACH + radius;
        Ray ray(below, above - below, radius);
        Vec4 middle = ray.Middle();
        float reach = ray.Reach();
        List<Prop *> &props = DAT_003e95e0->props;
        for (int j = 0; j < props.Size(); j++) {
            Prop *p = props[j];
            switch (p->kind) {
            case 12:
            case 20:
            case 4:
            case 26:
                break;
            default:
                if (FUN_000a5968(&hit, p->model, &ray, &middle, reach)) {
                    prop = p;
                    index = j;
                }
                break;
            }
        }
        if (prop) {
            bool set_off = false;
            int motion = MOTION_NONE;
            if (hit.surface == SURFACE_13) {
                if (self->model->Motion() != 57)
                    motion = 57;
                switch (prop->kind) {
                case 15:
                case 1:
                case 23:
                case 24:
                case 25:
                    set_off = true;
                    break;
                }
            } else if (hit.surface == SURFACE_43) {
                if (self->model->Motion() != 55)
                    motion = 55;
                set_off = true;
            } else if (hit.surface == SURFACE_28 || hit.surface == SURFACE_49) {
                if (Between(FullAngle(self->yaw), 150.0f / 180.0f * PI, 210.0f / 180.0f * PI)) {
                    if (self->model->Motion() != 55)
                        motion = 55;
                }
                self->prop = index;
                set_off = true;
            }
            if (motion != MOTION_NONE) {
                FUN_000b520c(self, motion);
                ++DAT_003e19f0->records->slots[self->slot].props_hit;
            }
            if (set_off) {
                Vec4 push = (want - last) * self->scale;
                push.y = 0.0f;
                FUN_00236614(prop, &push, 1);
            }
        }
    }
    want.y = height;
    self->pushed = want.x != aim.x || want.z != aim.z;
    return want;
}
