/* HSTMATCH module=EBOOT.BIN start=0x0005c7a4 end=0x0005c810 symbol=FUN_0005c7a4 lang=c++ */
struct Quad0005c7a4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct Item0005c7a4 {
    char unk_00[0x10];
    Quad0005c7a4 quad;
    char unk_20[0x10];
};
struct Obj0005c7a4 {
    char unk_00[0x10];
    unsigned int count;
    char unk_14[0x6c];
    Item0005c7a4 items[1];
};
static inline Quad0005c7a4 negate0005c7a4(const Quad0005c7a4 &q)
{
    Quad0005c7a4 r;
    r.w = -q.w;
    r.z = -q.z;
    r.y = -q.y;
    r.x = -q.x;
    return r;
}

extern "C" void FUN_0005c7a4(Obj0005c7a4 *self, unsigned int idx, const Quad0005c7a4 *src)
{
    unsigned int c = self->count;
    if (c <= idx + 1U) {
        c = idx + 1U;
    }
    self->count = c;
    self->items[idx].quad = negate0005c7a4(*src);
}
// near miss from lane pilot-hst8-haiku (unreviewed)
