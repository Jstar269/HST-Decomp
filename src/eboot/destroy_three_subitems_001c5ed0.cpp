/* HSTMATCH module=EBOOT.BIN start=0x001c5ed0 end=0x001c5f54 symbol=FUN_001c5ed0 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1, C++ reconstruction) */
struct Item {
    virtual void d0();
    virtual void d1();
    virtual void m();
};

template <class T>
struct It {
    T *p;
    It(T *x) : p(x) {}
    T &operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
};

template <class T>
inline bool operator==(const It<T> &a, const It<T> &b) {
    return a.p == b.p;
}

template <class T>
inline bool operator!=(const It<T> &a, const It<T> &b) {
    return !(a == b);
}

struct Vec {
    Item **data;
    int size;
    It<Item *> begin() const { return It<Item *>(data); }
    It<Item *> end() { return It<Item *>(data + size); }
};

struct Obj {
    char pad[0x40];
    Vec vec;
};

extern "C" void FUN_001c5ed0(Obj *self)
{
    for (It<Item *> it = self->vec.begin(); it != self->vec.end(); ++it) {
        (*it)->m();
    }
}
