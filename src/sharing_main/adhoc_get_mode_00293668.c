/* HSTMATCH module=hstp_trans_main.prx start=0x00293668 end=0x00293700 symbol=FUN_00293668 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (debug twin of EBOOT 0x002821a0); exact match verified; names and types await human review. */

extern char DAT_003a7734;
extern char DAT_003a7774;
extern char DAT_003a7804;
extern char DAT_003a7890;
extern void FUN_002918a8(const char *, ...);

typedef struct AdhocModeObj {
  char pad00[0x5c];
  int active; /* +0x5c */
  char pad60[0x80 - 0x60];
  int mode; /* +0x80 */
} AdhocModeObj;

int FUN_00293668(AdhocModeObj *self)
{
  if (self->active == 0) {
    return 2;
  }
  switch (self->mode) {
  case 3:
  case 2:
    return 2;
  case 1:
    return 3;
  case 0:
    return 4;
  default:
    FUN_002918a8(&DAT_003a7890, self->mode);
    FUN_002918a8(&DAT_003a7734, &DAT_003a7804, &DAT_003a7774, 685);
    for (;;) {
    }
  }
}
