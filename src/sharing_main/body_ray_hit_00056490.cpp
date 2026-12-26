/* HSTMATCH module=hstp_trans_main.prx start=0x00056490 end=0x00056700 symbol=FUN_00056490 lang=c++ */
/* Reconstruction by an AI agent: port of body_ray_hit_000558e4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));
struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Ray {
    Vec4 origin;
    Vec4 dir;
};

struct Hit {
    Vec4 pos;
    Vec4 offset;
};

struct Mesh;

struct MeshHolder {
    char pad00[0x10];
    Mesh *mesh;                 /* 0x10 */
};

struct Body {
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual int Kind();         /* 0x18 */
    char pad04[0x30 - 4];
    Mat4 matrix;                /* 0x30 */
    char pad70[0x88 - 0x70];
    float scale;                /* 0x88 */
    MeshHolder *holder;         /* 0x8c */
    Mesh *GetMesh() const { return holder ? holder->mesh : 0; }
};

extern "C" {
extern const Mat4 DAT_002cc260;     /* unit matrix */
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_000224c0(Vec4 *out, const Vec4 *v, float s);
int FUN_0004c8c0(Mesh *, Hit *, const Ray *, const Mat4 *, int kind, Body *, int, int, int, int);
Vec4 FUN_0004da18(const Hit *, const Ray *);
}

/* Tests a ray against the mesh of a scaled body; the ray is moved into the space of the mesh and the hit moved back. */
extern "C" int FUN_00056490(Body *self, Hit *hit, const Ray *ray, int a3, int a4, int a5, int a6)
{
    Mesh *mesh = self->GetMesh();
    if (!mesh)
        return 0;
    Mat4 matrix = self->matrix;
    Ray local = *ray;
    FUN_0002245c(&local.origin, &local.origin, &matrix.r3);
    local.origin.w = ray->origin.w;
    matrix.r3 = DAT_002cc260.r3;
    float inverse = 1.0f / self->scale;
    FUN_000224c0(&local.origin, &local.origin, inverse);
    FUN_000224c0(&local.dir, &local.dir, inverse);
    if (FUN_0004c8c0(mesh, hit, &local, &matrix, self->Kind(), self, a3, a4, a5, a6)) {
        hit->pos = FUN_0004da18(hit, ray);
        FUN_000224c0(&hit->offset, &hit->offset, self->scale);
        FUN_00022440(&hit->offset, &hit->offset, &self->matrix.r3);
        hit->offset.w = 1.0f;
        return 1;
    }
    return 0;
}
