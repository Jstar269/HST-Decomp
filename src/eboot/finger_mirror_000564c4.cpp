/* HSTMATCH module=EBOOT.BIN start=0x000564c4 end=0x0005691c symbol=FUN_000564c4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Offsets between the two hands of a model: where each finger bone lies relative to the other one, once the pose
   is mirrored. */
/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

extern "C" Vec4 *FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *); /* multiply part by part */

static inline void Multiply(Vec4 &v, const Vec4 &by) { FUN_00022450(&v, &v, &by); }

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
extern const char DAT_002d0f28[]; /* "Bip01LFinger0" */
extern const char DAT_002d0f38[]; /* "Bip01RFinger0" */
extern Mat4 DAT_0032b280;         /* left finger, seen from the mirrored right one */
extern Mat4 DAT_0032b2c0;         /* right finger, seen from the mirrored left one */

int FUN_0002fe08(Skeleton *);               /* number of bones */
int FUN_0002fe80(Skeleton *, const char *); /* index of a bone, -1 when it is missing */
void FUN_000351c8(Skeleton *, Mat4 *);      /* bone matrices */
void FUN_00049194();                        /* lock */
void FUN_000491cc();                        /* unlock */
Mat4 *FUN_00022570(Mat4 *, const Mat4 *, const Mat4 *); /* matrix product */
Mat4 *FUN_0004d268(Mat4 *, const Mat4 *);               /* inverse */
}

struct Model {
    char pad00[0x08];
    Skeleton *skeleton; /* 0x08 */

    int BoneCount() const { return skeleton != 0 ? FUN_0002fe08(skeleton) : 0; }
    int FindBone(const char *name) const { return skeleton != 0 ? FUN_0002fe80(skeleton, name) : -1; }
};

extern "C" int FUN_000564c4(Model *model)
{
    int done = 0;
    if (model != 0) {
        Mat4 *pose = new Mat4[model->BoneCount()];
        FUN_000351c8(model->skeleton, pose);
        FUN_00049194();
        int leftBone = model->FindBone(DAT_002d0f28);
        int rightBone = model->FindBone(DAT_002d0f38);
        FUN_000491cc();
        if (leftBone >= 0 && rightBone >= 0) {
            Mat4 left = pose[leftBone];
            Mat4 right = pose[rightBone];
            Mat4 mirrored = right;
            mirrored.MirrorX();
            FUN_0004d268(&mirrored, &mirrored);
            FUN_00022570(&DAT_0032b280, &mirrored, &left);
            mirrored = left;
            mirrored.MirrorX();
            FUN_0004d268(&mirrored, &mirrored);
            FUN_00022570(&DAT_0032b2c0, &mirrored, &right);
            done = 1;
        }
        if (pose != 0)
            delete[] pose;
    }
    return done;
}
