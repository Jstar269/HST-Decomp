/* HSTMATCH module=hstp_trans_main.prx start=0x0008e818 end=0x0008e830 symbol=FUN_0008e818 lang=c99 */
/* Clone of src/eboot/copy_u64_0008d0cc.c (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct Pair_0008e818 {
    unsigned long long v;
};

struct Pair_0008e818 *FUN_0008e818(struct Pair_0008e818 *dst, const struct Pair_0008e818 *src)
{
    dst->v = src->v;
    return dst;
}
