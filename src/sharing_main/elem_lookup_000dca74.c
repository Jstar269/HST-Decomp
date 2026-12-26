/* HSTMATCH module=hstp_trans_main.prx start=0x000dca74 end=0x000dcb28 symbol=FUN_000dca74 lang=c99 */
/* Reconstruction by an AI agent: port of elem_lookup_000d8c24.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

#define GROUP_REMAP_FROM 4 /* group id that is treated as group 3 */
#define GROUP_REMAP_TO 3
#define ELEM_UNUSED (-1)   /* marker in an element's byte at +0x60 */

typedef struct Elem {
  char pad00[0x60];
  signed char state; /* 0x60 */
} Elem;

/* One group of element pointers: three words, the pointer array and its length. */
typedef struct ElemGroup {
  int unk0;        /* 0x0 */
  Elem **items;    /* 0x4 */
  unsigned count;  /* 0x8 */
} ElemGroup;

extern const char DAT_0037d37c[];
extern const char DAT_0037d3c0[];
extern const char DAT_0037d61c[];
extern void FUN_000dbf00(const char *, ...);

/* Look up element [index] of a group; returns 0 for a bad index, a null slot or an unused element. */
void *FUN_000dca74(ElemGroup *table, int group, int index)
{
  Elem *p;

  if (!(0 <= group && group < 6)) {
    FUN_000dbf00(DAT_0037d37c, DAT_0037d61c, DAT_0037d3c0, 421);
    for (;;) {
    }
  }
  if (group == GROUP_REMAP_FROM) {
    group = GROUP_REMAP_TO;
  }
  if (index >= 0) {
    if ((unsigned int)index < table[group].count) {
      p = table[group].items[index];
      if (p != 0) {
        if (p->state != ELEM_UNUSED) {
          return p;
        }
      }
    }
  }
  return 0;
}
