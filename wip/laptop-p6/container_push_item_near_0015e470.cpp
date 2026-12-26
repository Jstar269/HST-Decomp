/* HSTMATCH module=EBOOT.BIN start=0x0015e470 end=0x0015e558 symbol=FUN_0015e470 lang=c++ */
/* Hand-written reconstruction (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the Sharing draft wip/ptr_vec_add_item_0016a9fc.cpp of lane pn3; not exact; names and types await human review. */
/* Near miss, 1 word by hstmatch: +0xbc, the dead store in the last branch's delay slot goes to 28(sp) (the iterator copy), the game
   stores to 44(sp), a second object. Item 20(sp), copy 28(sp), end() result 36(sp) and the 48-byte frame match.
   2026-12-25 (lane p6): tens of thousands of generated forms (const references, result structs, return types that convert, iterator
   hierarchies, more by-value tags); no form with the same code wrote the last store into a slot other than the copy's. */
struct Mgr;
class Item {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3();
    Mgr *owner;
    char pad[8];
    char flag;
};

struct Tag {};
template <class T> struct It {
    T *p_;
    It(T *p) : p_(p) {}
};
template <class T> inline void Adv(It<T> &i, int n, Tag) { i.p_ += n; }
template <class T> inline It<T> operator-(It<T> a, int n) { Adv(a, -n, Tag()); return a; }

struct Alloc {};
struct PVec;
extern "C" void FUN_00160298(PVec *v, Item *const *x, Alloc a);
struct PVec {
    Item **data;
    unsigned size;
    unsigned capacity;
    It<Item *> end() { return It<Item *>(data + size); }
    void push_back(Item *const &x, Tag, Tag)
    {
        if (size < capacity) {
            ++size;
            unsigned i = size - 1;
            data[i] = x;
        } else {
            FUN_00160298(this, &x, Alloc());
        }
    }
};
struct Mgr {
    char pad[0x14];
    PVec items;
};

extern "C" It<Item *> FUN_0015e470(Mgr *m, Item *item)
{
    if (item != 0) {
        item->owner = m;
        if (item->v3() != 0) item->flag = 0;
        m->items.push_back(item, Tag(), Tag());
        return operator-(m->items.end(), 1);
    }
    return m->items.end();
}
