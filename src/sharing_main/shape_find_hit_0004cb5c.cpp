/* HSTMATCH module=hstp_trans_main.prx start=0x0004cb5c end=0x0004cd60 symbol=FUN_0004cb5c lang=c++ */
/* Clone of src/eboot/shape_find_hit_0004c8d8.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Walks the tree of a shape for the nearest triangle that a moving ball meets; tells which part, bone and triangle
   it was. */
#pragma inline_depth(8)
struct Sweep;
struct Matrix;
struct Bones;
struct Model;
struct Hit {
    char pad0[0x30];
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
    char pad4[0x5c - 4];
    float distance;     /* 0x5c */
    char pad60[0x10];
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
    Bones *bones;                /* 0x04 */
    const unsigned short *parts; /* 0x08 */
    int call0c;
    int call10;
    int call14;
    Search *search;              /* 0x18 */
    int more1c;
    int more20;
};
extern "C" {
extern TreeWalk DAT_003761dc;
void FUN_00026a74(TreeWalk *walk, const Sweep *sweep, const Matrix *matrix, bool closest);
}

extern "C" {
void FUN_0004ae24(const char *, ...);
extern const char DAT_00376028[], DAT_00376060[]; /* the message and the file of an assertion */
extern const char DAT_003761bc[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0004ae24(DAT_00376028, text, DAT_00376060, line); for (;;) {} }

extern "C" bool FUN_0004cb5c(Shape *shape, Hit *hit, const Sweep *sweep, const Matrix *matrix, Bones *bones, Model *model, int first,
                             int last, HitDetail *detail, bool closest)
{
    int found = -1;
    int triangle = -1;
    TreeWalk walk;
    Search search;
    search.distance = hit->distance;
    walk = DAT_003761dc;
    walk.tree = shape->tree;
    walk.bones = bones;
    walk.parts = shape->bones;
    walk.search = &search;
    search.matrix = matrix;
    search.sweep = sweep;
    search.hit = hit;
    search.model = model;
    search.closest = closest;
    search.detail = detail;
    search.first = first;
    search.last = last;
    search.triangles = shape->triangles;
    search.found = -1;
    FUN_00026a74(&walk, sweep, matrix, closest);
    if (search.found >= 0) {
        triangle = search.triangle;
        found = search.found;
    }
    if (found >= 0 && closest) {
        int part = found >> 16;
        int bone = shape->bones[part];
        ASSERT(bone != 0xffff, DAT_003761bc, 1144);
        if (detail) {
            detail->part = part;
            detail->bone = bone;
            detail->triangle = triangle;
        }
    }
    return found >= 0;
}
