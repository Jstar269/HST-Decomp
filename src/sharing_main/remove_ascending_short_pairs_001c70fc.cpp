/* HSTMATCH module=hstp_trans_main.prx start=0x001c70fc end=0x001c715c symbol=FUN_001c70fc lang=c++ */
/* Clone of src/eboot/remove_ascending_short_pairs_001b9410.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ShortPair_001c70fc {
    short lo;
    short hi;
};

struct ShortPairLess_001c70fc {
    bool operator()(const ShortPair_001c70fc *item) const
    {
        return item->lo < item->hi;
    }
};

extern "C" ShortPair_001c70fc **FUN_001c740c(
    ShortPair_001c70fc **first, ShortPair_001c70fc **last,
    ShortPair_001c70fc **out, ShortPairLess_001c70fc predicate);

extern "C" ShortPair_001c70fc **FUN_001c70fc(
    ShortPair_001c70fc **first, ShortPair_001c70fc **last,
    ShortPairLess_001c70fc predicate)
{
    ShortPair_001c70fc **out = first;
    while (out != last && !predicate(*out))
        ++out;
    return out == last ? out : FUN_001c740c(out + 1, last, out, predicate);
}
