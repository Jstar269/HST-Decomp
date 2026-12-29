/* HSTMATCH module=hstp_trans_main.prx start=0x000006e8 end=0x00000788 symbol=FUN_000006e8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed the header in front of the array; exact match verified; names and types await human review. */
typedef unsigned int size_t;
typedef void (*Destructor)(void *, int);

/* What operator new[] puts in front of an array whose elements have a destructor. */
typedef struct ArrayHeader {
  size_t elem_size;
  size_t count;
  Destructor dtor;
  int unkc;
} ArrayHeader;

extern void FUN_000009e4(void *);

/* Destroys the elements from the last to the first and frees the array. */
void FUN_000006e8(void *block, void *destroy)
{
  if (block != 0) {
    if (destroy != 0) {
      Destructor dtor = ((ArrayHeader *)block)[-1].dtor;
      size_t elem_size = ((ArrayHeader *)block)[-1].elem_size;
      size_t count = ((ArrayHeader *)block)[-1].count;
      size_t i = 0;
      char *elem = (char *)block + elem_size * count;
      for (; i < count; i++) {
        elem -= elem_size;
        dtor(elem, -1);
      }
    }
    FUN_000009e4((ArrayHeader *)block - 1);
  }
}
