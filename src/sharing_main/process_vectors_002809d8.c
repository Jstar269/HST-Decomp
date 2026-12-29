/* HSTMATCH module=hstp_trans_main.prx start=0x002809d8 end=0x00280d2c symbol=FUN_002809d8 lang=c99 */
/* Clone of src/eboot/process_vectors_0026f998.c (hstclone.py tag c21rt1s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loops over typed vectors; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent, starting from lane sn3's near-miss wip: the tail calls of the fifth loop pass the shared constant 3 as fourth argument too (Ghidra dropped it), which colours the element and kind registers like retail; prototypes added; exact match verified; names and types await human review. */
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

extern SaveFile *DAT_003ea8e8;
extern Settings *DAT_003eb004;
extern void FUN_001cd610(int *table, int id, int);
extern void FUN_001cd780(int *table, int id, int);
extern void FUN_001cd708(int *table, int id, int);
extern void FUN_001cd7f8(int *table, int id, int);
extern void FUN_001cdd24(Settings *, int group, int id, int);

/* Walks the five lists and hands every element that is to be handled to its list's handler. */
void FUN_002809d8(Lists *self)
{
  unsigned i;
  Elem *e;

  for (i = 0; i < self->vec90.size; i++) {
    e = &self->vec90.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001cd610(DAT_003ea8e8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->veca8.size; i++) {
    e = &self->veca8.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001cd780(DAT_003ea8e8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->vecb4.size; i++) {
    e = &self->vecb4.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001cd708(DAT_003ea8e8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->vecc0.size; i++) {
    e = &self->vecc0.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      FUN_001cd7f8(DAT_003ea8e8->table, e->id, 3);
    }
  }
  for (i = 0; i < self->veccc.size; i++) {
    e = &self->veccc.data[i];
    if (e->active != 0 && e->unk2 == 0 && e->unk4 != 0) {
      if (e->kind == 0) {
        FUN_001cdd24(DAT_003eb004, 7, e->id, 3);
      } else if (e->kind == 1) {
        FUN_001cdd24(DAT_003eb004, 8, e->id, 3);
      } else if (e->kind == 2) {
        FUN_001cdd24(DAT_003eb004, 9, e->id, 3);
      } else if (e->kind == 3) {
        FUN_001cdd24(DAT_003eb004, 10, e->id, 3);
      } else if (e->kind == 4) {
        FUN_001cdd24(DAT_003eb004, 11, e->id, 3);
      } else if (e->kind == 5) {
        DAT_003eb004->unk1024 = 3;
      } else if (e->kind == 7) {
        FUN_001cdd24(DAT_003eb004, 5, e->id, 3);
      } else if (e->kind == 6) {
        FUN_001cdd24(DAT_003eb004, 6, e->id, 3);
      }
    }
  }
}
