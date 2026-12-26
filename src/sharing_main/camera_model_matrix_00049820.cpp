/* HSTMATCH module=hstp_trans_main.prx start=0x00049820 end=0x00049c0c symbol=FUN_00049820 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* World matrix of a camera that is animated by a model: the node gives the position; the view direction comes from the
   target node when there is one, else from the node's own axes. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    void Set(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    Vec4 operator-() const { Vec4 r; r.x = -x; r.y = -y; r.z = -z; r.w = -w; return r; }
};

struct Mat4 {
    Vec4 x, y, z, w;
    Mat4() {}
    Mat4(const Mat4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Model {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0c();
    virtual Mat4 *Bones();
    char pad04[0x88 - 4];
    float scale;              /* 0x88 */
};

struct Camera {
    Model *model;             /* 0x00 */
    int unk04;
    int unk08;                /* 0x08 */
    int position;             /* 0x0c, m_IndexPos */
    int target;               /* 0x10 */
    int unk14;
    int up;                   /* 0x18 */
};

extern "C" {
extern const Mat4 DAT_002cc260;       
extern const char DAT_00375fa4[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00375fd0[];     /* "m_IndexPos >= 0" */
extern const char DAT_00375fe0[];     /* "cameraobject.cpp" */
void FUN_000495f8(const char *, ...);
int FUN_00049ec0(Camera *, Vec4 *);
Vec4 FUN_0002245c(const Vec4 &, const Vec4 &);        /* a - b */
void FUN_000224c0(Vec4 *, const Vec4 *, float);       /* scale */
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);        /* cross product */
void FUN_00022540(Vec4 *, const Vec4 *);      /* normalize */
}

static inline void Normalize(Vec4 &v)
{
    FUN_00022540(&v, &v);
    v.w = 0.0f;
}

static inline void Orthonormalize(Mat4 &m, const Vec4 &position)
{
    Normalize(m.z);
    FUN_00022520(&m.x, &m.y, &m.z);
    Normalize(m.x);
    FUN_00022520(&m.y, &m.z, &m.x);
    m.w = position;
}

extern "C" Mat4 FUN_00049820(Camera *self)
{
    if (self->unk08 >= 0) {
        if (self->position < 0) {
            FUN_000495f8(DAT_00375fa4, DAT_00375fd0, DAT_00375fe0, 224);
            for (;;) {
            }
        }
        Mat4 r;
        Mat4 m = self->model->Bones()[self->position];
        r.w = m.w;
        FUN_000224c0(&r.w, &r.w, self->model->scale);
        r.w.w = 1.0f;
        if (self->up >= 0) {
            Vec4 target;
            FUN_00049ec0(self, &target);
            r.z = FUN_0002245c(target, r.w);
            r.y = FUN_0002245c(m.w, self->model->Bones()[self->up].w);
            Orthonormalize(r, r.w);
        } else {
            r.x = m.x;
            r.y = -m.y;
            r.z = -m.z;
        }
        return r;
    }
    return DAT_002cc260;
}
