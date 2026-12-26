/* HSTMATCH module=EBOOT.BIN start=0x0027eedc end=0x0027f04c symbol=FUN_0027eedc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; near miss (19 words differ). */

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
    short s[7];
    Pair p[5];
    char c[9];
    unsigned char b;
    short end;

    C_0027e6d4(const C_0027e6d4 &src) {
        for (int i = 0; i < 7; i++) s[i] = src.s[i];
        const Pair *ps = src.p;
        Pair *pd = p;
        int i5 = 5;
        do {
            int b0 = ps->a;
            int b1 = ps->b;
            pd->a = b0;
            pd->b = b1;
            ++ps;
            ++pd;
        } while (--i5 > 0);
        const char *cs = src.c;
        char *cd = c;
        int i9 = 9;
        do {
            char b = *cs++;
            *cd++ = b;
        } while (--i9 > 0);
        b = src.b;
        end = src.end;
    }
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

extern "C" void FUN_0027eedc(Vector *self, unsigned int n, const C_0027e6d4 &elem, False)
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
        goto done;
    }
    FUN_0027f480(self, n, elem);
done:;
}

// 2026-12-05: 92/92 words, 19 differ, first +0x78. Re-reading size
// and placing the grow call before the fast-fill branch's shared tail restores
// retail's prologue and loop-entry schedule. Pair and char copy loop temporary
// registers and load ordering still differ. Tested pair-local declarations, all
// inline pair-copy helper parameter orders, and assignment-operator variants.
// The goto is compiler steering: this candidate is not source-rules clean.
// A direct return instead produces 94/92 words and 73 differ.
// near miss from lane terraflex-20261205 (unreviewed)
