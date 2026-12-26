/* HSTMATCH module=hstp_trans_main.prx start=0x00290350 end=0x002904c0 symbol=FUN_00290350 lang=c++ */
/* Clone of src/eboot/vec_append_fast_0027eedc.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* Vector append of n copies of a 40-byte polymorphic element: fill in place when there is room, else
   grow and take the slow path. The early return of the inline body gives the sunk slow call. */
#pragma inline_depth(8)

inline void *operator new(unsigned int, void *p) { return p; }

extern "C" {
extern void *__vt__10C_0027e6d4;
}

struct False {};

struct Pair {
    char a, b;
};

struct C_0027e6d4 {
    virtual ~C_0027e6d4();
    short s0, s1, s2, s3, s4, s5, s6;
    Pair p[5];
    char c[9];
    unsigned char b;
    short end;

};

struct Vector {
    C_0027e6d4 *data;
    unsigned int size;
    unsigned int capacity;
};

extern "C" {
void FUN_00290c88(Vector *, unsigned int);
void FUN_002908f4(Vector *, unsigned int, const C_0027e6d4 &);
}

inline void AppendCopies(Vector *self, unsigned int n, const C_0027e6d4 &elem)
{
    unsigned int cap = self->capacity;
    if (n > cap || cap - n < self->size) {
        FUN_00290c88(self, self->size + n - cap);
    } else {
        C_0027e6d4 *dest = self->data + self->size;
        for (; n != 0; --n) {
            new (dest) C_0027e6d4(elem);
            ++dest;
            ++self->size;
        }
        return;
    }
    FUN_002908f4(self, n, elem);
}


extern "C" void FUN_00290350(Vector *self, unsigned int n, const C_0027e6d4 &elem, False)
{
    AppendCopies(self, n, elem);
}
