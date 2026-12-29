/* HSTMATCH module=EBOOT.BIN start=0x001b9720 end=0x001b9760 symbol=FUN_001b9720 lang=c99 */
/* Clone of src/sharing_main/filter_short_pairs_001c740c.c (hstclone.py tag u4r2e), from Ghidra pseudocode (hstgen.py tag sh2), corrected by an AI agent (Codex, gpt-6.3-astra): copied pointers to signed short pairs using a direct greater-or-equal test; exact match verified; names and types await human review. */
typedef struct ShortPair {
  short first;
  short second;
} ShortPair;

ShortPair **FUN_001b9720(ShortPair **first, ShortPair **last, ShortPair **out)
{
  if (first != last) {
    do {
      ShortPair *item = *first;
      if (item->first >= item->second) {
        *out++ = item;
      }
      ++first;
    } while (first != last);
  }
  return out;
}
