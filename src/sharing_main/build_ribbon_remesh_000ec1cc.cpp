/* HSTMATCH module=hstp_trans_main.prx start=0x000ec1cc end=0x000ec490 symbol=FUN_000ec1cc lang=c++ */
/* Clone of src/eboot/build_ribbon_remesh_000e71d0.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, revising the typed lane draft of the ds2 work; exact match verified; names and types await human review. */
#include "hst/avatar_route.h"

typedef RouteVec4 Vec4;
typedef RouteMat4 Matrix;

struct RibbonSample {
    char pad00[0x10];
    Vec4 position;
    float endTime;
    char pad24[0x2f0 - 0x24];
};

struct RibbonPoint {
    Vec4 position;
    Vec4 direction;
};

struct RibbonSpline {
    Matrix transform;
    const Matrix *basis;
};

struct SampleIter {
    RibbonSample *current;
    SampleIter(RibbonSample *p) : current(p) {}
    RibbonSample *operator->() const { return current; }
    RibbonSample &operator*() const { return *current; }
    SampleIter &operator++() { ++current; return *this; }
};

inline bool operator==(const SampleIter &a, const SampleIter &b) { return a.current == b.current; }
inline bool operator!=(const SampleIter &a, const SampleIter &b) { return !(a == b); }

struct RibbonSamples {
    RibbonSample *data;
    int count;
    RibbonSample &operator[](unsigned index) { return data[index]; }
    SampleIter begin() const { return SampleIter(data); }
    SampleIter end() { return SampleIter(data + count); }
};

struct Ribbon {
    char pad00[0x3c];
    RibbonPoint *points;
    char pad40[8];
    RibbonSamples samples;
    char pad50[0xc];
    int capacity;
    int next;
    unsigned pointCount;
    char pad68[8];
    char sub70[0x60];
    u8 enabled;
};

extern "C" {
    extern const Matrix DAT_002d11a0;
    Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
    float FUN_00022500(const Vec4 *, const Vec4 *);
    float FUN_00022e6c(float);
    Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
    Vec4 *FUN_00022570(Vec4 *, const Matrix *, const Vec4 *);
    Matrix *FUN_000ec4e0(Matrix *, const Vec4 *, const Vec4 *, const Vec4 *, const Vec4 *);
    void FUN_000ec4d0(Matrix *, const Matrix *, const Matrix *);
    void FUN_000ec5f0(Ribbon *, RibbonSample *, void *, int);
}

/* Fit a cubic to the newest and fourth-newest points in the ring. */
extern "C" void FUN_000ec1cc(Ribbon *p)
{
    RibbonSpline curve;
    Vec4 startTangent;
    Vec4 endTangent;
    Vec4 position;
    Vec4 delta;
    Vec4 scaledStart;
    Vec4 scaledEnd;
    Vec4 powers;
    Matrix controls;
    int last, first, count, i, index;
    float step, t;

    if (!p->enabled) return;
    if (p->pointCount < 4) return;

    last = (p->next + p->capacity - 1) % p->capacity;
    first = (p->next + p->capacity - 4) % p->capacity;
    FUN_0002245c(&delta, &p->points[last].position, &p->points[first].position);
    FUN_00022e6c(FUN_00022500(&p->points[last].direction, &p->points[last].direction));

    count = p->samples.count;
    if (count <= 0) return;
    step = 1.0f / count;

    curve.basis = &DAT_002d11a0;
    FUN_000224c0(&scaledStart, &p->points[first].direction, 0.1f);
    startTangent = scaledStart;
    FUN_000224c0(&scaledEnd, &p->points[last].direction, 0.1f);
    endTangent = scaledEnd;
    FUN_000ec4d0(&curve.transform, curve.basis,
                 FUN_000ec4e0(&controls, &p->points[first].position, &p->points[last].position,
                              &startTangent, &endTangent));

    /* Store the end of each interval but sample at its start. */
    for (i = 0; i < count; ++i) {
        RibbonSample &sample = p->samples[i];
        sample.endTime = (i + 1) * step;
        powers.w = 1.0f;
        t = step * i;
        powers.z = t;
        powers.y = t * t;
        powers.x = powers.y * t;
        FUN_00022570(&position, &curve.transform, &powers);
        sample.position = position;
    }

    index = 0;
    for (SampleIter it = p->samples.begin(); it != p->samples.end(); ++it) {
        if (it->endTime <= 0.0f) continue;
        FUN_000ec5f0(p, &*it, p->sub70, index);
        ++index;
    }
}
