/* HSTMATCH module=EBOOT.BIN start=0x0005c854 end=0x0005c900 symbol=FUN_0005c854 lang=c++ */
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
static inline unsigned int MaxU(unsigned int a, unsigned int b) { return a < b ? b : a; }
struct PlaneSlot {
    Vec4 negated;
    Vec4 tail;
};
struct PlaneSet {
    char pad00[0x10];
    unsigned int count;
    char pad14[0x7c];
    PlaneSlot slots[1];
    void SetNegated(unsigned int i, const Vec4 *v)
    {
        count = MaxU(i + 1, count);
        slots[i].negated = -*v;
    }
    void SetTail(unsigned int i, const Vec4 &v)
    {
        count = MaxU(i + 1, count);
        slots[i].tail = v;
    }
};
extern "C" void FUN_0005c854(PlaneSet *self, unsigned int idx, const Vec4 *a, const Vec4 *b)
{
    self->SetNegated(idx, a);
    self->SetTail(idx, *b);
}
// NEAR (hstmatch 36/43 words; retail 43). Same dead 16-byte stack temp as 0x5c7a4 (frame, four swc1 of the negated
// values between the two count updates); also retail keeps dst in v1 via `sll a1,a1,5; addu v1,a1,a0` and schedules the
// second MaxU update as the beqz/b form around the temp stores. First half (count, negate chain, four dest stores) equals
// retail except those. Setters take `const Vec4 *` and negate inside the inline (this moves the loads after the count
// update as retail does; passing -*a as an argument hoists them, 38/43).
// near miss from lane hst-camera-near (unreviewed)
