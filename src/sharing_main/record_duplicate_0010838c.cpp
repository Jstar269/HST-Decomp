/* HSTMATCH module=hstp_trans_main.prx start=0x0010838c end=0x00108558 symbol=FUN_0010838c lang=c++ */
/* Clone of src/eboot/record_duplicate_00102a88.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane lnm2); exact match verified; names and types await human review. */
/* Makes a copy of the record with the given name and puts it into the list, at pos or at the end. */
extern "C" {
    extern int FUN_00014934(const char *, const char *);
    extern void FUN_0010532c(const void *, const char *);
    extern char DAT_0037f91c;
}

#pragma inline_depth(8)
struct Tag {};

struct Rec {
    int w0;
    short s4, s6, s8, s10, s12;
    unsigned short s14;
    const char *name;
    int w20, w24, w28, w32, w36, w40;
};

template <class T> struct It {
    T *p_;
    It(T *p) : p_(p) {}
    T &operator*() const { return *p_; }
    It &operator+=(int n) { p_ += n; return *this; }
    It &operator++() { ++p_; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

struct Rec;
template <class T> struct Vec;
extern "C" void FUN_0010cef0(Vec<Rec *> *v, Rec **x, Tag f);
extern "C" void FUN_0010d030(Vec<Rec *> *v, Rec **pos, Rec **x, Tag f);
template <class T> struct Vec {
    T *data_;
    unsigned size_;
    unsigned cap_;
    It<T> begin() const { return It<T>(data_); }
    It<T> end() { return It<T>(data_ + size_); }
    T &at(unsigned i) { return data_[i]; }
    T &back() { return at(size_ - 1); }
    void insert(It<T> p, const T &x) { FUN_0010d030(this, (Rec **)p.p_, (Rec **)&x, Tag()); }
    void push_back(const T &x)
    {
        if (size_ < cap_) {
            ++size_;
            back() = x;
        } else {
            FUN_0010cef0(this, (Rec **)&x, Tag());
        }
    }
};


extern "C" void FUN_0010cef0(Vec<Rec *> *v, Rec **x, Tag f);

struct Container {
    char pad[0x10];
    Vec<Rec *> recs;
};

static inline Rec *Find(Container *self, const char *name)
{
    for (It<Rec *> it = self->recs.begin(); it != self->recs.end(); ++it) {
        Rec *r = *it;
        if (FUN_00014934(r->name, name) == 0) return r;
    }
    FUN_0010532c(&DAT_0037f91c, name);
    return 0;
}

extern "C" Rec *FUN_0010838c(Container *self, const char *name, int pos)
{
    Rec *n = new Rec;
    *n = *Find(self, name);
    if (pos >= 0) {
        self->recs.insert(self->recs.begin() += pos, n);
    } else {
        self->recs.push_back(n);
    }
    return n;
}
