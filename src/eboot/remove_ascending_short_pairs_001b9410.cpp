/* HSTMATCH module=EBOOT.BIN start=0x001b9410 end=0x001b9470 symbol=FUN_001b9410 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ShortPair_001b9410 {
    short lo;
    short hi;
};

struct ShortPairLess_001b9410 {
    bool operator()(const ShortPair_001b9410 *item) const
    {
        return item->lo < item->hi;
    }
};

extern "C" ShortPair_001b9410 **FUN_001b9720(
    ShortPair_001b9410 **first, ShortPair_001b9410 **last,
    ShortPair_001b9410 **out, ShortPairLess_001b9410 predicate);

extern "C" ShortPair_001b9410 **FUN_001b9410(
    ShortPair_001b9410 **first, ShortPair_001b9410 **last,
    ShortPairLess_001b9410 predicate)
{
    ShortPair_001b9410 **out = first;
    while (out != last && !predicate(*out))
        ++out;
    return out == last ? out : FUN_001b9720(out + 1, last, out, predicate);
}
