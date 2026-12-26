/* HSTMATCH module=EBOOT.BIN start=0x0008d0cc end=0x0008d0e4 symbol=FUN_0008d0cc lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Pair_0008d0cc {
    unsigned long long v;
};

struct Pair_0008d0cc *FUN_0008d0cc(struct Pair_0008d0cc *dst, const struct Pair_0008d0cc *src)
{
    dst->v = src->v;
    return dst;
}
