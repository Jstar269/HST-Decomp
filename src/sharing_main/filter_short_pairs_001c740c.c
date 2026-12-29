/* HSTMATCH module=hstp_trans_main.prx start=0x001c740c end=0x001c744c symbol=FUN_001c740c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2), corrected by an AI agent (Codex, gpt-6.3-astra): copied pointers to signed short pairs using a direct greater-or-equal test; exact match verified; names and types await human review. */
typedef struct ShortPair {
  short first;
  short second;
} ShortPair;

ShortPair **FUN_001c740c(ShortPair **first, ShortPair **last, ShortPair **out)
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
