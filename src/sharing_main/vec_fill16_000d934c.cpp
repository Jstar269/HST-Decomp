/* HSTMATCH module=hstp_trans_main.prx start=0x000d934c end=0x000d9420 symbol=FUN_000d934c lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/vec_fill16_000d565c.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the body is the append() member of the vector, with an early return after the in-place path instead of a goto; exact match verified; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }

struct Elem {
    int unk00[4];
    Elem(const Elem &o)
    {
        unk00[0] = o.unk00[0];
        unk00[1] = o.unk00[1];
        unk00[2] = o.unk00[2];
        unk00[3] = o.unk00[3];
    }
};

struct Tag {};
class Vec;
extern "C" unsigned FUN_000da140(Vec *, unsigned);
extern "C" void FUN_000d9eec(Vec *, unsigned, const Elem &);

class Vec {
public:
    /* Adds `n` copies of `x`: in place when they fit, otherwise after growing. */
    void append(unsigned n, const Elem &x)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000da140(this, size + n - capacity);
        } else {
            construct_at_end(n, x, Tag());
            return;
        }
        FUN_000d9eec(this, n, x);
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

extern "C" void FUN_000d934c(Vec *self, unsigned n, const Elem &x)
{
    self->append(n, x);
}
