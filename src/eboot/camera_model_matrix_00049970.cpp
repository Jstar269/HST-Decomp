/* HSTMATCH module=EBOOT.BIN start=0x00049970 end=0x00049d2c symbol=FUN_00049970 lang=c++ */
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
extern const Mat4 DAT_002bc410;       
int FUN_00049f20(Camera *, Vec4 *);
Vec4 FUN_00022434(const Vec4 &, const Vec4 &);        /* a - b */
void FUN_00022498(Vec4 *, const Vec4 *, float);       /* scale */
void FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);        /* cross product */
void FUN_00022518(Vec4 *, const Vec4 *);      /* normalize */
}

static inline void Normalize(Vec4 &v)
{
    FUN_00022518(&v, &v);
    v.w = 0.0f;
}

static inline void Orthonormalize(Mat4 &m, const Vec4 &position)
{
    Normalize(m.z);
    FUN_000224f8(&m.x, &m.y, &m.z);
    Normalize(m.x);
    FUN_000224f8(&m.y, &m.z, &m.x);
    m.w = position;
}

extern "C" Mat4 FUN_00049970(Camera *self)
{
    if (self->unk08 >= 0) {
        Mat4 r;
        Mat4 m = self->model->Bones()[self->position];
        r.w = m.w;
        FUN_00022498(&r.w, &r.w, self->model->scale);
        r.w.w = 1.0f;
        if (self->up >= 0) {
            Vec4 target;
            FUN_00049f20(self, &target);
            r.z = FUN_00022434(target, r.w);
            r.y = FUN_00022434(m.w, self->model->Bones()[self->up].w);
            Orthonormalize(r, r.w);
        } else {
            r.x = m.x;
            r.y = -m.y;
            r.z = -m.z;
        }
        return r;
    }
    return DAT_002bc410;
}
