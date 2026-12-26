/* HSTMATCH module=hstp_trans_main.prx start=0x001d2534 end=0x001d2ac8 symbol=FUN_001d2534 lang=c++ */
/* Reconstruction by an AI agent: port of lobby_stage_dtor_001c4170.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern void *DAT_003b25ec;          /* vtable of the class */
extern MatchSetup DAT_003eb048;
extern void *DAT_003f3450;
extern void *DAT_003f344c;
extern void *DAT_003f468c[KEEP_COUNT]; /* models kept for the match */
extern void *DAT_003ba2c4;
void FUN_000009e4(void *);
void FUN_00000a00(void *);
void *FUN_00000bcc(unsigned size);
void FUN_0001ed28(void *, int);
void FUN_000429c8(void *);
void FUN_0005e860(void *, int);
void *FUN_000934c8(void *model);
void FUN_000935b4(void *model, void *from);
void FUN_00094e8c(void *model);
void FUN_001329f8(void);
void FUN_0013895c(void);
void FUN_001623e0(void *, int);
void FUN_001dce24(void *, int);
void *FUN_0029a220(Target *target);
void FUN_0029b490(void *, int);
void FUN_0029b620(void *);
void FUN_0029c6a8(void *, int);
void FUN_002b40c8(void);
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
        model = FUN_000934c8(model);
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
        FUN_001dce24(v, 0);
}

static inline void DestroyBuffers(void *v)
{
    if (v)
        FUN_0005e860(v, 0);
}

extern "C" LobbyStage *FUN_001d2534(LobbyStage *self, short deleting)
{
    if (self != 0) {
        self->vtable = &DAT_003b25ec;
        if (DAT_003eb048.ready) {
            MatchSetup *setup = &DAT_003eb048;
            FUN_002b40c8();
            if (self->playerKept == 0) {
                FUN_00094e8c(DAT_003f3450);
                DAT_003f468c[KEEP_PLAYER] = NewModel();
                FUN_000935b4(DAT_003f468c[KEEP_PLAYER], DAT_003f3450);
            }
            for (Iter<Target *> it = self->targets.begin(); it != self->targets.end(); ++it) {
                Target *target = *it;
                void *model = FUN_0029a220(target);
                if (model != 0) {
                    if (target->Type() == TARGET_PERSON) {
                        if (DAT_003f468c[KEEP_OPPONENT] == 0 && setup->opponent == target->id) {
                            FUN_00094e8c(model);
                            DAT_003f468c[KEEP_OPPONENT] = NewModel();
                            FUN_000935b4(DAT_003f468c[KEEP_OPPONENT], model);
                        }
                        if (DAT_003f468c[KEEP_PARTNER] == 0 && setup->partner == target->id) {
                            FUN_00094e8c(model);
                            DAT_003f468c[KEEP_PARTNER] = NewModel();
                            FUN_000935b4(DAT_003f468c[KEEP_PARTNER], static_cast<Person *>(target));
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
        FUN_0029b620(self->items);
        FUN_001329f8();
        FUN_0013895c();
        FUN_000429c8(DAT_003ba2c4);
        if (self->doors != 0) {
            FUN_0029c6a8(self->doors, 1);
            self->doors = 0;
        }
        SafeDelete(self->itemNames);
        SafeDelete(self->unk164);
        SafeDelete(self->sound);
        SafeDelete(self->group);
        if (self->events != 0) {
            FUN_001623e0(self->events, 1);
            self->events = 0;
        }
        DAT_003f3450 = 0;
        DAT_003f344c = 0;
        FUN_0029b490(self->items, -1);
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
        FUN_0001ed28(self, 0);
        if (deleting > 0)
            FUN_00000a00(self);
    }
    return self;
}
