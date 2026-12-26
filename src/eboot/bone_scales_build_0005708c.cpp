/* HSTMATCH module=EBOOT.BIN start=0x0005708c end=0x00057344 symbol=FUN_0005708c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Rebuild the scale of every bone from the pose of the first frame: the lengths of the three axes of its matrix, with
   the parent's scale worked in first (used by row_scale_inverse_00058b78.cpp). */
/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off
struct Vec4 {
    float x, y, z, w;
    Vec4();
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r[4];
    Mat4();
};

struct Bone {
    short parent;             /* below zero for the root */
};

struct BoneLink {             /* 16 bytes */
    Bone *bone;
    int unk04[3];
};

struct Skeleton {
    char pad00[0x10];
    char links;               /* 0x10 */
};

struct Model {
    char pad00[0x08];
    Skeleton *skeleton;       /* 0x08 */
};

struct NameTable;

struct Object {
    char pad000[0x08c];
    Model *model;             /* 0x08c */
    char pad090[0x168 - 0x090];
    NameTable *names;         /* 0x168 */
    Vec4 *scales;             /* 0x16c */
};

extern "C" {
void FUN_000562d8(NameTable *, Model *, unsigned char mode);
void FUN_00049194();                                                  /* lock */
void FUN_000491cc();                                                  /* unlock */
int FUN_0002fe08(Skeleton *);                                         /* number of bones */
BoneLink *FUN_0002e7a4(char *);
void FUN_000351c8(Skeleton *, Mat4 *);
void FUN_0005691c(NameTable *, Mat4 *, int flags, int, float, float, float);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);                /* multiply part by part */
void FUN_00057d6c(Object *);
}

static inline float Length(const Vec4 &v) { return FUN_00022e44(FUN_000224d8(&v, &v)); }
static inline void Multiply(Vec4 &v, const Vec4 &by) { FUN_00022450(&v, &v, &by); }

extern "C" void FUN_0005708c(Object *self)
{
    if (self->model == 0)
        return;
    if (self->names == 0)
        return;
    FUN_000562d8(self->names, self->model, 0);
    if (self->scales != 0) {
        delete[] self->scales;
        self->scales = 0;
    }
    FUN_00049194();
    int count;
    if (self->model->skeleton != 0)
        count = FUN_0002fe08(self->model->skeleton);
    else
        count = 0;
    self->scales = new Vec4[count];
    Mat4 *pose = new Mat4[count];
    FUN_000351c8(self->model->skeleton, pose);
    FUN_0005691c(self->names, pose, 546, 0, 0.0f, 0.0f, 0.0f);
    BoneLink *link = FUN_0002e7a4(&self->model->skeleton->links);
    Vec4 scale(1.0f, 1.0f, 1.0f, 1.0f);
    for (int i = 0; i < count; i++) {
        if (link->bone->parent >= 0) {
            const Mat4 &parent = pose[link->bone->parent];
            scale.x = Length(parent.r[0]);
            scale.y = Length(parent.r[1]);
            scale.z = Length(parent.r[2]);
            Multiply(pose[i].r[0], scale);
            Multiply(pose[i].r[1], scale);
            Multiply(pose[i].r[2], scale);
        }
        self->scales[i] = Vec4(Length(pose[i].r[0]), Length(pose[i].r[1]), Length(pose[i].r[2]), 1.0f);
        link++;
    }
    if (pose != 0)
        delete[] pose;
    FUN_000491cc();
    FUN_00057d6c(self);
}
