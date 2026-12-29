/* HSTMATCH module=hstp_trans_main.prx start=0x000d9498 end=0x000d958c symbol=FUN_000d9498 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/vec_append_fast_000d57a8.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the body is the append() member of the vector, with an early return after the in-place path instead of a goto; exact match verified; names and types await human review. */
#pragma inline_depth(8)

inline void *operator new(unsigned, void *p) { return p; }

struct Elem {
    int unk00[8];
    Elem(const Elem &o)
    {
        unk00[0] = o.unk00[0];
        unk00[1] = o.unk00[1];
        unk00[2] = o.unk00[2];
        unk00[3] = o.unk00[3];
        unk00[4] = o.unk00[4];
        unk00[5] = o.unk00[5];
        unk00[6] = o.unk00[6];
        unk00[7] = o.unk00[7];
    }
};

struct Tag {};
class Vec;
extern "C" unsigned FUN_000da4b8(Vec *, unsigned);
extern "C" void FUN_000da224(Vec *, unsigned, const Elem &);

class Vec {
public:
    /* Adds `n` copies of `x`: in place when they fit, otherwise after growing. */
    void append(unsigned n, const Elem &x)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000da4b8(this, size + n - capacity);
        } else {
            construct_at_end(n, x, Tag());
            return;
        }
        FUN_000da224(this, n, x);
    }

private:
    void construct_at_end(unsigned n, const Elem &x, Tag)
    {
        Elem *p = data + size;
        for (; n != 0; --n) {
            new (p) Elem(x);
            ++p;
            ++size;
        }
    }

    Elem *data;
    unsigned size;
    unsigned capacity;
};

extern "C" void FUN_000d9498(Vec *self, unsigned n, const Elem &x)
{
    self->append(n, x);
}
