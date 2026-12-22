/* HSTMATCH module=EBOOT.BIN start=0x0022a744 end=0x0022a930 symbol=FUN_0022a744 lang=c++ */
/* MATCH-PENDING: state block and vector types duplicate existing declarations and require a shared owner. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
};
struct Entry {
    int f0;
    int f4;
    short f8;
    short fa;
    short fc;
    char fe;
    char ff;
    Vec4 a, b;
    Entry();
};

struct Obj {
    Entry entries[48];
    char pad[0x10]; // 2304 to 2320
    int t0;         // 2320
    int t1;         // 2324
    int t2;         // 2328
    int t3;         // 2332
    int t4;         // 2336
    int t5;         // 2340
    int t6;         // 2344
    int t7;         // 2348
    int t8;         // 2352
    int t9;         // 2356
    int t10;        // 2360
    char b0;        // 2364
    char b1;        // 2365
    char b2;        // 2366
    char b3;        // 2367
    char b4;        // 2368
    int arr3[256];
    int arr4[256];
    int arr5[64];
} __attribute__((aligned(16)));

extern "C" {
    extern Vec4 DAT_002bc440;
    extern Vec4 DAT_002bc430;

    void FUN_000114c0(void *dst, int val, unsigned int size);
}
inline Entry::Entry()
    : f0(-1), f4(-1), f8(-1), fa(-1), fc(0), fe(1), ff(0),
      a(DAT_002bc440), b(DAT_002bc430)
{
}

extern "C" Obj *FUN_0022a744(Obj *self) {
    Entry *cur = self->entries;
    do {
        cur->f0 = -1;
        cur->f4 = -1;
        cur->f8 = -1;
        cur->fa = -1;
        cur->fc = 0;
        cur->fe = 1;
        cur->ff = 0;
        cur->a = DAT_002bc440;
        cur->b = DAT_002bc430;
        cur++;
    } while (cur < self->entries + 48);

    FUN_000114c0(self, 0, 0x1250);

    for (unsigned int i = 0; i < 48; i++) {
        self->entries[i] = Entry();
    }

    self->t0 = -1;
    self->t1 = -1;
    self->t2 = 0;
    self->t3 = -1;
    self->t4 = -1;
    self->t5 = 0;
    self->t6 = -1;
    self->t7 = 0;
    self->t8 = -1;
    self->t9 = 0;
    self->t10 = 0;
    self->b0 = 0;
    self->b1 = 0;
    self->b2 = 0;
    self->b3 = 0;
    self->b4 = 0;

    return self;
}
// near miss from lane ag4 (unreviewed)
// Byte-exact retry: natural Entry temporary assignment and two memberwise
// vector copy constructors replace the volatile scratch array. The pointer
// end expression remains inside the first loop test. The full block layout
// and 16-byte alignment are corroborated by src/eboot/ctor_state_block_0022a4b8.cpp
// and src/eboot/assign_001ca92c.cpp, whose existing Sub/S_001ca92c types
// represent this same block and cannot be edited under lane rules.
// near miss from lane terraflex-20261205 (unreviewed)
