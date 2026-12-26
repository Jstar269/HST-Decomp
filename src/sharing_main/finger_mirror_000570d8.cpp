/* HSTMATCH module=hstp_trans_main.prx start=0x000570d8 end=0x00057530 symbol=FUN_000570d8 lang=c++ */
/* Reconstruction by an AI agent: port of finger_mirror_000564c4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Offsets between the two hands of a model: where each finger bone lies relative to the other one, once the pose
   is mirrored. */
/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

extern "C" Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *); /* multiply part by part */

static inline void Multiply(Vec4 &v, const Vec4 &by) { FUN_00022478(&v, &v, &by); }

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4();
    Mat4(const Mat4 &o)
    {
        r0.x = o.r0.x; r0.y = o.r0.y; r0.z = o.r0.z; r0.w = o.r0.w;
        r1.x = o.r1.x; r1.y = o.r1.y; r1.z = o.r1.z; r1.w = o.r1.w;
        r2.x = o.r2.x; r2.y = o.r2.y; r2.z = o.r2.z; r2.w = o.r2.w;
        r3.x = o.r3.x; r3.y = o.r3.y; r3.z = o.r3.z; r3.w = o.r3.w;
    }

    /* Mirror at the plane x = 0. */
    void MirrorX()
    {
        Multiply(r0, Vec4(1.0f, -1.0f, -1.0f, 1.0f));
        Multiply(r1, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
        Multiply(r2, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
        Multiply(r3, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
    }
};

struct Skeleton;

extern "C" {
extern const char DAT_00376bb4[]; /* "Bip01LFinger0" */
extern const char DAT_00376bc4[]; /* "Bip01RFinger0" */
extern Mat4 DAT_003d45c0;         /* left finger, seen from the mirrored right one */
extern Mat4 DAT_003d4600;         /* right finger, seen from the mirrored left one */

int FUN_0002fe30(Skeleton *);               /* number of bones */
int FUN_0002fea8(Skeleton *, const char *); /* index of a bone, -1 when it is missing */
void FUN_000351f0(Skeleton *, Mat4 *);      /* bone matrices */
void FUN_00048fb8();                        /* lock */
void FUN_00049020();                        /* unlock */
Mat4 *FUN_00022598(Mat4 *, const Mat4 *, const Mat4 *); /* matrix product */
Mat4 *FUN_0004d5e0(Mat4 *, const Mat4 *);               /* inverse */
}

struct Model {
    char pad00[0x08];
    Skeleton *skeleton; /* 0x08 */

    int BoneCount() const { return skeleton != 0 ? FUN_0002fe30(skeleton) : 0; }
    int FindBone(const char *name) const { return skeleton != 0 ? FUN_0002fea8(skeleton, name) : -1; }
};

extern "C" int FUN_000570d8(Model *model)
{
    int done = 0;
    if (model != 0) {
        Mat4 *pose = new Mat4[model->BoneCount()];
        FUN_000351f0(model->skeleton, pose);
        FUN_00048fb8();
        int leftBone = model->FindBone(DAT_00376bb4);
        int rightBone = model->FindBone(DAT_00376bc4);
        FUN_00049020();
        if (leftBone >= 0 && rightBone >= 0) {
            Mat4 left = pose[leftBone];
            Mat4 right = pose[rightBone];
            Mat4 mirrored = right;
            mirrored.MirrorX();
            FUN_0004d5e0(&mirrored, &mirrored);
            FUN_00022598(&DAT_003d45c0, &mirrored, &left);
            mirrored = left;
            mirrored.MirrorX();
            FUN_0004d5e0(&mirrored, &mirrored);
            FUN_00022598(&DAT_003d4600, &mirrored, &right);
            done = 1;
        }
        if (pose != 0)
            delete[] pose;
    }
    return done;
}
