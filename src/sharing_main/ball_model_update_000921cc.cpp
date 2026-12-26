/* HSTMATCH module=hstp_trans_main.prx start=0x000921cc end=0x00092468 symbol=FUN_000921cc lang=c++ */
/* Clone of src/eboot/ball_model_update_00090560.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Roll the ball's model by the distance it moved, put it at the ball's position, and note whether the next bounce
   point lies in the court on a surface with the mark flag. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
};

struct Model {
    char pad00[0x30];
    Mat4 matrix;              /* 0x30 */
};

struct Hit {
    Vec4 position;            /* 0x00 */
    Vec4 point;               /* 0x10 */
    Vec4 normal;              /* 0x20 */
    float time;               /* 0x30 */
    void *object;             /* 0x34 */
    int material;             /* 0x38 */
};

struct Ball {
    int unk000;
    int state;                /* 0x004 */
    char pad008[0x010 - 0x008];
    Vec4 position;            /* 0x010 */
    Vec4 velocity;            /* 0x020 */
    char pad030[0x0d0 - 0x030];
    Mat4 spinAxes;            /* 0x0d0 */
    float radius;             /* 0x110 */
    char pad114[0x120 - 0x114];
    float spinSpeed;          /* 0x120 */
    char pad124[0x140 - 0x124];
    Hit next;                 /* 0x140 */
    char pad17c[0x244 - 0x180];
    float unk244;             /* 0x244 */
    float unk248;             /* 0x248 */
    char pad24c[0x268 - 0x24c];
    int frames;               /* 0x268 */
    char pad26c[0x284 - 0x26c];
    bool marked;              /* 0x284 */
    int markedFrames;         /* 0x288 */
    char pad28c[0x290 - 0x28c];
    Model model;              /* 0x290 */
};

struct SurfaceFlags {
    signed char mark;
    char pad01[15];
};

extern "C" {
extern float DAT_0037888c;
extern const SurfaceFlags DAT_003972d1[];
struct Court;
void FUN_000c6270(Ball *, Court *, float, float);         /* find the next bounce */
float FUN_00022500(const Vec4 *, const Vec4 *);               /* dot product of the first three */
float FUN_00022e6c(float);                                    /* square root */
void FUN_0004d5e0(Mat4 *, const Mat4 *);                      /* transpose */
void FUN_0004d5f0(Mat4 *, const Mat4 *, float);               /* rotate */
void FUN_00022598(Mat4 *, const Mat4 *, const Mat4 *);        /* multiply */
void FUN_00022540(Vec4 *, const Vec4 *);                      /* normalize */
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);        /* cross product */
void FUN_00055b64(Model *, const Mat4 *);
float fabsf(float);
}

static inline float Length(Vec4 v)
{
    return FUN_00022e6c(FUN_00022500(&v, &v));
}

static inline float Turn(float speed) { return DAT_0037888c * speed; }
static inline bool Within(float v, float limit) { return fabsf(v) <= limit; }
static inline bool InCourt(const Vec4 &p)
{
    const float x = p.x;
    const float z = p.z;
    if (fabsf(x) <= 7.4863997f && fabsf(z) <= 11.887199f)
        return true;
    return false;
}

static inline bool Marked(const Hit &hit) { return DAT_003972d1[hit.material].mark != 0; }
static inline bool Marked(const Hit *hit) { return DAT_003972d1[hit->material].mark != 0; }

extern "C" void FUN_000921cc(Ball *self, Court *court)
{
    self->marked = false;
    if (self->state != 3) {
        self->frames++;
        FUN_000c6270(self, court, self->unk244, self->unk248);
        float angle;
        if (self->state == 2)
            angle = Length(self->velocity) / self->radius;
        else
            {
            const float spin = self->spinSpeed;
            angle = DAT_0037888c * spin;
        }
        angle = -angle;
        Mat4 m;
        Mat4 inverse;
        m.r0 = self->model.matrix.r0;
        m.r1 = self->model.matrix.r1;
        m.r2 = self->model.matrix.r2;
        m.r3 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
        FUN_0004d5e0(&inverse, &self->spinAxes);
        FUN_00022598(&m, &inverse, &m);
        FUN_0004d5f0(&m, &m, angle);
        FUN_00022598(&m, &self->spinAxes, &m);
        FUN_00022540(&m.r2, &m.r2);
        m.r2.w = 0.0f;
        FUN_00022520(&m.r0, &m.r1, &m.r2);
        FUN_00022540(&m.r0, &m.r0);
        m.r0.w = 0.0f;
        FUN_00022520(&m.r1, &m.r2, &m.r0);
        m.r3 = m.r3;
        m.r3 = self->model.matrix.r3;
        FUN_00055b64(&self->model, &m);
        const Hit *next = &self->next;
        if (next->time != 3.4028235e+38f && InCourt(self->position))
            self->marked = DAT_003972d1[next->material].mark != 0;
    }
    if (self->marked)
        self->markedFrames++;
    else
        self->markedFrames = 0;
}
