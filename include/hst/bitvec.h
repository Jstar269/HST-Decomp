/* Bit-vector storage and its one-bit iterator. */
#ifndef HST_BITVEC_H
#define HST_BITVEC_H

typedef struct BitIt {
    unsigned *p;
    unsigned mask;
#ifdef __cplusplus
    BitIt(unsigned *pp, unsigned m) : p(pp), mask(m) {}
    BitIt(const BitIt &o) : p(o.p), mask(o.mask) {}
    BitIt &operator=(bool x)
    {
        if (x) *p |= mask;
        else *p &= ~mask;
        return *this;
    }
#endif
} BitIt;

typedef struct BitVec {
    unsigned *data;
    unsigned size; /* bits in use */
    unsigned cap;  /* words allocated */
#ifdef __cplusplus
    BitIt at(unsigned i) { return BitIt(data + (i >> 5), 1u << (i & 31)); }
#endif
} BitVec;

#endif
