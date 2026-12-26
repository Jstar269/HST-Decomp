/* HSTMATCH module=EBOOT.BIN start=0x0005cbac end=0x0005cbf4 symbol=FUN_0005cbac lang=c99 */
/* Clone of src/sharing_main/float_outputs_0005d938.c (hstclone.py tag u1ae): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: typed the copied components and output pointers as float; exact match verified; names and types await human review. */

void FUN_0005cbac(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5)
{
  if (param_2 != (float *)0x0) {
    *param_2 = *param_1;
  }
  if (param_3 != (float *)0x0) {
    *param_3 = param_1[1];
  }
  if (param_4 != (float *)0x0) {
    *param_4 = param_1[2];
  }
  if (param_5 != (float *)0x0) {
    *param_5 = param_1[3];
  }
}
