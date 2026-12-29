/* HSTMATCH module=hstp_trans_main.prx start=0x0009ddbc end=0x0009dea8 symbol=FUN_0009ddbc lang=c99 */
/* Clone of src/eboot/compose_vector_rows_0009b96c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v10) corrected by an AI agent: typed the four output temporaries and matrix row copies as Float4; readability pass; exact match verified; names and types await human review. */
#include "hst/rig_obj.h"

typedef struct { Float4 row[4]; } Matrix4;
extern void FUN_00022478(Float4 *out,Float4 *a,Float4 *b);
extern void FUN_00095358(void *model,Matrix4 *matrix);

/* Multiplies each of the four rows by the scale vector and hands the resulting matrix to the model. */
void FUN_0009ddbc(RigObj *obj)
{
  Matrix4 result;
  Float4 temp0;
  Float4 temp1;
  Float4 temp2;
  Float4 temp3;
  FUN_00022478(&temp0,&obj->rows[0],&obj->scale);
  result.row[0] = temp0;
  FUN_00022478(&temp1,&obj->rows[1],&obj->scale);
  result.row[1] = temp1;
  FUN_00022478(&temp2,&obj->rows[2],&obj->scale);
  result.row[2] = temp2;
  FUN_00022478(&temp3,&obj->rows[3],&obj->scale);
  result.row[3] = temp3;
  FUN_00095358(obj->model,&result);
}
