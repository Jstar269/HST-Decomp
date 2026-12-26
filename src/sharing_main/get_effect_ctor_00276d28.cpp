/* HSTMATCH module=hstp_trans_main.prx start=0x00276d28 end=0x0027732c symbol=FUN_00276d28 lang=c++ */
/* Reconstruction by an AI agent: port of get_effect_ctor_00265e20.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
};

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct ModelFile {
    char pad00[8];
    void *nodes;           /* 0x08 */
};

/* Where the effect starts. */
struct Placement {
    char pad00[0x30];
    Mat4 mat;              /* 0x30 */
    char pad70[0x8c - 0x70];
    ModelFile *model;      /* 0x8c */
};

struct GetEffect {
    void *vtable;          /* 0x000 */
    char pad004[0x70 - 4];
    Placement *place;      /* 0x070 */
    int owner;             /* 0x074 */
    char pad078[0x80 - 0x78];
    char parts[0xa0];      /* 0x080 */
    unsigned char unk120;  /* 0x120 */
    char pad121[0x130 - 0x121];
    Vec4 position;         /* 0x130 */
    Vec4 start;            /* 0x140 */
    Vec4 target;           /* 0x150 */
    unsigned char unk160;  /* 0x160 */
    char pad161[3];
    float angle;           /* 0x164 */
    float startAngle;      /* 0x168 */
    char pad16c[4];
    Mat4 turn;             /* 0x170 */
    Mat4 size;             /* 0x1b0 */
    int unk1f0;            /* 0x1f0 */
    int unk1f4;            /* 0x1f4 */
    int unk1f8;            /* 0x1f8 */
    int node;              /* 0x1fc */
};

extern "C" {
extern float DAT_002cc260, DAT_002cc264, DAT_002cc268, DAT_002cc26c;
extern float DAT_002cc270, DAT_002cc274, DAT_002cc278, DAT_002cc27c;
extern float DAT_002cc280, DAT_002cc284, DAT_002cc288, DAT_002cc28c;
extern float DAT_002cc290, DAT_002cc294, DAT_002cc298, DAT_002cc29c;
extern const char DAT_003a6b44[];       /* "eff_get" */
extern char DAT_003b2de4[];             /* table of functions */
float FUN_0000c6f4(float, float);       /* atan2f */
void FUN_00022440(Vec4 *, const float *, const float *);
void FUN_000224c0(Vec4 *, const float *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
int FUN_0002fea8(void *, const char *);
void FUN_00137748(void *);
void FUN_00277704(GetEffect *, int);
void FUN_00297ebc(void *);
}

static inline Vec4 Add(const float *a, const float *b)
{
    Vec4 r;
    FUN_00022440(&r, a, b);
    return r;
}

static inline Vec4 Scale(const float *a, float f)
{
    Vec4 r;
    FUN_000224c0(&r, a, f);
    return r;
}

static inline float Length(const Vec4 &v)
{
    return FUN_00022e6c(FUN_00022500(&v, &v));
}

/* Constructor of the effect of a found thing: without a placement everything stays at the unit values, with one the
   turn and the size are taken apart from its matrix. */
extern "C" GetEffect *FUN_00276d28(GetEffect *self, Placement *place, int owner)
{
    FUN_00297ebc(self);
    self->vtable = DAT_003b2de4;
    self->place = place;
    self->owner = owner;
    FUN_00137748(self->parts);
    self->unk120 = 0;
    self->position.x = DAT_002cc290;
    self->position.y = DAT_002cc294;
    self->position.z = DAT_002cc298;
    self->position.w = DAT_002cc29c;
    self->start.x = DAT_002cc290;
    self->start.y = DAT_002cc294;
    self->start.z = DAT_002cc298;
    self->start.w = DAT_002cc29c;
    self->target = Add(&DAT_002cc290, &DAT_002cc280);
    self->unk160 = 0;
    self->angle = 0.0f;
    self->startAngle = 0.0f;
    self->turn.r0.x = DAT_002cc260;
    self->turn.r0.y = DAT_002cc264;
    self->turn.r0.z = DAT_002cc268;
    self->turn.r0.w = DAT_002cc26c;
    self->turn.r1.x = DAT_002cc270;
    self->turn.r1.y = DAT_002cc274;
    self->turn.r1.z = DAT_002cc278;
    self->turn.r1.w = DAT_002cc27c;
    self->turn.r2.x = DAT_002cc280;
    self->turn.r2.y = DAT_002cc284;
    self->turn.r2.z = DAT_002cc288;
    self->turn.r2.w = DAT_002cc28c;
    self->turn.r3.x = DAT_002cc290;
    self->turn.r3.y = DAT_002cc294;
    self->turn.r3.z = DAT_002cc298;
    self->turn.r3.w = DAT_002cc29c;
    self->size.r0.x = DAT_002cc260;
    self->size.r0.y = DAT_002cc264;
    self->size.r0.z = DAT_002cc268;
    self->size.r0.w = DAT_002cc26c;
    self->size.r1.x = DAT_002cc270;
    self->size.r1.y = DAT_002cc274;
    self->size.r1.z = DAT_002cc278;
    self->size.r1.w = DAT_002cc27c;
    self->size.r2.x = DAT_002cc280;
    self->size.r2.y = DAT_002cc284;
    self->size.r2.z = DAT_002cc288;
    self->size.r2.w = DAT_002cc28c;
    self->size.r3.x = DAT_002cc290;
    self->size.r3.y = DAT_002cc294;
    self->size.r3.z = DAT_002cc298;
    self->size.r3.w = DAT_002cc29c;
    self->unk1f0 = 2;
    self->unk1f4 = 2;
    self->unk1f8 = 0;
    self->node = -1;
    FUN_00277704(self, 0);
    if (place) {
        Mat4 m;
        m.r0.x = place->mat.r0.x;
        m.r0.y = place->mat.r0.y;
        m.r0.z = place->mat.r0.z;
        m.r0.w = place->mat.r0.w;
        m.r1.x = place->mat.r1.x;
        m.r1.y = place->mat.r1.y;
        m.r1.z = place->mat.r1.z;
        m.r1.w = place->mat.r1.w;
        m.r2.x = place->mat.r2.x;
        m.r2.y = place->mat.r2.y;
        m.r2.z = place->mat.r2.z;
        m.r2.w = place->mat.r2.w;
        m.r3.x = place->mat.r3.x;
        m.r3.y = place->mat.r3.y;
        m.r3.z = place->mat.r3.z;
        m.r3.w = place->mat.r3.w;
        self->position.x = m.r3.x;
        self->position.y = m.r3.y;
        self->position.z = m.r3.z;
        self->position.w = m.r3.w;
        self->start.x = self->position.x;
        self->start.y = self->position.y;
        self->start.z = self->position.z;
        self->start.w = self->position.w;
        self->target = Add(&self->position.x, &DAT_002cc280);
        self->angle = FUN_0000c6f4(m.r2.x, m.r2.z);
        self->startAngle = self->angle;
        self->turn = m;
        self->turn.r2.x = DAT_002cc280;
        self->turn.r2.y = DAT_002cc284;
        self->turn.r2.z = DAT_002cc288;
        self->turn.r2.w = DAT_002cc28c;
        FUN_00022540(&self->turn.r1, &self->turn.r1);
        self->turn.r1.w = 0.0f;
        FUN_00022520(&self->turn.r0, &self->turn.r1, &self->turn.r2);
        FUN_00022540(&self->turn.r0, &self->turn.r0);
        self->turn.r0.w = 0.0f;
        FUN_00022520(&self->turn.r2, &self->turn.r0, &self->turn.r1);
        self->turn.r3.x = self->turn.r3.x;
        self->turn.r3.y = self->turn.r3.y;
        self->turn.r3.z = self->turn.r3.z;
        self->turn.r3.w = self->turn.r3.w;
        self->turn.r3.x = DAT_002cc290;
        self->turn.r3.y = DAT_002cc294;
        self->turn.r3.z = DAT_002cc298;
        self->turn.r3.w = DAT_002cc29c;
        self->size.r0 = Scale(&DAT_002cc260, Length(m.r0));
        self->size.r1 = Scale(&DAT_002cc270, Length(m.r1));
        self->size.r2 = Scale(&DAT_002cc280, Length(m.r2));
        if (place->model)
            self->node = place->model->nodes ? FUN_0002fea8(place->model->nodes, DAT_003a6b44) : -1;
    }
    return self;
}
