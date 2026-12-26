/* HSTMATCH module=EBOOT.BIN start=0x000b5088 end=0x000b524c symbol=FUN_000b5088 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
#pragma inline_depth(8)
extern "C" {
void FUN_000043b4(void);
}
struct E_000b5088 {};
struct T_000b5088 { int w[20]; };
template <class T> inline const T &Max_000b5088(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline void Swap_000b5088(T &a, T &b) { T t = a; a = b; b = t; }
struct Vec_000b5088 { T_000b5088 *data; int size; unsigned capacity; };
class D_000b5480 {
public:
    T_000b5088 *data;
    int size;
    unsigned capacity;
    unsigned *alloc;
    int start;
    D_000b5480(unsigned *a, E_000b5088) : data(0), size(0), capacity(0), alloc(a), start(0) {}
    ~D_000b5480();
};
extern "C" void FUN_000b6390(D_000b5480 *buf, unsigned n, E_000b5088 f);
extern "C" void FUN_000b52f4(D_000b5480 *buf, int n, const T_000b5088 *x, E_000b5088 f);
extern "C" void FUN_000b524c(D_000b5480 *buf, T_000b5088 *first, T_000b5088 *last, E_000b5088 f);
inline void Reserve2_000b5088(D_000b5480 *b, unsigned n, E_000b5088 f) { FUN_000b6390(b, n, f); }
inline void Reserve_000b5088(D_000b5480 *b, unsigned n) { Reserve2_000b5088(b, n, E_000b5088()); }
inline void FillW2_000b5088(D_000b5480 *b, int n, const T_000b5088 *x) { FUN_000b52f4(b, n, x, E_000b5088()); }
inline void FillW_000b5088(D_000b5480 *b, int n, const T_000b5088 *x) { FillW2_000b5088(b, n, x); }
inline void MoveW2_000b5088(D_000b5480 *b, T_000b5088 *first, T_000b5088 *last) { FUN_000b524c(b, first, last, E_000b5088()); }
inline void MoveW_000b5088(D_000b5480 *b, T_000b5088 *first, T_000b5088 *last) { MoveW2_000b5088(b, first, last); }
static inline unsigned Grow_000b5088(Vec_000b5088 *v, unsigned need)
{
    unsigned cap = v->capacity;
    if (0x3333333 - cap < need)
        FUN_000043b4();
    if (cap < 0x1111111)
        return cap + Max_000b5088((cap + 1) * 3 / 5, need);
    if (cap < 0x2222222)
        return cap + Max_000b5088((cap + 1) / 2, need);
    return 0x3333333;
}
extern "C" void FUN_000b5088(Vec_000b5088 *v, int n, const T_000b5088 *value)
{
    D_000b5480 buf(&v->capacity, E_000b5088());
    unsigned need = v->size + n - v->capacity;
    Reserve_000b5088(&buf, Grow_000b5088(v, need));
    buf.start = v->size;
    FillW_000b5088(&buf, n, value);
    MoveW_000b5088(&buf, v->data, v->data + v->size);
    Swap_000b5088(v->capacity, buf.capacity);
    Swap_000b5088(v->data, buf.data);
    Swap_000b5088(v->size, buf.size);
}
