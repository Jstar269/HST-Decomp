/* HSTMATCH module=EBOOT.BIN start=0x0005c7a4 end=0x0005c810 symbol=FUN_0005c7a4 lang=c++ */
struct Vec4 {
    float x, y, z, w;
};
static inline Vec4 operator-(const Vec4 &v)
{
    Vec4 r;
    r.w = -v.w;
    r.z = -v.z;
    r.y = -v.y;
    r.x = -v.x;
    return r;
}
struct PlaneSlot {
    Vec4 negated;
    Vec4 other;
};
struct PlaneSet {
    char pad00[0x10];
    unsigned int count;
    char pad14[0x7c];
    PlaneSlot slots[1];
};
static inline unsigned int MaxU(unsigned int a, unsigned int b) { return a < b ? b : a; }

extern "C" void FUN_0005c7a4(PlaneSet *self, unsigned int idx, const Vec4 *plane)
{
    unsigned int n = idx + 1;
    self->count = MaxU(n, self->count);
    self->slots[idx].negated = -*plane;
}
// NEAR (hstmatch 21/27 words: 6 words missing, all of them the 16-byte frame (addiu sp x2) and four dead swc1 of the
// negated vector to 0..12(sp)). Everything else equals retail: the MaxU count update (`count = MaxU(idx + 1, count)`,
// lw/sltu/beqzl/move/sw), the w,z,y,x load and negate chain, the dest stores.
// Retail keeps one 16-byte stack object that receives the four NEGATED values (stores y,z,x,w) and is never reloaded;
// the dest copy reads registers. Not produced (~38 compiles): operator- returning by value (plain, ctor, user copy ctor,
// user operator=, aligned(16), ~Vec4(){}), named local copy + struct assign (reloads, 40 words), in-place negate of a
// local copy (stack holds the UNnegated copy), NegateInto(&t) with a local, const& / by-value / reference-returning inline
// setter taking -*plane (by value gives a frame and reloads, 39 words), const Vec4& local bound to the temp, Vec4 t[1].
// Same temp appears in 0x5c854 (see wip/neg_pair_0005c854.cpp).
// near miss from lane hst-camera-near (unreviewed)
