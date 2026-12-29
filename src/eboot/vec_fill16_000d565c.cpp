/* HSTMATCH module=EBOOT.BIN start=0x000d565c end=0x000d5730 symbol=FUN_000d565c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the body is the append() member of the vector, with an early return after the in-place path instead of a goto; exact match verified; names and types await human review. */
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
extern "C" unsigned FUN_000d6450(Vec *, unsigned);
extern "C" void FUN_000d61fc(Vec *, unsigned, const Elem &);

class Vec {
public:
    /* Adds `n` copies of `x`: in place when they fit, otherwise after growing. */
    void append(unsigned n, const Elem &x)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000d6450(this, size + n - capacity);
        } else {
            construct_at_end(n, x, Tag());
            return;
        }
        FUN_000d61fc(this, n, x);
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

extern "C" void FUN_000d565c(Vec *self, unsigned n, const Elem &x)
{
    self->append(n, x);
}
