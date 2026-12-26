/* HSTMATCH module=hstp_trans_main.prx start=0x0016c8d0 end=0x0016cb00 symbol=FUN_0016c8d0 lang=c++ */
/* Clone of src/eboot/vec_append_000b49ec.cpp (hstclone.py tag c24): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Container append of n copies of *value through a local split buffer: grow, reserve, fill, move the old
   elements in front, clear the old storage, swap buffers; the buffer's destructor (0xb6320) frees the old
   block. Names provisional. */
extern "C" {
void FUN_000043b4(void);
void *FUN_00011090(void *dst, const void *src, unsigned n);
void *FUN_000114c0(void *p, int c, unsigned n);
}
/* Empty tag type (an int2type-style dispatch tag). Each by-value tag temporary reserves a phantom
   4-byte frame slot; the four tags (reserve, fill, move, clear) produce the retail 96-byte frame. */
struct E_0016c8d0 {};
template <class T> inline const T &Max_0016c8d0(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap_0016c8d0(T &a, T &b) { T t = a; a = b; b = t; }
inline int Distance_0016c8d0(int *const &a, int *const &b) { return b - a; }
inline void FillN_0016c8d0(int *p, int n, const int &x, E_0016c8d0) { for (; n != 0; --n) *p++ = x; }
inline void Move_0016c8d0(int *dst, int *src, unsigned bytes, E_0016c8d0) { FUN_00011090(dst, src, bytes); FUN_000114c0(src, 0, bytes); }
struct Vec_0016c8d0 { int *data; int size; unsigned capacity; };
inline void Clear_0016c8d0(Vec_0016c8d0 *v, E_0016c8d0) { v->size = 0; }
class D_0016cc10 {
public:
    int *data;
    int size;
    unsigned capacity;
    unsigned *alloc;
    int start;
    D_0016cc10(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    ~D_0016cc10();
};
extern "C" void FUN_0016cc80(D_0016cc10 *buf, unsigned n, E_0016c8d0 f);
inline void Reserve2_0016c8d0(D_0016cc10 *b, unsigned n, E_0016c8d0 f) { FUN_0016cc80(b, n, f); }
inline void Reserve_0016c8d0(D_0016cc10 *b, unsigned n) { Reserve2_0016c8d0(b, n, E_0016c8d0()); }
static inline unsigned Grow_0016c8d0(Vec_0016c8d0 *v, unsigned need)
{
    unsigned cap = v->capacity;
    if (0x3fffffff - cap < need)
        FUN_000043b4();
    if (cap < 0x15555555)
        return cap + Max_0016c8d0((cap + 1) * 3 / 5, need);
    if (cap < 0x2aaaaaaa)
        return cap + Max_0016c8d0((cap + 1) / 2, need);
    return 0x3fffffff;
}
extern "C" void FUN_0016c8d0(Vec_0016c8d0 *v, int n, const int *value)
{
    D_0016cc10 buf(&v->capacity);
    unsigned need = v->size + n - v->capacity;
    Reserve_0016c8d0(&buf, Grow_0016c8d0(v, need));
    buf.start = v->size;
    FillN_0016c8d0(buf.data + buf.start + buf.size, n, *value, E_0016c8d0());
    buf.size += n;
    int *old = v->data;
    int count = Distance_0016c8d0(old, old + v->size);
    buf.start -= count;
    Move_0016c8d0(buf.data + buf.start, old, count * 4, E_0016c8d0());
    buf.size += count;
    Clear_0016c8d0(v, E_0016c8d0());
    Swap_0016c8d0(v->capacity, buf.capacity);
    Swap_0016c8d0(v->data, buf.data);
    Swap_0016c8d0(v->size, buf.size);
}
