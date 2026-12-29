/* HSTMATCH module=EBOOT.BIN start=0x0014dc3c end=0x0014dd38 symbol=FUN_0014dc3c lang=c++ rodata=0x002c1a00 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent (Claude Code, claude-opus-5-6): the local variables are read through the arrays of ScriptVars, in C++; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/script_node.h"

extern "C" {
extern int DAT_003402f4[];
extern float DAT_00340374[];
extern int *FUN_0022a940(int);
extern float *FUN_0022a958(int);
extern int *FUN_0022a970(int);
extern float *FUN_0022a98c(int);
}

/* Reads the variable named by the command as an int (floats are truncated). */
extern "C" int FUN_0014dc3c(VarCmd *cmd, ScriptVars *vars)
{
  int result;

  result = 0;
  switch(cmd->type) {
  case VAR_KIND_INT_A:
    result = *FUN_0022a940(cmd->index);
    break;
  case VAR_KIND_FLOAT_A:
    result = (int)*FUN_0022a958(cmd->index);
    break;
  case VAR_KIND_INT_B:
    result = *FUN_0022a970(cmd->index);
    break;
  case VAR_KIND_FLOAT_B:
    result = (int)*FUN_0022a98c(cmd->index);
    break;
  case VAR_KIND_LOCAL_INT:
    result = LocalInt(vars, cmd->index);
    break;
  case VAR_KIND_LOCAL_FLOAT:
    result = (int)LocalFloat(vars, cmd->index);
    break;
  case VAR_KIND_GLOBAL_INT:
    result = DAT_003402f4[cmd->index];
    break;
  case VAR_KIND_GLOBAL_FLOAT:
    result = (int)DAT_00340374[cmd->index];
  }
  return result;
}
