/* The library's stable sort of the 80-byte draw records (0xb4578 to 0xb7bcc): record, order, iterator, buffer iterator. */
#ifndef HST_DRAW_SORT_H
#define HST_DRAW_SORT_H

struct Rec {
    float m[16];            /* 0x00 matrix; m[14] is the depth */
    int id;                 /* 0x40 */
    Rec() {}
    /* Member-by-member copy (the library also copies whole records). */
    Rec(const Rec &s, int)
    {
        m[0] = s.m[0];
        m[1] = s.m[1];
        m[2] = s.m[2];
        m[3] = s.m[3];
        m[4] = s.m[4];
        m[5] = s.m[5];
        m[6] = s.m[6];
        m[7] = s.m[7];
        m[8] = s.m[8];
        m[9] = s.m[9];
        m[10] = s.m[10];
        m[11] = s.m[11];
        m[12] = s.m[12];
        m[13] = s.m[13];
        m[14] = s.m[14];
        m[15] = s.m[15];
        id = s.id;
    }
} __attribute__((aligned(16)));

/* Order: ascending by the depth of the matrix. */
struct Comp {
    bool operator()(Rec a, Rec b) const { return a.m[14] < b.m[14]; }
};

struct RandomAccessTag {};

struct It {
    Rec *p;
    It() {}
    It(Rec *q) : p(q) {}
    Rec &operator*() const { return *p; }
    It &operator+=(int n) { p += n; return *this; }
    It operator+(int n) const { It r; r.p = p + n; return r; }
    int operator-(const It &o) const { return p - o.p; }
    bool operator==(const It &o) const { return p == o.p; }
    bool operator!=(const It &o) const { return !(*this == o); }
};

struct TempBuffer;

/* Writes to raw memory of a temporary buffer: assigns to the records that live, constructs the others. */
struct BufferIt {
    Rec *p;
    TempBuffer *buffer;
    int operator-(const BufferIt &o) const { return p - o.p; }
    bool operator==(const BufferIt &o) const { return p == o.p; }
    bool operator!=(const BufferIt &o) const { return p != o.p; }
    Rec &operator*() const { return *p; }
    BufferIt &operator++() { ++p; return *this; }
    BufferIt &operator--() { --p; return *this; }
};

static inline int DistanceOf(It first, It last, RandomAccessTag) { return last - first; }
static inline int Distance(It first, const It &last)
{
    RandomAccessTag tag;
    return DistanceOf(first, last, tag);
}
static inline void Advance(It &it, int n) { it += n; }

#endif
