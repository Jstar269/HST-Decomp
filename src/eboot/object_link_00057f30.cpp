/* HSTMATCH module=EBOOT.BIN start=0x00057f30 end=0x00058594 symbol=FUN_00057f30 lang=c++ rodata=0x002bc490 bss=0x00331300 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Hang the object on the bones of another one: every bone whose name holds a '9' follows the bone of the parent object
   that has the name in front of the '9' (motionobject.cpp, by the asserts of the debug build). */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

extern "C" {
void FUN_00057344(void *row);
void FUN_00054330(void *dst, const Vec4 *src);
Vec4 *FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *); /* multiply part by part */
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);        /* scale */
}

static inline void Multiply(Vec4 &v, const Vec4 &by) { FUN_00022450(&v, &v, &by); }
static inline void Scale(Vec4 &v, float s) { FUN_00022498(&v, &v, s); }

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* A matrix row with the math library's out-of-line constructor (0x57344) and copy (0x54330). */
struct LibRow {
    float x, y, z, w;
    LibRow() { FUN_00057344(this); }
    void Set(const Vec4 &v) { FUN_00054330(this, &v); }
};

struct LibMat4 {
    LibRow r0, r1, r2, r3;
    LibMat4(Vec4 a, Vec4 b, Vec4 c, Vec4 d) { r0.Set(a); r1.Set(b); r2.Set(c); r3.Set(d); }
};

struct Skeleton;

extern "C" {
int FUN_0002fe08(Skeleton *);                             /* number of bones */
const char *FUN_0002fe18(Skeleton *, unsigned);           /* name of a bone */
int FUN_0002fe80(Skeleton *, const char *);               /* index of a bone, -1 when it is missing */
}

struct Model {
    char pad00[0x08];
    Skeleton *skeleton;       /* 0x08 */
    Mat4 *bones;              /* 0x0c */

    int BoneCount() const { return skeleton != 0 ? FUN_0002fe08(skeleton) : 0; }
    const char *BoneName(int i) const { return skeleton != 0 ? FUN_0002fe18(skeleton, i) : 0; }
    int FindBone(const char *name) const { return skeleton != 0 ? FUN_0002fe80(skeleton, name) : -1; }
};

/* A bone that follows a bone of the parent object. */
struct BoneLink {
    Mat4 world;
    Mat4 rest;                /* 0x40 */
    signed char bone;         /* 0x80 */
    signed char parentBone;   /* 0x81 */
};

struct Tag {};
struct BoneLinkVec;
extern "C" void FUN_00058594(BoneLinkVec *, const BoneLink &);
extern "C" void FUN_000598b8(BoneLinkVec *, unsigned, Tag);

struct BoneLinkVec {
    BoneLink *data;
    unsigned size;
    unsigned cap;
    void shrink(unsigned n, Tag) { FUN_000598b8(this, n, Tag()); }
    void clear() { shrink(size, Tag()); }
    void push_back(const BoneLink &x) { FUN_00058594(this, x); }
};

struct Channel {
    int id;                   /* 0x00 */
    void *motion;             /* 0x04 */
    char pad08[0x14 - 0x08];
    float lastFrame;          /* 0x14 */
    float frame;              /* 0x18 */
    char pad1c[0x34 - 0x1c];
};

struct Object {
    char pad000[0x08c];
    Model *model;             /* 0x08c */
    char pad090[0x0f0 - 0x090];
    Channel channels[2];      /* 0x0f0 */
    int first;                /* 0x158 */
    int last;                 /* 0x15c */
    Mat4 *pose;               /* 0x160 */
    char pad164[0x171 - 0x164];
    unsigned char mirror;     /* 0x171 */
    BoneLinkVec links;        /* 0x174 */
    Object *parent;           /* 0x180 */
    float linkScale;          /* 0x184 */
    char pad188[0x190 - 0x188];
    Vec4 linkOffset;          /* 0x190 */
    int (*wantsScale)(const char *bone);            /* 0x1a0 */
    unsigned char (*wantsMirror)(const char *bone); /* 0x1a4 */
};

extern "C" {
void FUN_00057d6c(Object *);
void FUN_00049194();                                      /* lock */
void FUN_000491cc();                                      /* unlock */
char *FUN_00014834(const char *, int);                    /* strchr */
char *FUN_00014b74(char *, const char *, unsigned);       /* strncpy */
Mat4 *FUN_00022570(Mat4 *, const void *, const Mat4 *);   /* matrix product */
Mat4 FUN_00052e18(const Mat4 *);                          /* inverse */
void FUN_00058748(Object *, int channel, int, float frame);
}

static inline void Transform(Mat4 &m, const Mat4 &by) { FUN_00022570(&m, &by, &m); }

extern "C" void FUN_00057f30(Object *self, Object *parent)
{
    self->parent = parent;
    self->links.clear();
    FUN_00057d6c(self);
    FUN_00049194();
    if (self->parent != 0 && self->model != 0) {
        int count = self->model->BoneCount();
        for (int i = 0; i < count; i++) {
            const char *name = self->model->BoneName(i);
            if (name != 0) {
                const char *mark = FUN_00014834(name, '9');
                if (mark != 0) {
                    char parentName[64];
                    int len = mark - name;
                    FUN_00014b74(parentName, name, len);
                    parentName[len] = 0;
                    unsigned char mirrored = 0;
                    if (self->wantsMirror != 0)
                        mirrored = self->wantsMirror(parentName);
                    int parentBone = self->parent->model->FindBone(parentName);
                    if (parentBone >= 0) {
                        BoneLink link;
                        link.bone = i;
                        link.parentBone = parentBone;
                        if (self->mirror) {
                            static const LibMat4 s_mirror(Vec4(-1.0f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, 1.0f, 0.0f, 0.0f),
                                                          Vec4(0.0f, 0.0f, 1.0f, 0.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f));
                            FUN_00022570(&self->pose[link.bone], &s_mirror, &self->model->bones[link.bone]);
                        } else {
                            self->pose[link.bone] = self->model->bones[link.bone];
                        }
                        if (mirrored) {
                            /* mirror at the plane x = 0 */
                            Mat4 &bone = self->pose[link.bone];
                            Multiply(bone.r0, Vec4(1.0f, -1.0f, -1.0f, 1.0f));
                            Multiply(bone.r1, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
                            Multiply(bone.r2, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
                            Multiply(bone.r3, Vec4(-1.0f, 1.0f, 1.0f, 1.0f));
                        }
                        self->pose[link.bone].r3.x += self->linkOffset.x;
                        self->pose[link.bone].r3.y += self->linkOffset.y;
                        self->pose[link.bone].r3.z += self->linkOffset.z;
                        Transform(self->pose[link.bone], FUN_00052e18(&self->parent->model->bones[link.parentBone]));
                        if (self->linkScale != 1.0f && (self->wantsScale == 0 || self->wantsScale(parentName))) {
                            Mat4 &bone = self->pose[link.bone];
                            Scale(bone.r0, self->linkScale);
                            Scale(bone.r1, self->linkScale);
                            Scale(bone.r2, self->linkScale);
                        }
                        link.rest = FUN_00052e18(self->pose);
                        self->links.push_back(link);
                    }
                }
            }
        }
        if (self->links.size != 0) {
            for (int i = self->first; i <= self->last; i++) {
                self->channels[i].lastFrame = self->channels[i].frame - 1.0f;
                FUN_00058748(self, i, 1, self->channels[i].frame);
            }
        }
    }
    if (self->links.size == 0)
        self->parent = 0;
    FUN_000491cc();
}
