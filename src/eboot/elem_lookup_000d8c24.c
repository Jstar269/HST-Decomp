/* HSTMATCH module=EBOOT.BIN start=0x000d8c24 end=0x000d8c98 symbol=FUN_000d8c24 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): index the typed groups instead of adding byte offsets; exact match verified; names and types await human review. */
#define GROUP_REMAP_FROM 4 /* group id that is treated as group 3 */
#define GROUP_REMAP_TO 3
#define ELEM_UNUSED (-1)

typedef struct Elem {
  char pad00[0x60];
  signed char kind;       /* 0x60 ELEM_UNUSED for an unused element */
} Elem;

/* One group of element pointers: three words, the pointer array and its length. */
typedef struct ElemGroup {
  int unk0;               /* 0x0 */
  Elem **items;           /* 0x4 */
  unsigned count;         /* 0x8 */
} ElemGroup;

typedef struct ElemTable {
  ElemGroup groups[6];
} ElemTable;

/* Look up element [index] of a group; returns 0 for a bad index, a null slot or an unused element. */
Elem *FUN_000d8c24(ElemTable *table, int group, int index)
{
  if (group == GROUP_REMAP_FROM)
    group = GROUP_REMAP_TO;
  if (index >= 0 && (unsigned)index < table->groups[group].count) {
    Elem *elem = table->groups[group].items[index];
    if (elem != 0 && elem->kind != ELEM_UNUSED)
      return elem;
  }
  return 0;
}
