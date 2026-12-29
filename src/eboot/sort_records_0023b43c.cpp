/* HSTMATCH module=EBOOT.BIN start=0x0023b43c end=0x0023b5c0 symbol=FUN_0023b43c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the iterator comes from hst/item_iterator.h, whose operator- accounts for the frame without a tag parameter; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
#pragma inline_depth(8)
#include "hst/item_iterator.h"

struct Key { unsigned short s[6]; unsigned int w; };
struct Entry { unsigned char type; char pad[3]; Key key; };
extern "C" {
Entry *FUN_0016bc30(int);
unsigned char FUN_00238cc0(Key *, Key *);
}
struct KeyLess {
    int operator()(const int &x, const int &y) const {
        Entry *a = FUN_0016bc30(x);
        Entry *b = FUN_0016bc30(y);
        int xok = (a->type - 4U) < 2;
        int yok = (b->type - 4U) < 2;
        if (xok && yok)
            return FUN_00238cc0(&a->key, &b->key);
        if (xok && !yok) return 1;
        if (!xok && yok) return 1;
        return 0;
    }
};
typedef ItemIterator<int> Iter;
static inline Iter FindMinimum(Iter first, Iter last, KeyLess cmp)
{
    Iter best = first;
    if (first != last) {
        while (++first != last) {
            if (cmp(*first, *best))
                best = first;
        }
    }
    return best;
}
static inline void Swap(Iter a, Iter b)
{
    int value = *a;
    *a = *b;
    *b = value;
}
extern "C" void FUN_0023b43c(Iter first, Iter last, KeyLess comp)
{
    if (first != last) {
        Iter limit = last - 1;
        for (; first < limit; ++first) {
            Iter best = FindMinimum(first, last, comp);
            if (best != first)
                Swap(best, first);
        }
    }
}
