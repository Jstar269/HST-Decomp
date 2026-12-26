/* HSTMATCH module=EBOOT.BIN start=0x00068f94 end=0x00069270 symbol=FUN_00068f94 lang=c++ */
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
void FUN_00055044(EffectModel *, const Mat4 *);
void FUN_000550ec(EffectModel *, float);
void FUN_0005743c(EffectModel *, int, MotionFile *, int);
unsigned char FUN_00057b58(EffectModel *, int, int, float);
void FUN_00058ddc(EffectModel *, unsigned char, int);
void FUN_00058ec4(EffectModel *, float, int);
void FUN_00058f38(EffectModel *, float, int);
void FUN_00059084(EffectModel *, int);
void FUN_0005f110(EffectModel *, float);
}

struct EffectModel {
    virtual void unk08();
    virtual void SetFile(ModelFile *);
    char pad04[0xc0 - 4];
    unsigned char paused;     /* 0xc0 */
    float speed;              /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float speed2;             /* 0xd0 */

    void SetPaused(unsigned char on) { FUN_00058ddc(this, on, -1); paused = on; }
    void SetSpeed(float v) { FUN_00058ec4(this, v, -1); speed = v; }
    void KeepSpeed() { FUN_00059084(this, -1); speed2 = speed; }
    void SetFrame(float frame) { FUN_00058f38(this, frame, -1); FUN_0005f110(this, frame); }
    void Start(ModelFile *file, MotionFile *motion)
    {
        SetFile(file);
        FUN_0005743c(this, 0, motion, 0);
        FUN_00057b58(this, 0, 0, 0.0f);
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
extern const char DAT_003071b4[];     /* the vtable */
void *FUN_00000bcc(unsigned);
PrimBuffer *FUN_0005abf4(void *, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_000643e8(CountIt *);
ParticleEmitter *FUN_000673c8(ParticleEmitter *, Owner *, const EmitterParam *, float);
void FUN_00067454(ParticleEmitter *);         /* finish */
const Texture *FUN_0006a208(int);
EffectModel *FUN_0006ac10(ModelPool *);
DataIt FUN_0006b18c(DataMap *, const int &);          /* map::find */
void FUN_0006b56c(ParticleList *);
InsertResult FUN_0006b5f8(PrimMap *, const PrimEntry &);
}


struct EffectMgr {
    DataMap mmmap;
    char pool[0x0c];          /* 0x10, ModelPool */
    EmitterData &Get(int typeNo)
    {
        return FUN_0006b18c(&mmmap, typeNo).n->value;
    }
};

extern "C" EffectMgr *DAT_00331c28;

static inline PrimBuffer *NewPrimBuffer(unsigned vertices)
{
    void *memory = FUN_00000bcc(112);
    if (memory)
        memory = FUN_0005abf4(memory, 1, vertices, 1, 1, 0);
    return (PrimBuffer *)memory;
}

extern "C" ParticleEmitter *FUN_00068f94(ParticleEmitter *self, Owner *owner, const EmitterParam *param)
{
    FUN_000673c8(self, owner, param, 0.0f);
    self->vtbl = DAT_003071b4;
    self->model = 0;
    FUN_0006b56c(&self->particles);
    self->prims.Init();
    if (!param) {
        FUN_00067454(self);
        return self;
    }
    self->model = FUN_0006ac10((ModelPool *)DAT_00331c28->pool);
    if (!self->model || !param) {
        FUN_00067454(self);
        return self;
    }
    Mat4 matrix = param->matrix;
    self->typeNo = param->typeNo;
    EmitterData &data = DAT_00331c28->Get(self->typeNo);
    self->scale = param->scale * data.scale;
    self->gloss = param->gloss;
    self->hold = param->hold;
    FUN_00055044(self->model, &matrix);
    FUN_000550ec(self->model, self->scale);
    self->model->Start(data.model, data.motion);
    self->model->SetFrame(param->frame);
    for (CountIt it = data.counts.begin(); it != data.counts.end(); FUN_000643e8(&it)) {
        const Texture *texture = FUN_0006a208(it.n->texNo);
        FUN_0006b5f8(&self->prims, PrimEntry(texture, NewPrimBuffer(it.n->count * 6)));
    }
    return self;
}
