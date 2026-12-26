/* HSTMATCH module=hstp_trans_main.prx start=0x0006a3e8 end=0x0006a70c symbol=FUN_0006a3e8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); MATCH-PENDING matching idiom: PrimMap::Init writes through a local reference to itself, as in ctor_00238740.cpp.; exact match verified; names and types await human review. */
/* Constructor of the particle emitter that particle_emitter_update_0006a894.cpp moves: take a model from the effect
   manager's pool, look the emitter data up by type number, start the model's animation and make one primitive buffer
   for each texture that the emitter uses. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 x, y, z, w;
    Mat4() {}
    Mat4(const Mat4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct ModelFile;
struct MotionFile;
struct EffectModel;

extern "C" {
void FUN_00055b64(EffectModel *, const Mat4 *);
void FUN_00055c0c(EffectModel *, float);
void FUN_00058090(EffectModel *, int, MotionFile *, int);
unsigned char FUN_000587ac(EffectModel *, int, int, float);
void FUN_00059ac0(EffectModel *, unsigned char, int);
void FUN_00059ba8(EffectModel *, float, int);
void FUN_00059c1c(EffectModel *, float, int);
void FUN_00059d68(EffectModel *, int);
void FUN_0005ff00(EffectModel *, float);
}

struct EffectModel {
    virtual void unk08();
    virtual void SetFile(ModelFile *);
    char pad04[0xc0 - 4];
    unsigned char paused;     /* 0xc0 */
    float speed;              /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float speed2;             /* 0xd0 */

    void SetPaused(unsigned char on) { FUN_00059ac0(this, on, -1); paused = on; }
    void SetSpeed(float v) { FUN_00059ba8(this, v, -1); speed = v; }
    void KeepSpeed() { FUN_00059d68(this, -1); speed2 = speed; }
    void SetFrame(float frame) { FUN_00059c1c(this, frame, -1); FUN_0005ff00(this, frame); }
    void Start(ModelFile *file, MotionFile *motion)
    {
        SetFile(file);
        FUN_00058090(this, 0, motion, 0);
        FUN_000587ac(this, 0, 0, 0.0f);
        SetPaused(0);
        SetSpeed(1.0f);
        KeepSpeed();
    }
};

struct CountNode {
    CountNode *left, *right, *parent;
    int texNo;                /* 0x0c */
    int count;                /* 0x10 */
};

struct CountIt {
    CountNode *n;
    CountIt(CountNode *p) : n(p) {}
    
};

inline bool operator!=(const CountIt &a, const CountIt &b) { return a.n != b.n; }

struct CountMap {
    int size;
    CountNode *root;
    CountNode *unk08;
    CountNode *first;         /* 0x0c */
    CountIt begin() { return CountIt(first); }
    CountIt end() { return CountIt((CountNode *)&root); }
};

struct EmitterData {
    ModelFile *model;         /* 0x00 */
    MotionFile *motion;       /* 0x04 */
    int entries[3];           /* 0x08 */
    CountMap counts;          /* 0x14 */
    float scale;              /* 0x24 */
    bool loop;                /* 0x28 */
};

struct DataNode { DataNode *left, *right, *parent; int key; EmitterData value; };
struct DataIt {
    DataNode *n;
    DataIt(DataNode *p) : n(p) {}
};
inline bool operator!=(const DataIt &a, const DataIt &b) { return a.n != b.n; }
struct DataMap {
    int size;
    DataNode *header[3];
    DataIt end() { return DataIt((DataNode *)header); }
};

struct ModelPool;
struct Texture;
struct PrimBuffer;

struct PrimEntry {
    const Texture *texture;
    PrimBuffer *buffer;
    PrimEntry(const Texture *t, PrimBuffer *b) : texture(t), buffer(b) {}
};

struct PrimMap {
    int size;                 /* 0x00 */
    void *root;               /* 0x04 */
    void *unk08;              /* 0x08 */
    void *first;              /* 0x0c */
    void Init()
    {
        PrimMap &map = *this;
        map.size = 0;
        map.root = 0;
        map.first = &map.root;
    }
};

struct InsertResult {
    void *node;
    bool inserted;
};

struct ParticleList {
    int size;
    void *prev, *next;
};

struct EmitterParam {
    char pad00[0x10];
    Mat4 matrix;              /* 0x10 */
    int typeNo;               /* 0x50 */
    float scale;              /* 0x54 */
    float gloss;              /* 0x58 */
    float frame;              /* 0x5c */
    bool hold;                /* 0x60 */
};

struct Owner;

struct ParticleEmitter {
    const void *vtbl;         /* 0x00 */
    char pad04[0x14 - 4];
    EffectModel *model;       /* 0x14 */
    int typeNo;               /* 0x18 */
    float scale;              /* 0x1c */
    float gloss;              /* 0x20 */
    bool hold;                /* 0x24 */
    ParticleList particles;   /* 0x28 */
    PrimMap prims;            /* 0x34 */
};

extern "C" {
extern const char DAT_003b0480[];     /* the vtable */
extern const char DAT_003771f4[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00377220[];     /* "mmmap.find(typeNo) != mmmap.end()" */
extern const char DAT_00377244[];     /* "effect_particle.cpp" */
void *FUN_00000bcc(unsigned);
PrimBuffer *FUN_0005b9c4(void *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_000652ac(CountIt *);
ParticleEmitter *FUN_0006881c(ParticleEmitter *, Owner *, const EmitterParam *, float);
void FUN_000688a8(ParticleEmitter *);         /* finish */
void FUN_0006a70c(const char *, ...);
const Texture *FUN_0006b76c(int);
EffectModel *FUN_0006c1f8(ModelPool *);
DataIt FUN_0006c774(DataMap *, const int &);          /* map::find */
void FUN_0006cb54(ParticleList *);
InsertResult FUN_0006cbe0(PrimMap *, const PrimEntry &);
}


struct EffectMgr {
    DataMap mmmap;
    char pool[0x0c];          /* 0x10, ModelPool */
    EmitterData &Get(int typeNo)
    {
        if (!(FUN_0006c774(&mmmap, typeNo) != mmmap.end())) {
            FUN_0006a70c(DAT_003771f4, DAT_00377220, DAT_00377244, 182);
            for (;;) {
            }
        }
        return FUN_0006c774(&mmmap, typeNo).n->value;
    }
};

extern "C" EffectMgr *DAT_003daf68;

static inline PrimBuffer *NewPrimBuffer(unsigned vertices)
{
    void *memory = FUN_00000bcc(112);
    if (memory)
        memory = FUN_0005b9c4(memory, 1, vertices, 1, 1, 0);
    return (PrimBuffer *)memory;
}

extern "C" ParticleEmitter *FUN_0006a3e8(ParticleEmitter *self, Owner *owner, const EmitterParam *param)
{
    FUN_0006881c(self, owner, param, 0.0f);
    self->vtbl = DAT_003b0480;
    self->model = 0;
    FUN_0006cb54(&self->particles);
    self->prims.Init();
    if (!param) {
        FUN_000688a8(self);
        return self;
    }
    self->model = FUN_0006c1f8((ModelPool *)DAT_003daf68->pool);
    if (!self->model || !param) {
        FUN_000688a8(self);
        return self;
    }
    Mat4 matrix = param->matrix;
    self->typeNo = param->typeNo;
    EmitterData &data = DAT_003daf68->Get(self->typeNo);
    self->scale = param->scale * data.scale;
    self->gloss = param->gloss;
    self->hold = param->hold;
    FUN_00055b64(self->model, &matrix);
    FUN_00055c0c(self->model, self->scale);
    self->model->Start(data.model, data.motion);
    self->model->SetFrame(param->frame);
    for (CountIt it = data.counts.begin(); it != data.counts.end(); FUN_000652ac(&it)) {
        const Texture *texture = FUN_0006b76c(it.n->texNo);
        FUN_0006cbe0(&self->prims, PrimEntry(texture, NewPrimBuffer(it.n->count * 6)));
    }
    return self;
}
