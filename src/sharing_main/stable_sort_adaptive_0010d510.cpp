/* HSTMATCH module=hstp_trans_main.prx start=0x0010d510 end=0x0010d74c symbol=FUN_0010d510 lang=c++ */
/* Clone of src/eboot/stable_sort_adaptive_00107750.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm4); exact match verified; names and types await human review. */
/* The recursive half of std::stable_sort with a buffer (called by stable_sort_by_key_00106edc.cpp): objects by the
   float at +0x20, larger keys first. Halves that fit the buffer are sorted into it and merged back, longer ranges
   recurse and are merged in place. */
struct Obj {
    char pad[0x20];
    float key;
};
struct Greater {
    bool operator()(Obj *a, Obj *b) const { return a->key > b->key; }
};
struct It {
    Obj **p;
    It() {}
    It(Obj **q) : p(q) {}
    Obj *&operator*() const { return *p; }
    It &operator--() { --p; return *this; }
    It operator+(int n) const { It r = *this; r.p += n; return r; }
};
inline int operator-(const It &a, const It &b) { return a.p - b.p; }
struct TempBuf;
struct BufIt {
    Obj **p;
    TempBuf *owner;
    BufIt() {}
    BufIt(Obj **q, TempBuf *b) : p(q), owner(b) {}
    BufIt operator+(int n) const { BufIt r = *this; r.p += n; return r; }
};
inline int operator-(const BufIt &a, const BufIt &b) { return a.p - b.p; }
extern "C" {
void FUN_0010d488(It first, It last, Greater comp);
void FUN_0010d510(It first, It last, BufIt buffer, BufIt buffer_end, Greater comp);
It FUN_0010ea68(BufIt first1, BufIt last1, BufIt first2, BufIt last2, It out, Greater comp);
void FUN_0010eb80(It first, It middle, It last, Greater comp, int count1, int count2, BufIt buffer, BufIt buffer_end);
void FUN_0010ef94(It first, It last, BufIt buffer, Greater comp);
}
extern "C" void FUN_0010d510(It first, It last, BufIt buffer, BufIt buffer_end, Greater comp)
{
    int n = last - first;
    if (n <= 1)
        return;
    if (n == 2) {
        Obj *b = *--last;
        Obj *a = *first;
        if (comp(b, a)) {
            *first = b;
            *last = a;
        }
        return;
    }
    if (n <= 20) {
        FUN_0010d488(first, last, comp);
        return;
    }
    int half = n - n / 2;
    It middle = first + half;
    if (n <= buffer_end - buffer) {
        FUN_0010ef94(first, middle, buffer, comp);
        FUN_0010ef94(middle, last, buffer + half, comp);
        FUN_0010ea68(buffer, buffer + half, buffer + half, buffer + n, first, comp);
    } else {
        FUN_0010d510(first, middle, buffer, buffer_end, comp);
        FUN_0010d510(middle, last, buffer, buffer_end, comp);
        FUN_0010eb80(first, middle, last, comp, middle - first, last - middle, buffer, buffer_end);
    }
}
