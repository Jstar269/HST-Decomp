/* HSTMATCH module=hstp_trans_main.prx start=0x0006b258 end=0x0006b59c symbol=FUN_0006b258 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Draw the particles of an emitter (see particle_emitter_ctor_0006a3e8.cpp): collect the primitives in the buffer of
   the current texture, send the buffer whenever the texture or the blend mode changes, and stop when a buffer is
   full. With the debug hook set, also show the joint of every emit entry. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    void SetTranslation(const Vec4 &t) { r3.x = t.x; r3.y = t.y; r3.z = t.z; r3.w = 1.0f; }
};

struct EffectModel {
    char pad00[0x30];
    Mat4 matrix;              /* 0x30 */
};

struct EmitEntry {
    short joint;              /* 0x00 */
    short unk02[19];
};

struct EmitEntryVec {
    EmitEntry *data_;
    unsigned size_;
    unsigned capacity_;
    unsigned size() const { return size_; }
    EmitEntry &operator[](unsigned n) { return data_[n]; }
};

struct CountNode {
    CountNode *left, *right, *parent;
    int texNo;                /* 0x0c */
    int count;                /* 0x10 */
};

struct CountIt {
    CountNode *n;
};

struct CountMap;
extern "C" CountNode *FUN_0006c73c(CountMap *, const int &, CountNode *, CountNode *);  /* lower_bound */

struct CountMap {
    int size;
    CountNode *root;
    CountNode *unk08;
    CountNode *first;         /* 0x0c */
    CountNode *Find(const int &key)
    {
        CountMap &map = *this;
        return FUN_0006c73c(&map, key, map.root, (CountNode *)&map.root);
    }
};

struct EmitterData {
    int unk00[2];
    EmitEntryVec entries;     /* 0x08 */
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

struct Texture;
struct PrimBuffer;
struct View;

struct PrimEntry {
    Texture *texture;
    PrimBuffer *buffer;
};

struct PrimMap {
    int size;                 /* 0x00 */
    void *root;               /* 0x04 */
    void *unk08;              /* 0x08 */
    void *first;              /* 0x0c */
};

struct ParticleParam {
    Mat4 matrix;              /* 0x00 */
    Vec4 velocity;            /* 0x40 */
    Vec4 acceleration;        /* 0x50 */
    float life;               /* 0x60 */
    float maxLife;            /* 0x64 */
    float scale;              /* 0x68 */
    int texNo;                /* 0x6c */
    char unk70[0x98 - 0x70];
    unsigned char blend;      /* 0x98 */
};

struct Particle {
    Texture *texture;         /* 0x00 */
    ParticleParam param;      /* 0x10 */
};

struct ListNode {
    ListNode *prev;
    ListNode *next;
};

struct ParticleNode : ListNode {
    Particle value;           /* 0x10 */
};

struct ListIt {
    ListNode *node;
    ListIt(ListNode *n) : node(n) {}
    Particle &operator*() const { return static_cast<ParticleNode *>(node)->value; }
    Particle *operator->() const { return &static_cast<ParticleNode *>(node)->value; }
    ListIt &operator++() { node = node->next; return *this; }
};
inline bool operator!=(const ListIt &a, const ListIt &b) { return a.node != b.node; }

struct ParticleList {
    int size;
    ListNode head;
    ListIt begin() { return ListIt(head.next); }
    ListIt end() { return ListIt(&head); }
};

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
extern View *DAT_003da704;            /* the default view */
extern void (*DAT_003daf64)(const Mat4 *);    /* debug hook */
extern const char DAT_003771f4[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00377220[];     /* "mmmap.find(typeNo) != mmmap.end()" */
extern const char DAT_00377244[];     /* "effect_particle.cpp" */
extern const char DAT_00377258[];     /* "warning, primitive index over (%d:%d), limit %d > %d\n" */
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);       /* cross product */
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);     /* normalize */
void FUN_00051d38(Texture *, float);
void FUN_00051d40(Texture *, int);
void FUN_00051e30(Texture *, int, int, int, int, int, int *);
void FUN_000522c0(Texture *);
Mat4 FUN_00055d60(EffectModel *, int);
void FUN_0005b3a0(PrimBuffer *);
void FUN_0005b3fc(PrimBuffer *, int);
void FUN_0005b540(PrimBuffer *, Texture *, View *, int);
void FUN_0006a70c(const char *, ...);
int FUN_0006b958(ParticleParam *, PrimBuffer *, int, View *, const Mat4 *);
PrimEntry *FUN_0006c480(PrimMap *, Texture *const &);         /* map::operator[] */
DataIt FUN_0006c774(DataMap *, const int &);          /* map::find */
}

struct EffectMgr {
    DataMap mmmap;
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

extern "C" void FUN_0006b258(ParticleEmitter *self, View *view)
{
    if (!self->model)
        return;
    if (!view)
        view = DAT_003da704;
    Texture *texture = 0;
    PrimBuffer *buffer = 0;
    int blend = 0;
    EmitterData &data = DAT_003daf68->Get(self->typeNo);
    int count = 0;
    ListIt it = self->particles.begin();
    ListNode *end = &self->particles.head;
    for (; it.node != end; ++it) {
        Particle &particle = *it;
        ParticleParam &param = it->param;
        if (particle.texture != texture || param.blend != blend) {
            if (texture) {
                FUN_0005b3fc(buffer, count);
                FUN_0005b540(buffer, texture, view, 0);
                count = 0;
                FUN_000522c0(texture);
            }
            blend = param.blend % 3;
            texture = particle.texture;
            if (!texture)
                continue;
            FUN_00051d40(texture, blend);
            FUN_00051d38(texture, self->gloss);
            FUN_00051e30(texture, 0, 0, 480, 272, 0, 0);
            buffer = FUN_0006c480(&self->prims, texture)->buffer;
            FUN_0005b3a0(buffer);
        }
        if (buffer) {
            count = FUN_0006b958(&param, buffer, count, view, &self->model->matrix);
            int limit = data.counts.Find(param.texNo)->count * 6;
            if (count >= limit) {
                FUN_0006a70c(DAT_00377258, self->typeNo, param.texNo, count, limit);
                break;
            }
        }
    }
    if (texture) {
        FUN_0005b3fc(buffer, count);
        FUN_0005b540(buffer, texture, view, 0);
        FUN_000522c0(texture);
    }
    if (DAT_003daf64) {
        for (int i = 0; i < data.entries.size(); i++) {
            Mat4 m = FUN_00055d60(self->model, data.entries[i].joint);
            FUN_00022540(&m.r2, &m.r2);
            m.r2.w = 0.0f;
            FUN_00022520(&m.r0, &m.r1, &m.r2);
            FUN_00022540(&m.r0, &m.r0);
            m.r0.w = 0.0f;
            FUN_00022520(&m.r1, &m.r2, &m.r0);
            m.SetTranslation(m.r3);
            DAT_003daf64(&m);
        }
    }
}
