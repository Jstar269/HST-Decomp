/* HSTMATCH module=EBOOT.BIN start=0x0015e470 end=0x0015e558 symbol=FUN_0015e470 lang=c++ */
/* Near miss (lane agy1224p8): 57/58 words (14 differ due to 1-word shift). All stack slots match retail (20, 36, 28); only the dead store `sw v1, 44(sp)` in the `b` delay slot is missing. */
struct Item {
    virtual ~Item();
    virtual void dummy1();
    virtual void dummy2();
    virtual int check();
    void *parent;
    char pad_8[8];
    char flag;
};

struct EmptyTag {};
extern "C" void FUN_00160298(void *vec, Item **item, EmptyTag tag);

struct Iter {
    Item **ptr;
};

struct CIter {
    Item *const *ptr;
    CIter(Item *const *p) : ptr(p) {}
    CIter(Iter i) : ptr(i.ptr) {}
    CIter &operator--() { --ptr; return *this; }
};

struct Container {
    char pad[20];
    Item **data;
    unsigned size;
    unsigned cap;

    Iter end() { Iter it; it.ptr = data + size; return it; }
    CIter cend() const { return CIter(data + size); }
    void push_back_imp(Item *const &x, EmptyTag)
    {
        if (size < cap) {
            size++;
            unsigned index = size - 1;
            data[index] = x;
        } else {
            FUN_00160298(&data, (Item **)&x, EmptyTag());
        }
    }
    void push_back(Item *const &x, EmptyTag)
    {
        push_back_imp(x, EmptyTag());
    }
};

extern "C" CIter FUN_0015e470(Container *self, Item *item)
{
    if (item != 0) {
        item->parent = self;
        if (item->check())
            item->flag = 0;
        self->push_back(item, EmptyTag());
        CIter it(self->end());
        --it;
        return it;
    }
    return self->cend();
}
// Tried (12 rounds): free operator-(Iter,int), member operator-(int) with/without user ctors,
// CIter(Iter) by value + two-level push_back_imp (matches ALL stack slots 20/36/28 exact, 57/58 words),
// CIter : Iter inheritance (emits sw v1,44(sp) but uses lwc1/swc1 into 0(s1), 59/58 words),
// user copy ctor on CIter, inline ~CIter() (adds move v0,zero and shifts regs), return --it,
// template converting ctor.
// Differs: in the 57/58 form, every instruction and stack offset matches retail except retail also
// emits `sw v1, 44(sp)` in the `b 0x15e544` delay slot after `sw v1, 0(s1)`.
