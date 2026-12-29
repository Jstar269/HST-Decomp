/* HSTMATCH module=EBOOT.BIN start=0x0026f998 end=0x0026fcec symbol=FUN_0026f998 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent, starting from lane sn3's near-miss wip: the tail calls of the fifth loop pass the shared constant 3 as fourth argument too (Ghidra dropped it), which colours the element and kind registers like retail; prototypes added; readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loops over typed vectors; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/save_file.h"

#pragma opt_strength_reduction off

/* 0x30-byte element of the five lists. */
typedef struct Elem {
  u8 active;                  /* 0x00 */
  char unk1;
  u8 unk2;                    /* 0x02 must be 0 for the element to be handled */
  char unk3;
  u8 unk4;                    /* 0x04 must be non-zero for the element to be handled */
  char pad5[3];
  int id;                     /* 0x08 passed to the handler */
  char padc[0xc];
  int kind;                   /* 0x18 selects the handler argument in the last list */
  char pad1c[0x14];
} Elem;

typedef struct ElemVec {
  Elem *data;
  unsigned size;
} ElemVec;

typedef struct Lists {
  char pad00[0x90];
  ElemVec vec90;              /* 0x90 */
  char pad98[0x10];
  ElemVec veca8;              /* 0xa8 */
  char padb0[4];
  ElemVec vecb4;              /* 0xb4 */
  char padbc[4];
  ElemVec vecc0;              /* 0xc0 */
  char padc8[4];
  ElemVec veccc;              /* 0xcc */
} Lists;

typedef struct Settings {
  char pad0000[0x1024];
  u8 unk1024;                 /* 0x1024 */
} Settings;

extern SaveFile *DAT_003415a8;
extern Settings *DAT_00341ccc;
extern void FUN_001bf884(int *table, int id, int);
extern void FUN_001bf980(int *table, int id, int);
extern void FUN_001bf948(int *table, int id, int);
extern void FUN_001bf9b8(int *table, int id, int);
extern void FUN_001bfdd0(Settings *, int group, int id, int);

/* Walks the five lists and hands every element that is to be handled to its list's handler. */
void FUN_0026f998(Lists *self)
{
  unsigned i;
  Elem *e;

  for (i = 0; i < self->vec90.size; i++) {
    e = &self->vec90.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001bf884(DAT_003415a8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->veca8.size; i++) {
    e = &self->veca8.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001bf980(DAT_003415a8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->vecb4.size; i++) {
    e = &self->vecb4.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001bf948(DAT_003415a8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->vecc0.size; i++) {
    e = &self->vecc0.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001bf9b8(DAT_003415a8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->veccc.size; i++) {
    e = &self->veccc.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      if (e->kind == 0) {
        FUN_001bfdd0(DAT_00341ccc, 7, e->id, 3);
      } else if (e->kind == 1) {
        FUN_001bfdd0(DAT_00341ccc, 8, e->id, 3);
      } else if (e->kind == 2) {
        FUN_001bfdd0(DAT_00341ccc, 9, e->id, 3);
      } else if (e->kind == 3) {
        FUN_001bfdd0(DAT_00341ccc, 10, e->id, 3);
      } else if (e->kind == 4) {
        FUN_001bfdd0(DAT_00341ccc, 11, e->id, 3);
      } else if (e->kind == 5) {
        DAT_00341ccc->unk1024 = 3;
      } else if (e->kind == 7) {
        FUN_001bfdd0(DAT_00341ccc, 5, e->id, 3);
      } else if (e->kind == 6) {
        FUN_001bfdd0(DAT_00341ccc, 6, e->id, 3);
      }
    }
  }
}
