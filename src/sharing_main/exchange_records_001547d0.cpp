/* HSTMATCH module=hstp_trans_main.prx start=0x001547d0 end=0x001548b8 symbol=FUN_001547d0 lang=c++ */
/* Clone of src/eboot/exchange_records_00148ee8.cpp (hstclone.py tag u2r1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0) corrected by an AI agent: passed empty tag objects by value to both calls and retained address-named callees; exact match verified; names and types await human review. */

struct EmptyTag {};
extern "C" void FUN_001548b8(int *, int, int, EmptyTag);
extern "C" void FUN_00154960(int *, int, int, EmptyTag);

extern "C" int FUN_001547d0(int *param_1,int *param_2,int param_3)
{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_1;
  FUN_00154960(param_2,param_3,iVar2 + param_1[1] * 0x28,EmptyTag());
  FUN_001548b8(param_2,*param_1,param_3,EmptyTag());
  iVar1 = param_1[2];
  param_1[2] = param_2[2];
  param_2[2] = iVar1;
  iVar1 = *param_1;
  *param_1 = *param_2;
  *param_2 = iVar1;
  iVar1 = param_1[1];
  param_1[1] = param_2[1];
  param_2[1] = iVar1;
  return *param_1 + ((param_3 - iVar2) / 0x28) * 0x28;
}
