/* HSTMATCH module=EBOOT.BIN start=0x001293b4 end=0x001299c0 symbol=FUN_001293b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Moves the avatar from the start point to *pos and slides it along the court walls: first wall, crease between two walls, then a stop in front of the third one. Returns 1 when a wall was hit. */
#pragma inline_depth(8)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4 operator+(const Vec4 &b) const;
    Vec4 operator-(const Vec4 &b) const;
    Vec4 operator*(float s) const;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Ray {
    Vec4 start;                         /* w: radius of the swept ball */
    Vec4 dir;
};

struct Hit {
    char hdr[16];
    Vec4 pos;
    Vec4 normal;
    float dist;
    int a;
    int id;
    int b;
    int c;
    char tail[76];
    Hit() : dist(3.4028235e38f), a(0), b(0), c(0) {}
};

struct World;

extern "C" {
extern World *DAT_0033b574;
extern float DAT_002da3c0;          /* radius of the avatar */
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 &, const Vec4 &);
int FUN_0012d75c(World *);
int FUN_0012d550(World *, Hit *, const Ray *);
}

#define SKIN 0.00075f
inline Vec4 Vec4::operator+(const Vec4 &b) const { Vec4 r; FUN_00022418(&r, this, &b); return r; }
inline Vec4 Vec4::operator-(const Vec4 &b) const { Vec4 r; FUN_00022434(&r, this, &b); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_00022498(&r, this, s); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { FUN_00022418(&a, &a, &b); return a; }

inline Vec4 PushOut(const Vec4 &n, float d) { float t = SKIN; t += d; return n * t; }    /* SKIN keeps the avatar off the wall */
inline Vec4 Cross(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_000224f8(&r, &a, &b); return r; }
inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_000224d8(a, b); }
inline Vec4 Project(const Vec4 &v, const Vec4 &dir) { return dir * Dot(dir, v); }
inline void Normalize(Vec4 &out, const Vec4 &v) { FUN_00022518(&out, &v); out.w = 0.0f; }



extern "C" bool FUN_001293b4(float height, Vec4 *pos, Vec4 start, int *id)
{
    Hit hit;
    Ray ray;
    Vec4 up;
    Vec4 prev_normal;
    Vec4 delta;
    Vec4 point;
    Vec4 normal;
    Vec4 crease;
    float radius = DAT_002da3c0;
    float gap = SKIN + radius;
    bool found = false;

    up = Vec4(0.0f, height - gap, 0.0f, 0.0f);
    for (int i = 0; i < 3; i++) {
        delta = *pos - start;
        ray.start = start + up;
        ray.dir = delta;
        ray.start.w = radius;
        if (!DAT_0033b574 || !FUN_0012d75c(DAT_0033b574) || !FUN_0012d550(DAT_0033b574, &hit, &ray))
            break;
        point = hit.pos;
        normal = hit.normal;
        found = true;
        *id = hit.id;
        if (i == 0) {
            *pos += PushOut(normal, radius + Dot(normal, point - (*pos + up)));
            start = *pos - (delta - PushOut(normal, Dot(normal, delta)));
            prev_normal = normal;
        } else if (i == 1) {
            start = (point - up) + normal * gap;
            Normalize(crease, Cross(prev_normal, normal));
            *pos = (start + Project(*pos - start, crease)) + (prev_normal + normal) * SKIN;
        } else if (i == 2) {
            *pos = (point - up) + normal * gap;
        }
    }
    return found;
}
