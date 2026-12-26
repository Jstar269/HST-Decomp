/* HSTMATCH module=EBOOT.BIN start=0x00140d58 end=0x001414e4 symbol=FUN_00140d58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Empties the ground of a court: deletes the models and objects of every list, the walkers with their shadows, the
   groups and the two owned objects, and clears the lists and the flags. */
#pragma inline_depth(8)

#define MemoryFree FUN_00000a00
#define ModelDestroy FUN_00053718
#define ShadowDestroy FUN_0005d818
#define GroupsShrink FUN_00146c4c
#define PlacesShrink FUN_00146ee0
#define NamesShrink FUN_001472b8
#define SeatsShrink FUN_00146acc

enum { LAYER_COUNT = 6 };

struct EmptyTag {};

struct Model;
struct Shadow;

extern "C" {
void MemoryFree(void *);
void ModelDestroy(Model *, int);
void ShadowDestroy(Shadow *, int);
void GroupsShrink(void *vector, unsigned n, EmptyTag);
void PlacesShrink(void *vector, unsigned n, EmptyTag);
void NamesShrink(void *vector, unsigned n, EmptyTag);
void SeatsShrink(void *vector, int n, EmptyTag);
}

template <class T> struct Vector {
    T *data;
    unsigned size;
    unsigned capacity;

    T &operator[](unsigned i) { return data[i]; }
    unsigned Size() const { return size; }
    void shrink(int n, EmptyTag) { size -= n; }
    void clear() { shrink(size, EmptyTag()); }
};

struct Object {
    virtual ~Object();
};

struct C_00055e48 {
    char data[16];
    ~C_00055e48();
};

struct C_00056cb0 {
    char data[432];
    ~C_00056cb0();
};

struct Walker {
    char pad000[8];
    C_00055e48 node8;       /* 0x008 */
    char pad018[0x20 - 0x18];
    C_00056cb0 part20;       /* 0x020 */
    C_00056cb0 part1d0;           /* 0x1d0 */
    C_00055e48 node380;           /* 0x380 */
    char pad390[0x3e4 - 0x390];
    C_00055e48 node3e4;           /* 0x3e4 */
    C_00055e48 node3f4;           /* 0x3f4 */
    C_00055e48 node404;           /* 0x404 */
    Shadow *shadow;         /* 0x414 */
};

struct Marker {
    char pad00[8];
    C_00055e48 node08;            /* 0x08 */
    char pad18[0x20 - 0x18];
    C_00055e48 node20;            /* 0x20 */
    C_00055e48 node30;            /* 0x30 */
    C_00055e48 node40;            /* 0x40 */
};

struct Ground {
    int unk000;
    Object *sky;            /* 0x004 */
    int unk008;
    Object *light;          /* 0x00c */
    Vector<Model *> models; /* 0x010 */
    Vector<Model *> netModels; /* 0x01c */
    Vector<Object *> objects; /* 0x028 */
    Vector<Shadow *> shadows; /* 0x034 */
    Vector<Object *> layers[LAYER_COUNT]; /* 0x040 */
    char pad088[0xd0 - 0x88];
    Vector<Object *> nightLayers[LAYER_COUNT]; /* 0x0d0 */
    Vector<Walker *> props; /* 0x118 */
    Vector<Walker *> walkers; /* 0x124 */
    Vector<void *> walkerShadows; /* 0x130 */
    Vector<Walker *> areas; /* 0x13c */
    Vector<Walker *> birds; /* 0x148 */
    Vector<Marker *> markers; /* 0x154 */
    char pad160[0x7a0 - 0x160];
    bool unk7a0;            /* 0x7a0 */
    char pad7a1[0x7a4 - 0x7a1];
    Vector<int> seats;      /* 0x7a4 */
    char pad7b0[0x7bc - 0x7b0];
    Vector<Vector<char *> > groups; /* 0x7bc */
    char pad7c8[0x8c8 - 0x7c8];
    Vector<int> places;     /* 0x8c8 */
    Vector<int> names;      /* 0x8d4 */
    char pad8e0[0xd1c - 0x8e0];
    bool unkd1c, unkd1d;    /* 0xd1c */
};

inline void Delete(Object *p) { delete p; }
inline void Delete(Walker *p) { delete p; }
inline void Delete(Marker *p) { delete p; }
inline void Delete(void *p) { MemoryFree(p); }
inline void Delete(Model *p) { ModelDestroy(p, 1); }
inline void Delete(Shadow *p) { ShadowDestroy(p, 1); }

/* Deletes what a pointer refers to and clears it; retail reads the vector again for every use of the pointer. */
#define SAFE_DELETE(p) do { if ((p) != 0) { Delete(p); (p) = 0; } } while (0)

template <class T> inline void DeleteAll(Vector<T *> &v)
{
    for (unsigned i = 0; i < v.size; i++)
        SAFE_DELETE(v[i]);
    v.clear();
}

extern "C" void FUN_00140d58(Ground *self)
{
    for (unsigned i = 0; i < LAYER_COUNT; i++)
        DeleteAll(self->layers[i]);
    DeleteAll(self->objects);
    DeleteAll(self->models);
    for (unsigned i = 0; i < LAYER_COUNT; i++)
        DeleteAll(self->nightLayers[i]);
    DeleteAll(self->netModels);
    for (unsigned i = 0; i < self->walkers.size; i++) {
        SAFE_DELETE(self->walkers[i]->shadow);
        SAFE_DELETE(self->walkers[i]);
    }
    self->walkers.clear();
    self->walkerShadows.clear();
    DeleteAll(self->areas);
    DeleteAll(self->birds);
    DeleteAll(self->props);
    for (unsigned i = 0; i < self->groups.size; i++) {
        for (unsigned j = 0; j < self->groups[i].Size(); j++)
            SAFE_DELETE(self->groups[i][j]);
        self->groups[i].clear();
    }
    GroupsShrink(&self->groups, self->groups.size, EmptyTag());
    for (int i = 0; i < self->markers.size; i++)
        SAFE_DELETE(self->markers[i]);
    self->markers.clear();
    for (int i = 0; i < self->shadows.size; i++)
        SAFE_DELETE(self->shadows[i]);
    self->shadows.clear();
    SAFE_DELETE(self->sky);
    SAFE_DELETE(self->light);
    self->unkd1c = false;
    self->unkd1d = false;
    self->unk7a0 = false;
    PlacesShrink(&self->places, self->places.size, EmptyTag());
    NamesShrink(&self->names, self->names.size, EmptyTag());
    SeatsShrink(&self->seats, self->seats.size, EmptyTag());
}
