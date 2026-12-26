/* HSTMATCH module=hstp_trans_main.prx start=0x00056700 end=0x00056974 symbol=FUN_00056700 lang=c++ */
/* Clone of src/eboot/model_sweep_test_00055b54.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11 and agy1224s5); exact match verified; names and types await human review. */
/* Tests a moving ball against the shape of a model: the ball is taken into the space of the model, and the hit is
   taken back out. */
#pragma inline_depth(8)
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
} __attribute__((aligned(16)));
struct Matrix {
    Vec4 r0, r1, r2, r3;
    Matrix() {}
    Matrix(const Matrix &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};
/* A ball that moves: the w of the position is its radius. */
struct Sweep {
    Vec4 position;
    Vec4 move;
    Sweep(const Sweep &o) : position(o.position), move(o.move) {}
};
struct Model;
struct Hit {
    Vec4 position;    /* 0x00 */
    Vec4 point;       /* 0x10 */
    char pad20[0x20];
    Model *model;     /* 0x40 */
};
struct Bones;
struct Shape;
struct Resource {
    char pad0[0x10];
    Shape *shape; /* 0x10 */
};
struct Model {
    virtual void Virtual08();
    virtual void Virtual0c();
    virtual void Virtual10();
    virtual void Virtual14();
    virtual Bones *GetBones(); /* 0x18 */
    char pad4[0x30 - 4];
    Matrix matrix;      /* 0x30 */
    char pad70[0x88 - 0x70];
    float scale;        /* 0x88 */
    Resource *resource; /* 0x8c */
    Shape *GetShape() const { return resource ? resource->shape : 0; }
};
extern "C" {
extern Vec4 DAT_002cc290; /* last row of the identity */
void FUN_00022440(Vec4 *out, const Vec4 *a, const Vec4 *b); /* a + b */
void FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b); /* a - b */
void FUN_000224c0(Vec4 *out, float scale, const Vec4 *v);
Vec4 FUN_0004d78c(const Hit *hit, const Sweep *sweep); /* centre of the ball at the hit */
bool FUN_0004cb5c(Shape *shape, Hit *hit, const Sweep *sweep, const Matrix *matrix, Bones *bones, Model *model, int first,
                  int last, int mask, int flags);
}
static inline void Scale(Vec4 &v, float scale) { FUN_000224c0(&v, scale, &v); }

extern "C" bool FUN_00056700(Model *self, Hit *hit, const Sweep *sweep, int first, int last, int mask, int flags)
{
    Shape *shape = self->GetShape();
    if (shape == 0)
        return false;
    Matrix matrix = self->matrix;
    Sweep local = *sweep;
    FUN_0002245c(&local.position, &local.position, &matrix.r3);
    local.position.w = sweep->position.w;
    matrix.r3 = DAT_002cc290;
    float scale = 1.0f / self->scale;
    Scale(local.position, scale);
    Scale(local.move, scale);
    if (FUN_0004cb5c(shape, hit, &local, &matrix, self->GetBones(), self, first, last, mask, flags)) {
        hit->position = FUN_0004d78c(hit, sweep);
        Scale(hit->point, self->scale);
        FUN_00022440(&hit->point, &hit->point, &self->matrix.r3);
        hit->point.w = 1.0f;
        hit->model = self;
        return true;
    }
    return false;
}
