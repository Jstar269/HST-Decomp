/* HSTMATCH module=EBOOT.BIN start=0x00044e54 end=0x00044eac symbol=FUN_00044e54 lang=c99 */
/* Clone of src/sharing_main/FUN_00044f4c.c (hstclone.py tag u1ae): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the option argument and the size word in front of a block; the unused first parameter is part of the callback type; exact match verified; names and types await human review. */
/* Size word that the heap keeps in front of a block. */
typedef struct {
  int size;
} BlockHeader;

/* Option argument of the heap's allocation call. */
typedef struct {
  unsigned size;
  unsigned align;
} HeapOption;

extern int DAT_0030ff7c; /* the heap */
extern int DAT_0030ff80; /* bytes in use */
extern BlockHeader *FUN_000df694(int heap, unsigned size, HeapOption *option);

/* Allocation callback: takes a block of whole words from the heap and counts its size. */
void * FUN_00044e54(void *user, int size)
{
  HeapOption option;
  BlockHeader *block;

  option.size = sizeof(option);
  option.align = 4;
  block = FUN_000df694(DAT_0030ff7c, (size + 3U) & ~3U, &option);
  DAT_0030ff80 += block[-1].size;
  return block;
}
