/* HSTMATCH module=hstp_trans_main.prx start=0x0004c8c0 end=0x0004cb5c symbol=FUN_0004c8c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Shoot a ray through a posed collision model: run the tree query with a result record, then bring the hit point and
   normal into world space with the matrix of the node that was hit. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    Vec4(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 x, y, z, w;
};

struct Hit {
    char pad00[0x10];
    Vec4 position;            /* 0x10 */
    Vec4 normal;              /* 0x20 */
    float distance;           /* 0x30 */
};

struct HitNode {
    char pad00[0x7c];
    int node;                 /* 0x7c */
    int nodeIndexR;           /* 0x80 */
    int primitive;            /* 0x84 */
};

struct Tree;

struct Collision {
    Tree *tree;               /* 0x00 */
    unsigned short *nodes;    /* 0x04 */
    void *unk08;              /* 0x08 */
};

struct Result {
    int unk00;                /* 0x00 */
    char pad04[0x50 - 4];
    Vec4 position;            /* 0x50 */
    Vec4 normal;              /* 0x60 */
    int id;                   /* 0x70 */
    int primitive;            /* 0x74 */
    int unk78[2];
    Hit *hit;                 /* 0x80 */
    HitNode *hitNode;         /* 0x84 */
    bool closest;             /* 0x88 */
    int unk8c;                /* 0x8c */
    void *unk90;              /* 0x90 */
    int unk94;                /* 0x94 */
    int unk98;                /* 0x98 */
    int unk9c;
};

struct Query {
    Tree *tree;               /* 0x00 */
    const Mat4 *matrices;     /* 0x04 */
    unsigned short *nodes;    /* 0x08 */
    int unk0c, unk10, unk14;
    Result *result;           /* 0x18 */
    int unk1c, unk20;
};

extern "C" {
extern const Query DAT_00376198;
extern const char DAT_00376028[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003761bc[];     /* "nodeIndexR != I3C_INVALID_NODE" */
extern const char DAT_00376060[];     /* "collision.cpp" */
void FUN_0004ae24(const char *, ...);
void *FUN_000114c0(void *, int, unsigned);
void FUN_00026abc(Query *, const Vec4 *, const Mat4 *);
void FUN_00022540(Vec4 *, const Vec4 *);      /* normalize */
void FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_00022598(Mat4 *, const Mat4 *, const Mat4 *);
}

extern "C" bool FUN_0004c8c0(Collision *self, Hit *hit, const Vec4 *ray, const Mat4 *world, const Mat4 *matrices,
                             int a, int b, int c, HitNode *hitNode, bool closest)
{
    int id = -1;
    int primitive = -1;
    Result result;
    FUN_000114c0(&result, 0, sizeof(result));
    result.unk00 = -1;
    result.position.w = hit->distance;
    Query query = DAT_00376198;
    query.tree = self->tree;
    query.matrices = matrices;
    query.nodes = self->nodes;
    query.result = &result;
    result.hit = hit;
    result.hitNode = hitNode;
    result.unk8c = a;
    result.unk94 = b;
    result.unk98 = c;
    result.closest = closest;
    result.unk90 = self->unk08;
    result.id = -1;
    FUN_00026abc(&query, ray, world);
    if (result.id >= 0) {
        id = result.id;
        primitive = result.primitive;
    }
    if (id >= 0 && closest) {
        hit->distance = result.position.w;
        int node = id >> 16;
        int nodeIndexR = self->nodes[node];
        if (nodeIndexR == 0xffff) {
            FUN_0004ae24(DAT_00376028, DAT_003761bc, DAT_00376060, 1066);
            for (;;) {
            }
        }
        Mat4 m;
        FUN_00022598(&m, world, &matrices[nodeIndexR]);
        hit->position = result.position;
        hit->position.w = 1.0f;
        FUN_00022570(&hit->position, &m, &hit->position);
        hit->normal = -result.normal;
        hit->normal.w = 0.0f;
        FUN_00022570(&hit->normal, &m, &hit->normal);
        FUN_00022540(&hit->normal, &hit->normal);
        hit->normal.w = 0.0f;
        if (hitNode) {
            hitNode->node = node;
            hitNode->nodeIndexR = nodeIndexR;
            hitNode->primitive = primitive;
        }
    }
    return id >= 0;
}
