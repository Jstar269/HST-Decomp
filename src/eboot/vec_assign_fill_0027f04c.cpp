/* HSTMATCH module=EBOOT.BIN start=0x0027f04c end=0x0027f3cc symbol=FUN_0027f04c lang=c++ */
/* Clone of src/sharing_main/vec_assign_fill_002904c0.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15); exact match verified; names and types await human review. */
/* vector<40-byte record>::assign(n, x), the recipe of vec_assign_fill_0024b1b8.cpp: when n exceeds the capacity grow
   and reallocate, then append n copies; otherwise copy-assign min(n, size) records, then destroy the tail or append
   n - size copies. The body is an inline function that takes n by const reference. */
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }
template <class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }

struct Tag {};

class C_0028fb18 {
public:
    virtual ~C_0028fb18();
    short unk04, unk06, unk08, unk0a, unk0c, unk0e, unk10;
    char unk12[10];
    char unk1c[9];
    unsigned char unk25;
    short unk26;
};

struct Vec {
    C_0028fb18 *data_;
    unsigned size_;
    unsigned cap_;
};

extern "C" {
unsigned FUN_0027f814(Vec *v, unsigned n);
void FUN_0027f8f8(Vec *v, unsigned n, unsigned cap);
}

inline void Fill(C_0028fb18 *p, unsigned m, const C_0028fb18 &x, Tag)
{
    for (; m != 0; --m, ++p)
        *p = x;
}

inline void Append(Vec *v, unsigned n, const C_0028fb18 &x, Tag)
{
    C_0028fb18 *p = v->data_ + v->size_;
    for (; n != 0; --n) {
        new (p) C_0028fb18(x);
        ++p;
        ++v->size_;
    }
}

inline void DestroyBack(C_0028fb18 *e, int n, Tag)
{
    for (; n != 0; --n) {
        --e;
        e->~C_0028fb18();
    }
}

inline void Erase(Vec *v, unsigned k, Tag)
{
    C_0028fb18 *e = v->data_ + v->size_;
    v->size_ -= k;
    DestroyBack(e, k, Tag());
}

inline void AssignFill(Vec *v, const unsigned &n, const C_0028fb18 &x)
{
    unsigned c;
    if (v->cap_ < n) {
        c = FUN_0027f814(v, n - v->cap_);
    } else {
        Fill(v->data_, Min(n, v->size_), x, Tag());
        if (v->size_ > n) {
            Erase(v, v->size_ - n, Tag());
            return;
        }
        Append(v, n - v->size_, x, Tag());
        return;
    }
    FUN_0027f8f8(v, n, c);
    Append(v, n, x, Tag());
}

extern "C" void FUN_0027f04c(Vec *v, unsigned n, const C_0028fb18 &x)
{
    AssignFill(v, n, x);
}
