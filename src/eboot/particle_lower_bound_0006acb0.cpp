/* HSTMATCH module=EBOOT.BIN start=0x0006acb0 end=0x0006ae98 symbol=FUN_0006acb0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Particle { unsigned key; char pad[164]; unsigned char order; };
struct Node { Node *prev, *next; char gap[8]; Particle value; };
struct ListIt {
    Node *p;
    ListIt(Node *q) : p(q) {}
    ListIt(const ListIt &other) : p(other.p) {}
};
struct ParticleLess {
    bool operator()(const Particle &a, const Particle &b) const {
        if (a.key < b.key)
            return true;
        return a.order < b.order;
    }
};
inline void advance(ListIt &it, int n)
{
    if (n >= 0) {
        while (n > 0) {
            it.p = it.p->next;
            --n;
        }
    } else {
        while (n < 0) {
            it.p = it.p->prev;
            ++n;
        }
    }
}

extern "C" ListIt FUN_0006acb0(ListIt first, ListIt last, const Particle &v, ParticleLess comp)
{
    int count = 0;
    for (Node *p = first.p; p != last.p; p = p->next) ++count;
    while (count > 0) {
        ListIt mid = first;
        int half = count / 2;
        advance(mid, half);
        if (comp(mid.p->value, v)) {
            first.p = mid.p->next;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
