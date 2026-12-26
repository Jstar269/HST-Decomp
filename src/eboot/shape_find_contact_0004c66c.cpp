/* HSTMATCH module=EBOOT.BIN start=0x0004c66c end=0x0004c8d8 symbol=FUN_0004c66c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Walks the tree of a skinned shape for the nearest contact of a moving ball and takes the contact point and its
   normal into world space with the bone matrix. */
#pragma inline_depth(8)
struct Sweep;
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
};
struct Matrix {
    Vec4 r0, r1, r2, r3;
};
struct Model;
struct Hit {
    Vec4 position;  /* 0x00 */
    Vec4 point;     /* 0x10 */
    Vec4 normal;    /* 0x20 */
    float distance; /* 0x30 */
};
struct HitDetail {
    char pad0[0x7c];
    int part;     /* 0x7c */
    int bone;     /* 0x80 */
    int triangle; /* 0x84 */
};
struct Shape {
    int tree;                    /* 0x00 */
    const unsigned short *bones; /* 0x04: bone of each part */
    int triangles;               /* 0x08 */
};
extern "C" void *FUN_000114c0(void *to, int value, unsigned size); /* memset */
struct Search {
    int number;         /* 0x00 */
    char pad4[0x50 - 4];
    Vec4 point;         /* 0x50: the w is the distance */
    Vec4 normal;        /* 0x60 */
    int found;          /* 0x70 */
    int triangle;       /* 0x74 */
    const Matrix *matrix; /* 0x78 */
    const Sweep *sweep; /* 0x7c */
    Hit *hit;           /* 0x80 */
    HitDetail *detail;  /* 0x84 */
    bool closest;       /* 0x88 */
    Model *model;       /* 0x8c */
    int triangles;      /* 0x90 */
    int first;          /* 0x94 */
    int last;           /* 0x98 */
    char pad9c[4];
    char pada0[12];
    Search() { FUN_000114c0(this, 0, 0xa0); number = -1; }
};
struct TreeWalk {
    int tree;                    /* 0x00 */
    const Matrix *bones;                /* 0x04 */
    const unsigned short *parts; /* 0x08 */
    int call0c;
    int call10;
    int call14;
    Search *search;              /* 0x18 */
    int more1c;
    int more20;
};
extern "C" {
extern TreeWalk DAT_002d0908;
void FUN_00022518(Vec4 *out, const Vec4 *v); /* normalise */
void FUN_00022548(Vec4 *out, const Matrix *matrix, const Vec4 *v);
void FUN_00022570(Matrix *out, const Matrix *a, const Matrix *b);
void FUN_00026a94(TreeWalk *walk, const Sweep *sweep, const Matrix *matrix, bool closest);
}

extern "C" bool FUN_0004c66c(Shape *shape, Hit *hit, const Sweep *sweep, const Matrix *matrix, const Matrix *bones, Model *model, int first,
                             int last, HitDetail *detail, bool closest)
{
    int found = -1;
    int triangle = -1;
    TreeWalk walk;
    Search search;
    search.point.w = hit->distance;
    walk = DAT_002d0908;
    walk.tree = shape->tree;
    walk.bones = bones;
    walk.parts = shape->bones;
    walk.search = &search;
    search.closest = closest;
    search.model = model;
    search.hit = hit;
    search.detail = detail;
    search.first = first;
    search.last = last;
    search.triangles = shape->triangles;
    search.found = -1;
    FUN_00026a94(&walk, sweep, matrix, closest);
    if (search.found >= 0) {
        triangle = search.triangle;
        found = search.found;
    }
    if (found >= 0 && closest) {
        hit->distance = search.point.w;
        int part = found >> 16;
        int bone = shape->bones[part];
        Matrix world;
        FUN_00022570(&world, matrix, &bones[bone]);
        hit->point = search.point;
        hit->point.w = 1.0f;
        FUN_00022548(&hit->point, &world, &hit->point);
        hit->normal = -search.normal;
        hit->normal.w = 0.0f;
        FUN_00022548(&hit->normal, &world, &hit->normal);
        FUN_00022518(&hit->normal, &hit->normal);
        hit->normal.w = 0.0f;
        if (detail) {
            detail->part = part;
            detail->bone = bone;
            detail->triangle = triangle;
        }
    }
    return found >= 0;
}
