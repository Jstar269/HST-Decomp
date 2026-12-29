/* HSTMATCH module=hstp_trans_main.prx start=0x000d4b28 end=0x000d4e34 symbol=FUN_000d4b28 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/deleting_dtor_vectors_000d0f2c.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): one vector class with iterators, a const Size() and one clear() for the three arrays, plain loops, SAFE_DELETE of hst/safe_delete.h, members destroyed through their classes; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null test of p180 is written twice, before SAFE_DELETE and in it (retail has both; 2 words short with one). */
#include "hst/safe_delete.h"
#pragma inline_depth(8)
extern "C" {
void FUN_00000a00(void *);
void FUN_000702c4(void *, int);
void FUN_000d926c(void *, int);
void FUN_000d92d4(void *, int);
void FUN_000ea264(void *, int);
extern char DAT_003b076c;
}

/* Objects the scene owns, deleted through their virtual destructors. */
struct Owned { virtual ~Owned(); };
struct OwnedA : Owned { virtual ~OwnedA(); };
struct OwnedB : Owned { virtual ~OwnedB(); };

struct Alloc {};

/* Growable array of owned objects. The library puts a class with an implicit destructor around the storage. */
template <class T>
struct VecBase {
    T **data;
    unsigned size;
    unsigned capacity;
    ~VecBase();
};
template <class T>
struct Vec : VecBase<T> {
    struct Iter {
        T **p;
        Iter(T **q) : p(q) {}
        Iter &operator++() { ++p; return *this; }
        T *&operator*() const { return *p; }
        friend bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
        friend bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }
    };
    Iter begin() const { return Iter(this->data); }
    Iter end() { return Iter(this->data + this->size); }
    T *&operator[](unsigned i) { return this->data[i]; }
    void clear() { int n = this->size; shrink(n, Alloc()); }
    unsigned Size() const { return this->size; }
    void shrink(int n, Alloc) { this->size -= n; }
};
template <> inline VecBase<Owned>::~VecBase() { FUN_000702c4(this, 0); }
template <> inline VecBase<OwnedA>::~VecBase() { FUN_000d926c(this, 0); }
template <> inline VecBase<OwnedB>::~VecBase() { FUN_000d92d4(this, 0); }

struct Self {
    void *vptr;
    char pad0[0xc4];
    Vec<Owned> v0;          /* 0x0c8 */
    Owned *p_d4;            /* 0x0d4 */
    char pad2[0x180 - 0xd8];
    Owned *p180;            /* 0x180 */
    Owned *p184;            /* 0x184 */
    Owned *p188;            /* 0x188 */
    char pad3[4];
    Owned *p190;            /* 0x190 */
    Owned *p194;            /* 0x194 */
    char pad4[0x1a8 - 0x198];
    Vec<OwnedA> v1;         /* 0x1a8 */
    Vec<OwnedB> v2;         /* 0x1b4 */
};

/* Deleting destructor: delete the owned objects, empty the arrays, then destroy the members and the base. */
extern "C" Self *FUN_000d4b28(Self *self, short flag)
{
    if (self != 0) {
        self->vptr = &DAT_003b076c;
        for (Vec<Owned>::Iter it = self->v0.begin(); it != self->v0.end(); ++it)
            SAFE_DELETE(*it);
        self->v0.clear();
        if (self->p180 != 0)
            SAFE_DELETE(self->p180);
        SAFE_DELETE(self->p184);
        SAFE_DELETE(self->p190);
        for (int i = 0; i < self->v1.Size(); i++)
            SAFE_DELETE(self->v1[i]);
        self->v1.clear();
        for (int i = 0; i < self->v2.Size(); i++)
            SAFE_DELETE(self->v2[i]);
        self->v2.clear();
        SAFE_DELETE(self->p188);
        SAFE_DELETE(self->p_d4);
        SAFE_DELETE(self->p194);
        self->v2.~Vec();
        self->v1.~Vec();
        self->v0.~Vec();
        FUN_000ea264(self, 0);
        if (flag > 0)
            FUN_00000a00(self);
    }
    return self;
}
