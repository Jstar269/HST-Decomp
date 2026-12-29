/* HSTMATCH module=hstp_trans_main.prx start=0x00094c5c end=0x00094cb0 symbol=FUN_00094c5c lang=c99 */
/* Clone of src/eboot/cleanup_00092dc8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: test the first field directly before loading the second; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/char_model.h"

extern int FUN_000569f4();
extern void FUN_00057fa0();

/* Releases the loaded body type: item 2, the mesh object, and the body-type id. */
void FUN_00094c5c(CharModel *self)
{
  struct ModelMesh *mesh;

  if (self->item[2] != 0) {
    FUN_00057fa0(self->item[2]);
  }
  mesh = self->mesh;
  if (mesh != 0) {
    FUN_000569f4(mesh,1);
    self->mesh = 0;
  }
  self->body_type = CHAR_INDEX_NONE;
}
