/* HSTMATCH module=EBOOT.BIN start=0x000558e4 end=0x00055b54 symbol=FUN_000558e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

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
extern const Mat4 DAT_002bc410;     /* unit matrix */
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00022498(Vec4 *out, const Vec4 *v, float s);
int FUN_0004c66c(Mesh *, Hit *, const Ray *, const Mat4 *, int kind, Body *, int, int, int, int);
Vec4 FUN_0004d6a0(const Hit *, const Ray *);
}

/* Tests a ray against the mesh of a scaled body; the ray is moved into the space of the mesh and the hit moved back. */
extern "C" int FUN_000558e4(Body *self, Hit *hit, const Ray *ray, int a3, int a4, int a5, int a6)
{
    Mesh *mesh = self->GetMesh();
    if (!mesh)
        return 0;
    Mat4 matrix = self->matrix;
    Ray local = *ray;
    FUN_00022434(&local.origin, &local.origin, &matrix.r3);
    local.origin.w = ray->origin.w;
    matrix.r3 = DAT_002bc410.r3;
    float inverse = 1.0f / self->scale;
    FUN_00022498(&local.origin, &local.origin, inverse);
    FUN_00022498(&local.dir, &local.dir, inverse);
    if (FUN_0004c66c(mesh, hit, &local, &matrix, self->Kind(), self, a3, a4, a5, a6)) {
        hit->pos = FUN_0004d6a0(hit, ray);
        FUN_00022498(&hit->offset, &hit->offset, self->scale);
        FUN_00022418(&hit->offset, &hit->offset, &self->matrix.r3);
        hit->offset.w = 1.0f;
        return 1;
    }
    return 0;
}
