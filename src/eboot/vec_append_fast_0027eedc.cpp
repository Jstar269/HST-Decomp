/* HSTMATCH module=EBOOT.BIN start=0x0027eedc end=0x0027f04c symbol=FUN_0027eedc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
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
void FUN_0027f814(Vector *, unsigned int);
void FUN_0027f480(Vector *, unsigned int, const C_0027e6d4 &);
}

inline void AppendCopies(Vector *self, unsigned int n, const C_0027e6d4 &elem)
{
    unsigned int cap = self->capacity;
    if (n > cap || cap - n < self->size) {
        FUN_0027f814(self, self->size + n - cap);
    } else {
        C_0027e6d4 *dest = self->data + self->size;
        for (; n != 0; --n) {
            new (dest) C_0027e6d4(elem);
            ++dest;
            ++self->size;
        }
        return;
    }
    FUN_0027f480(self, n, elem);
}


extern "C" void FUN_0027eedc(Vector *self, unsigned int n, const C_0027e6d4 &elem, False)
{
    AppendCopies(self, n, elem);
}
