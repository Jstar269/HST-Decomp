/* HSTMATCH module=hstp_trans_main.prx start=0x00044f4c end=0x00044fa4 symbol=FUN_00044f4c lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag u1gs); corrected by an AI agent (Claude Code, claude-opus-5-6): typed the option argument and the size word in front of a block; the unused first parameter is part of the callback type; exact match verified; names and types await human review. */
/* Size word that the heap keeps in front of a block. */
typedef struct {
  int size;
} BlockHeader;

/* Option argument of the heap's allocation call. */
typedef struct {
  unsigned size;
  unsigned align;
} HeapOption;

extern int DAT_003b927c; /* the heap */
extern int DAT_003b9280; /* bytes in use */
extern BlockHeader *FUN_000e3880(int heap, unsigned size, HeapOption *option);

/* Allocation callback: takes a block of whole words from the heap and counts its size. */
void * FUN_00044f4c(void *user, int size)
{
  HeapOption option;
  BlockHeader *block;

  option.size = sizeof(option);
  option.align = 4;
  block = FUN_000e3880(DAT_003b927c, (size + 3U) & ~3U, &option);
  DAT_003b9280 += block[-1].size;
  return block;
}
