/* HSTMATCH module=hstp_trans_main.prx start=0x002779a0 end=0x00277a18 symbol=FUN_002779a0 lang=c99 */
/* Clone of src/eboot/update_vector_00266a24.c (hstclone.py tag u5cr4s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: modeled the helper output as a four-word vector and typed object float fields; exact match verified; names and types await human review. */
typedef unsigned char undefined;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef unsigned char uchar;
typedef unsigned char bool;
typedef unsigned long long undefined8;
typedef int code();
#define true 1
#define false 0
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef float undefined4;

extern float FUN_0000c6f4(float param_1,float param_2);
struct Vector4 {
  float value[3];
  int tail;
};
extern void FUN_00022540(struct Vector4 *out, const float *in);

void FUN_002779a0(int param_1,undefined1 (*param_2) [12],int param_3)
{
  float *object = (float *)param_1;
  struct Vector4 local;
  float result;
  
  object[90] = object[89];
  FUN_00022540(&local,(const float *)param_2);
  local.tail = 0;
  result = FUN_0000c6f4(local.value[0],local.value[2]);
  object[89] = result;
  if (param_3 == 0) {
    *(undefined4 *)(param_1 + 0x150) = *(undefined4 *)(param_1 + 0x130);
    *(undefined4 *)(param_1 + 0x154) = *(undefined4 *)(param_1 + 0x134);
    *(undefined4 *)(param_1 + 0x158) = *(undefined4 *)(param_1 + 0x138);
    *(undefined4 *)(param_1 + 0x15c) = *(undefined4 *)(param_1 + 0x13c);
    *(undefined1 *)(param_1 + 0x160) = 0;
  }
  return;
}
