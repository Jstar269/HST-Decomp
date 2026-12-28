/* HSTMATCH module=hstp_trans_main.prx start=0x0010ff44 end=0x00110100 symbol=FUN_0010ff44 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. Probably an algorithm template of CodeWarrior's C++ library; nothing in the game names it. */
/* Merges two sorted ranges of object pointers backwards by descending float key at +0x20. */
#pragma inline_depth(8)

extern "C" void *FUN_000111c0(void *dst, const void *src, unsigned n);

struct Obj {
    char pad[0x20];
    float key;
};

struct It {
    Obj **p;
    It() {}
    It(Obj **q) : p(q) {}
    It &operator--() { --p; return *this; }
    It &operator++() { ++p; return *this; }
    Obj *&operator*() const { return *p; }
};

inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return a.p != b.p; }

struct Greater {
    bool operator()(const Obj *const &a, const Obj *const &b) const {
        return a->key > b->key;
    }
};

struct TempBuf;

struct TempBufIter {
    Obj **p;
    TempBuf *buf;
    TempBufIter &operator--() { --p; return *this; }
    TempBufIter &operator++() { ++p; return *this; }
    Obj *operator*() const { return *p; }
};

inline bool operator==(const TempBufIter &a, const TempBufIter &b) { return a.p == b.p; }
inline bool operator!=(const TempBufIter &a, const TempBufIter &b) { return a.p != b.p; }

inline It copy_backward(TempBufIter first, TempBufIter last, It result) {
    while (last != first)
        *--result = *--last;
    return result;
}

inline It copy_backward(It first, It last, It result) {
    int n = last.p - first.p;
    Obj **dst = result.p - n;
    FUN_000111c0(dst, first.p, n * sizeof(Obj *));
    return It(dst);
}

extern "C" It FUN_0010ff44(It first1, It last1, TempBufIter first2, TempBufIter last2, It result, Greater comp) {
    if (first1 == last1)
        return copy_backward(first2, last2, result);
    if (first2 == last2)
        return copy_backward(first1, last1, result);
    --last1;
    --last2;
    while (true) {
        if (comp(*last2, *last1)) {
            *--result = *last1;
            if (first1 == last1)
                return copy_backward(first2, ++last2, result);
            --last1;
        } else {
            *--result = *last2;
            if (first2 == last2)
                return copy_backward(first1, ++last1, result);
            --last2;
        }
    }
}
