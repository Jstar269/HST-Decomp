/* HSTMATCH module=hstp_trans_main.prx start=0x00100f4c end=0x00100fa4 symbol=FUN_00100f4c lang=c99 */
/* Clone of src/eboot/FUN_000fb810.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: stored and returned the field directly around the constructor call instead of keeping a separate result temporary; readability pass; exact match verified; names and types await human review. */
#include "hst/mode_screen.h"

extern int FUN_00000bcc(unsigned int);
extern int FUN_0020aa34(int, int);
extern void FUN_0001ef34(ModeScreen *, int);

#define SLOT_OBJECT_SIZE 0x58

/* Return slot 0, creating and registering the object on first use. */
int FUN_00100f4c(ModeScreen *self) {
  if (self->slot[0] == 0) {
    int object = FUN_00000bcc(SLOT_OBJECT_SIZE);
    if (object != 0) object = FUN_0020aa34(object, 0);
    self->slot[0] = (void *)object;
    FUN_0001ef34(self, object);
  }
  return (int)self->slot[0];
}
