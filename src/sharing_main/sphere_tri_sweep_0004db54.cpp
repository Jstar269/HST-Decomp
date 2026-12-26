/* HSTMATCH module=hstp_trans_main.prx start=0x0004db54 end=0x0004eaf8 symbol=FUN_0004db54 lang=c++ */
/* Reconstruction by an AI agent: port of sphere_tri_sweep_0004d7dc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* A sphere that moves by vel in this step against a triangle: first its face, then its three edges, then its three
   corners. Returns 1 and fills in hit (where the ball is, the point it touches, the normal and the part of the step
   that is done) when the contact comes before the one that hit already has. */
#pragma inline_depth(8)
struct V4;
extern "C" {
void FUN_0002245c(V4 *, const V4 *, const V4 *);   /* sub */
void FUN_00022440(V4 *, const V4 *, const V4 *);   /* add */
void FUN_000224c0(V4 *, const V4 *, float);        /* scale */
void FUN_00022520(V4 *, const V4 *, const V4 *);   /* cross */
float FUN_00022500(const V4 *, const V4 *);        /* dot */
void FUN_00022540(V4 *, const V4 *);               /* normalize3 */
void FUN_00022494(V4 *, const V4 *, const V4 *, float); /* lerp */
float FUN_00022e6c(float);                         /* sqrt */
float sqrtf(float);
}

struct V4 {
    float x, y, z, w;
    V4() {}
    V4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    void SetPoint(const V4 &o) { x = o.x; y = o.y; z = o.z; w = 1.0f; }
    V4(const V4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    float Dot(const V4 &b) const { return FUN_00022500(this, &b); }
    void Normalize() { FUN_00022540(this, this); w = 0.0f; }
    void SetNormal(const V4 &v) { FUN_00022540(this, &v); w = 0.0f; }
    void Lerp(const V4 &a, const V4 &b, float t) { FUN_00022494(this, &a, &b, t); }
    void SetCross(const V4 &a, const V4 &b) { FUN_00022520(this, &a, &b); }
    void operator-=(const V4 &b) { FUN_0002245c(this, this, &b); }
    V4 operator-() const { return V4(-x, -y, -z, -w); }
} __attribute__((aligned(16)));

struct Sphere {
    V4 pos;     /* w = radius */
    V4 vel;
};

struct Hit {
    V4 pos;
    V4 point;
    V4 normal;
    float t;
    float m34;
};

static inline V4 Sub(const V4 &a, const V4 &b) { V4 r; FUN_0002245c(&r, &a, &b); return r; }
static inline V4 Add(const V4 &a, const V4 &b) { V4 r; FUN_00022440(&r, &a, &b); return r; }
static inline V4 Scale(const V4 &v, float s) { V4 r; FUN_000224c0(&r, &v, s); return r; }
static inline V4 operator*(const V4 &v, float k) { return Scale(v, k); }
static inline V4 TriNormal(const V4 *t)
{
    V4 r;
    r.SetCross(Sub(t[1], t[0]), Sub(t[2], t[1]));
    return r;
}
static inline V4 At(const Sphere *s, float t) { return Add(s->pos, Scale(s->vel, t)); }
static inline V4 Move(const V4 &p, const V4 &v)
{
    V4 r = p;
    FUN_00022440(&r, &r, &v);
    r.w = 1.0f;
    return r;
}

static inline bool InTri(const V4 *t, int n, const V4 &m, const V4 &p)
{
    const V4 *prev = &t[n - 1];
    const V4 *v = t;
    int count = n;
    while (count--) {
        V4 c;
        c.SetCross(m, Sub(*v, *prev));
        if (c.Dot(Sub(*prev, p)) < -0.0005f)
            return false;
        prev = v;
        v++;
    }
    return true;
}
static inline V4 Point(const V4 &v)
{
    V4 r = v;
    r.w = 1.0f;
    return r;
}
static inline float Radius(const Sphere *s) { return s->pos.w; }
extern "C" int FUN_0004db54(const V4 *tri, Hit *hit, const Sphere *s)
{
    V4 n = TriNormal(tri);
    n.Normalize();
    const float rad = Radius(s);
    float rr = 1.005f * rad;
    V4 end = Move(s->pos, s->vel);
    float d1 = n.Dot(Sub(end, tri[0]));
    if (d1 > rr)
        return 0;
    V4 start = Point(s->pos);
    float d0 = n.Dot(Sub(start, tri[0]));
    if (d0 < -rr)
        return 0;
    if (d1 - d0 > rad * 0.005f) /* it moves away */
        return 0;
    if (rad < d1 && rad < d0)
        return 0;
    if (-rad > d1 && -rad > d0)
        return 0;
    if (d0 >= 0.98f * rad) {
        float t;
        if (rad < d0) {
            t = (rad - d0) / (d1 - d0);
            if (t <= 0.0f)
                t = 0.0f;
            else if (t > 1.0f)
                t = 1.0f;
        } else {
            t = -1.0f;
        }
        if (hit->t > t) {
            V4 hp;
            if (t > 0.0f) {
                hp = At(s, t);
                hp.w = 1.0f;
            } else if (t < 0.0f) {
                hp = Add(start, n * (rad - d0));
            } else {
                hp = start;
            }
            if (InTri(tri, 3, -n, hp)) {
                if (t < 0.0f || rr > d0) {
                    hit->m34 = -(rr - d0) / rad;
                    t = 0.0f;
                }
                hit->t = t;
                hit->normal = n;
                hp.w = 1.0f;
                hit->pos = hp;
                hit->point = Sub(hp, Scale(hit->normal, rad));
                hit->point.w = 1.0f;
                return 1;
            }
        }
    }
    V4 vel = s->vel;
    int found = 0;
    const V4 *e[4] = { &tri[0], &tri[1], &tri[2], &tri[0] };
    const V4 **c = e;
    for (int i = 0; i < 3; i++, c++) {
        V4 edge = Sub(*c[1], *c[0]);
        V4 en;
        en.SetCross(vel, edge);
        en.Normalize();
        float dn = en.Dot(Sub(start, *c[0]));
        if (-rad <= dn && dn <= rad) {
            float h = sqrtf(rad * rad - dn * dn);
            V4 bn;
            bn.SetCross(en, edge);
            bn.Normalize();
            float a0 = bn.Dot(Sub(end, *c[0]));
            if (a0 <= h) {
                float a1 = bn.Dot(Sub(start, *c[0]));
                if (a1 >= 0.98f * h) {
                    float u;
                    if (a0 == a1) {
                        u = 1.0f;
                    } else {
                        u = (h - a1) / (a0 - a1);
                        if (u > 1.0f)
                            u = 1.0f;
                    }
                    if (hit->t > u) {
                        V4 q;
                        V4 cn = Add(Scale(en, dn), Scale(bn, h));
                        cn.Normalize();
                        if (u <= 0.0f) {
                            q = Add(start, cn * (0.005f * rad));
                        } else {
                            q = At(s, u);
                            q.w = 1.0f;
                        }
                        if (edge.Dot(Sub(q, *c[0])) >= 0.0f) {
                            if (edge.Dot(Sub(q, *c[1])) <= 0.0f) {
                                found = 1;
                                if (u <= 0.0f) {
                                    u = 0.0f;
                                    hit->m34 = -0.005f;
                                }
                                hit->t = u;
                                hit->normal = cn;
                                q.w = 1.0f;
                                hit->pos = q;
                                V4 ed;
                                ed.SetNormal(edge);
                                hit->point.Lerp(*c[0], *c[1], ed.Dot(Sub(q, *c[0])) / ed.Dot(Sub(*c[1], *c[0])));
                                hit->point.w = 1.0f;
                            }
                        }
                    }
                }
            }
        }
    }
    if (found)
        return 1;
    vel.Normalize();
    for (int j = 0; j < 3; j++) {
        const V4 &v = tri[j];
        float a = vel.Dot(Sub(end, v));
        if (a < -rad)
            continue;
        float b = vel.Dot(Sub(start, v));
        if (b > 0.0f)
            continue;
        V4 d;
        d = Sub(start, v);
        d.w = 0.0f;
        if (d.Dot(d) < 0.98f * 0.98f * (rad * rad))
            continue;
        float h;
        if (a < 0.0f)
            h = sqrtf(rad * rad - a * a);
        else
            h = rad;
        V4 w = Sub(v, start);
        w -= vel * w.Dot(vel);
        w.w = 0.0f;
        float dist = FUN_00022e6c(w.Dot(w));
        if (dist <= h) {
            float k = sqrtf(rad * rad - dist * dist);
            float u;
            if (a == b) {
                u = 1.0f;
            } else {
                u = (-k - b) / (a - b);
                if (u > 1.0f)
                    u = 1.0f;
            }
            if (hit->t > u) {
                hit->point = v;
                hit->point.w = 1.0f;
                found = 1;
                hit->pos.SetPoint(At(s, u));
                hit->normal = Sub(hit->pos, hit->point);
                hit->normal.Normalize();
                hit->normal.w = 0.0f;
                if (u <= 0.0f) {
                    hit->pos = Add(start, hit->normal * (0.005f * rad));
                    hit->pos.w = 1.0f;
                    hit->m34 = -0.005f;
                    u = 0.0f;
                }
                hit->t = u;
            }
        }
    }
    return found;
}
