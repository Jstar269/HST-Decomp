/* HSTMATCH module=hstp_trans_main.prx start=0x00108aec end=0x00108cec symbol=FUN_00108aec lang=c++ data=0x0037f99c */
/* Reconstruction by an AI agent: port of node_list_draw_001031e8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the nodes of a list in either direction, between the list's own begin and end calls. */
class Node {
public:
    virtual void v0();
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
    virtual void v11();
    virtual void Draw(bool reversed);
};

template <class T> struct It {
    T *p_;
    It(T *p) : p_(p) {}
    T &operator*() const { return *p_; }
    It &operator++() { ++p_; return *this; }
    It &operator--() { --p_; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

template <class T> struct RevIt {
    T *deref_;              /* second pointer of the 8-byte reverse iterator (library issue 198); never written here */
    It<T> current_;
    explicit RevIt(It<T> i) : current_(i) {}
    T &operator*() const { return current_.p_[-1]; }
    RevIt &operator++() { --current_; return *this; }
};
template <class T> inline bool operator==(const RevIt<T> &a, const RevIt<T> &b) { return a.current_ == b.current_; }
template <class T> inline bool operator!=(const RevIt<T> &a, const RevIt<T> &b) { return !(a == b); }

template <class R, class T, class A> struct MemFun1 {
    typedef T *first_argument_type;
    typedef A second_argument_type;
    typedef R result_type;
    R (T::*pm_)(A);
    explicit MemFun1(R (T::*pm)(A)) : pm_(pm) {}
    R operator()(T *p, A a) const { return (p->*pm_)(a); }
};
template <class R, class T, class A> inline MemFun1<R, T, A> mem_fun(R (T::*pm)(A)) { return MemFun1<R, T, A>(pm); }

template <class Op> struct Binder2nd {
    Op op_;
    typename Op::second_argument_type value_;
    Binder2nd(const Op &op, const typename Op::second_argument_type &v) : op_(op), value_(v) {}
    typename Op::result_type operator()(const typename Op::first_argument_type &x) const { return op_(x, value_); }
};
template <class Op, class T> inline Binder2nd<Op> bind2nd(const Op &op, const T &x)
{
    return Binder2nd<Op>(op, typename Op::second_argument_type(x));
}

template <class I, class F> inline F for_each(I first, I last, F f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}

template <class T> struct Vec {
    T *data_;
    unsigned size_;
    unsigned cap_;
    It<T> begin() { return It<T>(data_); }
    It<T> end() { return It<T>(data_ + size_); }
    RevIt<T> rbegin() { return RevIt<T>(It<T>(data_ + size_)); }
    RevIt<T> rend() { return RevIt<T>(It<T>(data_)); }
};

struct NodeList {
    char pad00[0x10];
    Vec<Node *> nodes;      /* 0x10 */
    char pad1c[0x24 - 0x1c];
    bool reversed;          /* 0x24 */
    char pad25[0x4c - 0x25];
    float unk4c;            /* 0x4c */
    unsigned char unk50;    /* 0x50 */
};

extern "C" void FUN_00108cec(NodeList *, float, unsigned char);
extern "C" void FUN_00108da0(NodeList *);

extern "C" void FUN_00108aec(NodeList *self)
{
    FUN_00108cec(self, self->unk4c, self->unk50);
    if (self->reversed)
        for_each(self->nodes.rbegin(), self->nodes.rend(), bind2nd(mem_fun(&Node::Draw), self->reversed));
    else
        for_each(self->nodes.begin(), self->nodes.end(), bind2nd(mem_fun(&Node::Draw), self->reversed));
    FUN_00108da0(self);
}
