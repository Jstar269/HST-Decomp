/* HSTMATCH module=hstp_trans_main.prx start=0x0010d74c end=0x0010d97c symbol=FUN_0010d74c lang=c++ */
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
struct E_0010d74c {};
template <class T> inline const T &Max_0010d74c(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap_0010d74c(T &a, T &b) { T t = a; a = b; b = t; }
inline int Distance_0010d74c(int *const &a, int *const &b) { return b - a; }
inline void FillN_0010d74c(int *p, int n, const int &x, E_0010d74c) { for (; n != 0; --n) *p++ = x; }
inline void Move_0010d74c(int *dst, int *src, unsigned bytes, E_0010d74c) { FUN_00011090(dst, src, bytes); FUN_000114c0(src, 0, bytes); }
struct Vec_0010d74c { int *data; int size; unsigned capacity; };
inline void Clear_0010d74c(Vec_0010d74c *v, E_0010d74c) { v->size = 0; }
class D_0010f378 {
public:
    int *data;
    int size;
    unsigned capacity;
    unsigned *alloc;
    int start;
    D_0010f378(unsigned *a) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    ~D_0010f378();
};
extern "C" void FUN_0010f744(D_0010f378 *buf, unsigned n, E_0010d74c f);
inline void Reserve2_0010d74c(D_0010f378 *b, unsigned n, E_0010d74c f) { FUN_0010f744(b, n, f); }
inline void Reserve_0010d74c(D_0010f378 *b, unsigned n) { Reserve2_0010d74c(b, n, E_0010d74c()); }
static inline unsigned Grow_0010d74c(Vec_0010d74c *v, unsigned need)
{
    unsigned cap = v->capacity;
    if (0x3fffffff - cap < need)
        FUN_000043b4();
    if (cap < 0x15555555)
        return cap + Max_0010d74c((cap + 1) * 3 / 5, need);
    if (cap < 0x2aaaaaaa)
        return cap + Max_0010d74c((cap + 1) / 2, need);
    return 0x3fffffff;
}
extern "C" void FUN_0010d74c(Vec_0010d74c *v, int n, const int *value)
{
    D_0010f378 buf(&v->capacity);
    unsigned need = v->size + n - v->capacity;
    Reserve_0010d74c(&buf, Grow_0010d74c(v, need));
    buf.start = v->size;
    FillN_0010d74c(buf.data + buf.start + buf.size, n, *value, E_0010d74c());
    buf.size += n;
    int *old = v->data;
    int count = Distance_0010d74c(old, old + v->size);
    buf.start -= count;
    Move_0010d74c(buf.data + buf.start, old, count * 4, E_0010d74c());
    buf.size += count;
    Clear_0010d74c(v, E_0010d74c());
    Swap_0010d74c(v->capacity, buf.capacity);
    Swap_0010d74c(v->data, buf.data);
    Swap_0010d74c(v->size, buf.size);
}
