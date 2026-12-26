/* HSTMATCH module=EBOOT.BIN start=0x001c4170 end=0x001c4704 symbol=FUN_001c4170 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Destructor of the lobby stage. When a match starts from here it first keeps copies of the models of the player, of
   the opponent and of the partner for the match, then deletes the objects of the stage, last one first. */
#pragma inline_depth(8)

enum { KEEP_PLAYER = 0, KEEP_OPPONENT = 1, KEEP_PARTNER = 3, KEEP_COUNT = 4, TARGET_PERSON = 3, MODEL_SIZE = 224 };

struct Tag {};

struct MatchSetup {
    signed char ready;      /* 0x00 */
    char pad01[0x36 - 1];
    short opponent;         /* 0x36 */
    char pad38[0x3a - 0x38];
    short partner;          /* 0x3a */
};

struct Target {
    virtual ~Target();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Type();
    char pad04[0x34 - 4];
    int id;                 /* 0x34 */
};

struct ModelBody {
    char data[MODEL_SIZE];
};

struct Person : ModelBody, Target {
};

struct Object {
    virtual ~Object();
};

extern "C" {
extern void *DAT_00309320;          /* vtable of the class */
extern MatchSetup DAT_00341d10;
extern void *DAT_0034a118;
extern void *DAT_0034a114;
extern void *DAT_0034b340[KEEP_COUNT]; /* models kept for the match */
extern void *DAT_00310fc4;
void FUN_000009e4(void *);
void FUN_00000a00(void *);
void *FUN_00000bcc(unsigned size);
void FUN_0001f0f0(void *, int);
void FUN_000429a0(void *);
void FUN_0005da44(void *, int);
void *FUN_00091830(void *model);
void FUN_0009191c(void *model, void *from);
void FUN_00092ff8(void *model);
void FUN_00127788(void);
void FUN_0012d45c(void);
void FUN_00155ed8(void *, int);
void FUN_001ce748(void *, int);
void *FUN_00288a84(Target *target);
void FUN_00289cf4(void *, int);
void FUN_00289e84(void *);
void FUN_0028aeb4(void *, int);
void FUN_002a4938(void);
}

template <class T> struct Iter {
    T *p;
    Iter(T *x) : p(x) {}
    Iter &operator++() { ++p; return *this; }
    T &operator*() const { return *p; }
};
template <class T> inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return !(a == b); }

struct IteratorTraits {};

template <class T> struct ReverseIter {
    IteratorTraits traits;
    Iter<T> current;
    explicit ReverseIter(Iter<T> i) : current(i) {}
    T &operator*() const { return current.p[-1]; }
    ReverseIter &operator++() { --current.p; return *this; }
};
template <class T> inline bool operator==(const ReverseIter<T> &a, const ReverseIter<T> &b)
{
    return a.current == b.current;
}
template <class T> inline bool operator!=(const ReverseIter<T> &a, const ReverseIter<T> &b) { return !(a == b); }

template <class T> struct Vector {
    T *data;
    int size;
    int capacity;

    Iter<T> begin() const { return Iter<T>(data); }
    Iter<T> end() const { return Iter<T>(data + size); }
    ReverseIter<T> rbegin() { return ReverseIter<T>(end()); }
    ReverseIter<T> rend() { return ReverseIter<T>(begin()); }
    void shrink(int n, Tag) { size -= n; }
    void destroyLast(int n) { shrink(n, Tag()); }
    void eraseAll() { destroyLast(size); }
    void clear() { eraseAll(); }
};

template <class I, class F> inline F ForEach(I first, I last, F f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}

struct DeleteArray {
    void operator()(void *p) const { FUN_000009e4(p); }
};
struct DeleteObject {
    template <class T> void operator()(T *p) const { delete p; }
};

struct LobbyStage {
    void *vtable;           /* 0x000 */
    char pad004[0x3c - 4];
    void *events;           /* 0x03c */
    Vector<Target *> targets; /* 0x040 */
    Vector<void *> unk04c;  /* 0x04c */
    Vector<void *> unk058;  /* 0x058 */
    Vector<void *> buffers; /* 0x064 */
    Vector<void *> unk070;  /* 0x070 */
    Vector<void *> unk07c;  /* 0x07c */
    Vector<void *> unk088;  /* 0x088 */
    char pad094[0x98 - 0x94];
    int playerKept;         /* 0x098 */
    char pad09c[0x15c - 0x9c];
    Object *group;          /* 0x15c */
    Object *sound;          /* 0x160 */
    Object *unk164;         /* 0x164 */
    char pad168[0x178 - 0x168];
    Object *itemNames;      /* 0x178 */
    void *doors;            /* 0x17c */
    int items[3];           /* 0x180 */
};

static inline void *NewModel()
{
    void *model = FUN_00000bcc(MODEL_SIZE);
    if (model != 0)
        model = FUN_00091830(model);
    return model;
}

template <class T> static inline void SafeDelete(T *&p)
{
    if (p != 0) {
        delete p;
        p = 0;
    }
}

static inline void DestroyVector(void *v)
{
    if (v)
        FUN_001ce748(v, 0);
}

static inline void DestroyBuffers(void *v)
{
    if (v)
        FUN_0005da44(v, 0);
}

extern "C" LobbyStage *FUN_001c4170(LobbyStage *self, short deleting)
{
    if (self != 0) {
        self->vtable = &DAT_00309320;
        if (DAT_00341d10.ready) {
            MatchSetup *setup = &DAT_00341d10;
            FUN_002a4938();
            if (self->playerKept == 0) {
                FUN_00092ff8(DAT_0034a118);
                DAT_0034b340[KEEP_PLAYER] = NewModel();
                FUN_0009191c(DAT_0034b340[KEEP_PLAYER], DAT_0034a118);
            }
            for (Iter<Target *> it = self->targets.begin(); it != self->targets.end(); ++it) {
                Target *target = *it;
                void *model = FUN_00288a84(target);
                if (model != 0) {
                    if (target->Type() == TARGET_PERSON) {
                        if (DAT_0034b340[KEEP_OPPONENT] == 0 && setup->opponent == target->id) {
                            FUN_00092ff8(model);
                            DAT_0034b340[KEEP_OPPONENT] = NewModel();
                            FUN_0009191c(DAT_0034b340[KEEP_OPPONENT], model);
                        }
                        if (DAT_0034b340[KEEP_PARTNER] == 0 && setup->partner == target->id) {
                            FUN_00092ff8(model);
                            DAT_0034b340[KEEP_PARTNER] = NewModel();
                            FUN_0009191c(DAT_0034b340[KEEP_PARTNER], static_cast<Person *>(target));
                        }
                    }
                }
            }
        }
        ForEach(self->buffers.rbegin(), self->buffers.rend(), DeleteArray());
        ForEach(self->targets.rbegin(), self->targets.rend(), DeleteObject());
        self->buffers.clear();
        self->unk04c.clear();
        self->unk058.clear();
        self->unk070.clear();
        self->unk07c.clear();
        self->unk088.clear();
        self->targets.clear();
        FUN_00289e84(self->items);
        FUN_00127788();
        FUN_0012d45c();
        FUN_000429a0(DAT_00310fc4);
        if (self->doors != 0) {
            FUN_0028aeb4(self->doors, 1);
            self->doors = 0;
        }
        SafeDelete(self->itemNames);
        SafeDelete(self->unk164);
        SafeDelete(self->sound);
        SafeDelete(self->group);
        if (self->events != 0) {
            FUN_00155ed8(self->events, 1);
            self->events = 0;
        }
        DAT_0034a118 = 0;
        DAT_0034a114 = 0;
        FUN_00289cf4(self->items, -1);
        if (&self->unk088)
            DestroyVector(&self->unk088);
        if (&self->unk07c)
            DestroyVector(&self->unk07c);
        if (&self->unk070)
            DestroyVector(&self->unk070);
        if (&self->buffers)
            DestroyBuffers(&self->buffers);
        if (&self->unk058)
            DestroyVector(&self->unk058);
        if (&self->unk04c)
            DestroyVector(&self->unk04c);
        if (&self->targets)
            DestroyVector(&self->targets);
        FUN_0001f0f0(self, 0);
        if (deleting > 0)
            FUN_00000a00(self);
    }
    return self;
}
