/* HSTMATCH module=hstp_trans_main.prx start=0x000691e4 end=0x000692a8 symbol=FUN_000691e4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: declared a three-float callback and float output fields to preserve the EABI FPR arguments and callback results; exact match verified; names and types await human review. */

typedef float (*callback_t)(float,float,float);

void FUN_000691e4(float param_1,float *param_2,callback_t param_3)
{
  if (param_1 < 0.5f) {
    param_2[0] = param_3(255.0f,0.0f,param_1 * 2.0f);
    param_2[1] = 0.0f;
    param_2[2] = 0.0f;
    param_2[3] = 128.0f;
  }
  else {
    float value = 2.0f - param_1 * 2.0f;
    float result = param_3(255.0f,0.0f,value);
    param_2[2] = result;
    param_2[1] = result;
    param_2[0] = result;
    param_2[3] = param_3(0.0f,128.0f,value);
  }
}
