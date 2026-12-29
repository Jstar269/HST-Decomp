/* What the functions of one stable sort (0x106edc to 0x10a360 in EBOOT.BIN) pass to each other: pointers to objects that
   are sorted by the float at 0x20, larger keys first, with a temporary buffer. C++ only; names provisional. */
#ifndef HST_KEYED_SORT_H
#define HST_KEYED_SORT_H

struct KeyedObj {
    char pad00[0x20];
    float key;                  /* 0x20 */
};

struct Greater {
    bool operator()(const KeyedObj *a, const KeyedObj *b) const { return a->key > b->key; }
};

/* Position in a range of object pointers. */
struct ItPos {
    KeyedObj **p;
};
struct It {
    KeyedObj **p;
    It() {}
    It(KeyedObj **q) : p(q) {}
    KeyedObj **base() const { return p; }
    KeyedObj *&operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
    It &operator--() { --p; return *this; }
    It &operator+=(int n) { p += n; return *this; }
    It &operator-=(int n) { p -= n; return *this; }
    It operator+(int n) const { It t(*this); t += n; return t; }
    It operator-(int n) const { It t(*this); t -= n; return t; }
    int operator-(const It &other) const { return p - other.p; }
    operator ItPos() const { ItPos t; t.p = p; return t; }
};
inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return !(a == b); }

/* The temporary buffer: raw memory of which the first `live` elements are constructed. */
struct TempBuffer {
    int capacity;               /* 0x00 */
    int live;                   /* 0x04 */
    KeyedObj **data;            /* 0x08 */
#ifdef KEYED_SORT_OWNS_BUFFER
    TempBuffer(int count);
    ~TempBuffer();
#endif
};

/* A place in the temporary buffer that is written: assigns to an element that lives, constructs one behind them. */
struct BufferSlot {
    KeyedObj **p;               /* 0x00 */
    TempBuffer *buffer;         /* 0x04 */
    BufferSlot(KeyedObj **q, TempBuffer *b) : p(q), buffer(b) {}
    void operator=(KeyedObj *const &value)
    {
        if (p - buffer->data < buffer->live) {
            *p = value;
        } else {
            if (p != 0)
                *p = value;
            ++buffer->live;
        }
    }
};

/* Position in the temporary buffer. */
struct BufferIt {
    KeyedObj **p;               /* 0x00 */
    TempBuffer *buffer;         /* 0x04 */
    BufferIt() {}
    BufferIt(KeyedObj **q, TempBuffer *b) : p(q), buffer(b) {}
    KeyedObj *operator*() const { return *p; }
    BufferIt &operator++() { ++p; return *this; }
    BufferIt &operator--() { --p; return *this; }
    BufferIt operator+(int n) const { BufferIt r = *this; r.p += n; return r; }
    int operator-(const BufferIt &o) const { return p - o.p; }
    BufferSlot Slot() const { return BufferSlot(p, buffer); }
};
inline bool operator==(const BufferIt &a, const BufferIt &b) { return a.p == b.p; }
inline bool operator!=(const BufferIt &a, const BufferIt &b) { return a.p != b.p; }

#endif
