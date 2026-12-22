/* HSTMATCH module=EBOOT.BIN start=0x0023fad8 end=0x0023fe08 symbol=FUN_0023fad8 lang=c++ */
#pragma opt_strength_reduction off
struct Tag {};
struct BaseTag {};
struct FwdTag : BaseTag {};
struct Alloc {};
struct Record12 { int value[3]; };
template <class T> struct Vec {
    T *data;
    unsigned size;
    unsigned cap;
    unsigned count() const { return size; }
    void shrink(unsigned n, Alloc) { size -= n; }
    void swap(Vec &other) {
        unsigned c = cap; cap = other.cap; other.cap = c;
        T *p = data; data = other.data; other.data = p;
        unsigned n = size; size = other.size; other.size = n;
    }
};
typedef Vec<void *> PointerVec;
typedef Vec<Record12> RecordVec;
extern "C" {
extern char DAT_003098d8;
extern int DAT_0034a70c;
extern PointerVec DAT_0034a6d0, DAT_0034a6e8;
extern RecordVec DAT_0034a700;
void FUN_00053718(void *, int);
void FUN_00055e48(void *, int);
void FUN_0022909c(PointerVec *, void **, void **, FwdTag);
void FUN_0024627c(PointerVec *, void **, void **, FwdTag);
void FUN_00246328(RecordVec *, Record12 *, Record12 *, FwdTag);
void FUN_001466dc(PointerVec *, int);
void FUN_000b42f8(PointerVec *, int);
void FUN_0023e544(RecordVec *, unsigned, Tag);
void FUN_0023e5c0(RecordVec *, int);
void FUN_0013c970(void *, int);
void FUN_00056cb0(void *, int);
void FUN_0001f0f0(void *, int);
void FUN_00000a00(void *);
}
struct InnerMember {
    char data[4];
    ~InnerMember() { FUN_0013c970(this, 0); }
};
struct OuterMember { InnerMember inner; };
struct Obj {
    void *vtable;
    char unk04[0x5c];
    char sub60[0x240];
    OuterMember sub2a0;
};
extern "C" Obj *FUN_0023fad8(Obj *self, short flag)
{
    PointerVec first;
    PointerVec second;
    RecordVec third;
    FwdTag firstTag;
    FwdTag secondTag;
    FwdTag thirdTag;
    if (self) {
        self->vtable = &DAT_003098d8;
        if (--DAT_0034a70c <= 0) {
            unsigned i = 0;
            if (DAT_0034a6d0.count() != 0) {
                do {
                    void *p = DAT_0034a6d0.data[i];
                    if (p) {
                        FUN_00053718(p, 1);
                        DAT_0034a6d0.data[i] = 0;
                    }
                    ++i;
                } while (i < DAT_0034a6d0.count());
            }
            unsigned n = DAT_0034a6d0.size;
            DAT_0034a6d0.shrink(n, Alloc());
            first.data = 0;
            first.size = 0;
            first.cap = 0;
            FUN_0022909c(&first, DAT_0034a6d0.data,
                         DAT_0034a6d0.data + DAT_0034a6d0.size, firstTag);
            first.swap(DAT_0034a6d0);
            FUN_001466dc(&first, 0);
            i = 0;
            if (DAT_0034a6e8.count() != 0) {
                do {
                    void *p = DAT_0034a6e8.data[i];
                    if (p) {
                        FUN_00055e48(p, 1);
                        DAT_0034a6e8.data[i] = 0;
                    }
                    ++i;
                } while (i < DAT_0034a6e8.count());
            }
            n = DAT_0034a6e8.size;
            DAT_0034a6e8.shrink(n, Alloc());
            second.data = 0;
            second.size = 0;
            second.cap = 0;
            FUN_0024627c(&second, DAT_0034a6e8.data,
                         DAT_0034a6e8.data + DAT_0034a6e8.size, secondTag);
            second.swap(DAT_0034a6e8);
            FUN_000b42f8(&second, 0);
            FUN_0023e544(&DAT_0034a700, DAT_0034a700.size, Tag());
            third.data = 0;
            third.size = 0;
            third.cap = 0;
            FUN_00246328(&third, DAT_0034a700.data,
                         DAT_0034a700.data + DAT_0034a700.size, thirdTag);
            third.swap(DAT_0034a700);
            FUN_0023e5c0(&third, 0);
        }
        self->sub2a0.~OuterMember();
        FUN_00056cb0(self->sub60, -1);
        FUN_0001f0f0(self, 0);
        if (flag > 0)
            FUN_00000a00(self);
    }
    return self;
}
// NEAR 26/204, same length. Typed vectors, derived tags, temporary
// declaration order, reversed swap and one nested member destructor
// reproduce the stack layout and cleanup flow. Differences are confined to
// the first two size-clear schedules and the third clear's call setup.
// Signed size locals, reordered initialisation and a clear wrapper did not
// improve it. Explicit vtable assignment, pragma, tag/type evidence and
// shared vector definitions still need a clean reconstruction.
// near miss from lane terraflex-20261205 (unreviewed)
