/* HSTMATCH module=hstp_trans_main.prx start=0x00058b84 end=0x0005921c symbol=FUN_00058b84 lang=c++ rodata=0x002cc2e0 bss=0x003da640 */
/* Reconstruction by an AI agent: port of object_link_00057f30.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Hang the object on the bones of another one: every bone whose name holds a '9' follows the bone of the parent object
   that has the name in front of the '9' (motionobject.cpp, by the asserts of the debug build). */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

extern "C" {
void FUN_000593d0(const char *format, ...);
extern const char DAT_00376c10[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376c5c[];   /* source file name */
extern const char DAT_00376c3c[];   /* "len + 1 < sizeof(parentName)" */
void FUN_00057f98(void *row);
void FUN_00054e7c(void *dst, const Vec4 *src);
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *); /* multiply part by part */
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);        /* scale */
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_000593d0(DAT_00376c10, text, DAT_00376c5c, line); for (;;) {} } } while (0)

static inline void Multiply(Vec4 &v, const Vec4 &by) { FUN_00022478(&v, &v, &by); }
static inline void Scale(Vec4 &v, float s) { FUN_000224c0(&v, &v, s); }

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* A matrix row with the math library's out-of-line constructor (0x57344) and copy (0x54330). */
struct LibRow {
    float x, y, z, w;
    LibRow() { FUN_00057f98(this); }
    void Set(const Vec4 &v) { FUN_00054e7c(this, &v); }
};

struct LibMat4 {
    LibRow r0, r1, r2, r3;
    LibMat4(Vec4 a, Vec4 b, Vec4 c, Vec4 d) { r0.Set(a); r1.Set(b); r2.Set(c); r3.Set(d); }
};

struct Skeleton;

extern "C" {
int FUN_0002fe30(Skeleton *);                             /* number of bones */
const char *FUN_0002fe40(Skeleton *, unsigned);           /* name of a bone */
int FUN_0002fea8(Skeleton *, const char *);               /* index of a bone, -1 when it is missing */
}

struct Model {
    char pad00[0x08];
    Skeleton *skeleton;       /* 0x08 */
    Mat4 *bones;              /* 0x0c */

    int BoneCount() const { return skeleton != 0 ? FUN_0002fe30(skeleton) : 0; }
    const char *BoneName(int i) const { return skeleton != 0 ? FUN_0002fe40(skeleton, i) : 0; }
    int FindBone(const char *name) const { return skeleton != 0 ? FUN_0002fea8(skeleton, name) : -1; }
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
extern "C" void FUN_0005921c(BoneLinkVec *, const BoneLink &);
extern "C" void FUN_0005a59c(BoneLinkVec *, unsigned, Tag);

struct BoneLinkVec {
    BoneLink *data;
    unsigned size;
    unsigned cap;
    void shrink(unsigned n, Tag) { FUN_0005a59c(this, n, Tag()); }
    void clear() { shrink(size, Tag()); }
    void push_back(const BoneLink &x) { FUN_0005921c(this, x); }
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
void FUN_000589c0(Object *);
void FUN_00048fb8();                                      /* lock */
void FUN_00049020();                                      /* unlock */
char *FUN_00014834(const char *, int);                    /* strchr */
char *FUN_00014b74(char *, const char *, unsigned);       /* strncpy */
Mat4 *FUN_00022598(Mat4 *, const void *, const Mat4 *);   /* matrix product */
Mat4 FUN_000538d8(const Mat4 *);                          /* inverse */
void FUN_000593fc(Object *, int channel, int, float frame);
}

static inline void Transform(Mat4 &m, const Mat4 &by) { FUN_00022598(&m, &by, &m); }

extern "C" void FUN_00058b84(Object *self, Object *parent)
{
    self->parent = parent;
    self->links.clear();
    FUN_000589c0(self);
    FUN_00048fb8();
    if (self->parent != 0 && self->model != 0) {
        int count = self->model->BoneCount();
        for (int i = 0; i < count; i++) {
            const char *name = self->model->BoneName(i);
            if (name != 0) {
                const char *mark = FUN_00014834(name, '9');
                if (mark != 0) {
                    char parentName[64];
                    int len = mark - name;
                    HST_ASSERT(len + 1 < sizeof(parentName), DAT_00376c3c, 568);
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
                            FUN_00022598(&self->pose[link.bone], &s_mirror, &self->model->bones[link.bone]);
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
                        Transform(self->pose[link.bone], FUN_000538d8(&self->parent->model->bones[link.parentBone]));
                        if (self->linkScale != 1.0f && (self->wantsScale == 0 || self->wantsScale(parentName))) {
                            Mat4 &bone = self->pose[link.bone];
                            Scale(bone.r0, self->linkScale);
                            Scale(bone.r1, self->linkScale);
                            Scale(bone.r2, self->linkScale);
                        }
                        link.rest = FUN_000538d8(self->pose);
                        self->links.push_back(link);
                    }
                }
            }
        }
        if (self->links.size != 0) {
            for (int i = self->first; i <= self->last; i++) {
                self->channels[i].lastFrame = self->channels[i].frame - 1.0f;
                FUN_000593fc(self, i, 1, self->channels[i].frame);
            }
        }
    }
    if (self->links.size == 0)
        self->parent = 0;
    FUN_00049020();
}
