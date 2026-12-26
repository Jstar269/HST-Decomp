/* HSTMATCH module=hstp_trans_main.prx start=0x0013936c end=0x00139554 symbol=FUN_0013936c lang=c99 */
/* Reconstruction by an AI agent: port of mode_init_0012de6c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/stage_obj.h"

extern int DAT_003e48b4;  /* table of entry pointers */
extern int DAT_003f344c;
extern char DAT_002cc260[];
extern const char DAT_00381f60[];
extern const char DAT_00381f8c[];
extern const char DAT_00381f9c[];

typedef struct TargetObj {
  char pad00[100];
  char f64;
} TargetObj;

extern void FUN_00139554(const char *, ...);
extern TargetObj *FUN_001dbc70(int);
extern void FUN_0028d130(TargetObj *, int, int);
extern void FUN_00055b64(void *, const char *);
extern void FUN_00049380(void *, float, int, int);
extern void FUN_00059ac0(void *, int, int);
extern void FUN_00059ba8(float, void *, int);
extern void FUN_00059c1c(float, void *, int);
extern void FUN_0005ff00(void *, float);
extern void FUN_00059d68(void *, int);
extern void FUN_00139d0c(void *, void *);
extern void FUN_00139df0(void *, void *, void *);

/* Entry record reached through the pointer at +0xf8 (only the fields touched here). */
typedef struct Ent {
  char pad[0xc0];
  char unkc0;           /* 0xc0 */
  float unkc4;          /* 0xc4 */
  int pad2[2];
  float unkd0;          /* 0xd0 */
} Ent;

/* Set the mode; for the entry modes prepare the entry chosen by idx, for FORWARD pass idx and arg on to the global object. */
void FUN_0013936c(StageObj *self, int mode, int idx, int arg)
{
  Ent *e;
  TargetObj *v;
  void ***t;
  self->mode = mode;
  switch (mode) {
  case STAGE_MODE_ENTRY_A:
  case STAGE_MODE_ENTRY_B:
    t = (void ***)DAT_003e48b4;
    self->entry = t[idx + STAGE_ENTRY_TABLE_BASE];
    if (!self->entry) {
      FUN_00139554(DAT_00381f60, DAT_00381f8c, DAT_00381f9c, 88);
      for (;;) {}
    }
    FUN_00055b64(*self->entry, DAT_002cc260);
    FUN_00049380(self->entry, 65534.0f, 0, 1);
    e = (Ent *)*self->entry;
    FUN_00059ac0(e, 0, -1);
    e->unkc0 = 0;
    e = (Ent *)*self->entry;
    FUN_00059ba8(1.0f, e, -1);
    e->unkc4 = 1.0f;
    e = (Ent *)*self->entry;
    FUN_00059c1c(0.0f, e, -1);
    FUN_0005ff00(e, 0.0f);
    e = (Ent *)*self->entry;
    FUN_00059d68(e, -1);
    e->unkd0 = e->unkc4;
    self->unk240 = 0;
    FUN_00139d0c(self, self->data100);
    FUN_00139df0(self, self->data150, self->entry);
    break;
  case STAGE_MODE_FORWARD:
    v = FUN_001dbc70(DAT_003f344c);
    if (v != 0) {
      v = FUN_001dbc70(DAT_003f344c);
      FUN_0028d130(v, idx, arg);
    }
    break;
  }
  if (mode != STAGE_MODE_FORWARD) {
    v = FUN_001dbc70(DAT_003f344c);
    if (v != 0) {
      v = FUN_001dbc70(DAT_003f344c);
      v->f64 = 0;
    }
  }
}
