/* HSTMATCH module=hstp_trans_main.prx start=0x00159924 end=0x00159b00 symbol=FUN_00159924 lang=c99 rodata=0x002d1de0 */
/* Reconstruction by an AI agent: port of FUN_0014dc3c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/script_node.h"

extern int DAT_003e9634[];
extern float DAT_003e96b4[];
extern const char DAT_003834cc[];
extern const char DAT_0038350c[];
extern const char DAT_00383570[];
extern const char DAT_003835a0[];
extern const char DAT_003835d0[];
extern void FUN_00157280(const char *, ...);
extern int * FUN_00239eb4(int);
extern float * FUN_00239f3c(int);
extern int * FUN_00239f98(int);
extern float * FUN_00239ff8(int);

/* Reads the variable named by the command as an int (floats are truncated). */
static inline int *LocalInt(ScriptVars *vars, int i) { return &vars->ints[i]; }
static inline float *LocalFloat(ScriptVars *vars, int i) { return &vars->floats[i]; }

int FUN_00159924(VarCmd *cmd, ScriptVars *vars)
{
  int result;

  result = 0;
  switch (cmd->type) {
  case VAR_KIND_INT_A:
    result = *FUN_00239eb4(cmd->index);
    break;
  case VAR_KIND_FLOAT_A:
    result = (int)*FUN_00239f3c(cmd->index);
    break;
  case VAR_KIND_INT_B:
    result = *FUN_00239f98(cmd->index);
    break;
  case VAR_KIND_FLOAT_B:
    result = (int)*FUN_00239ff8(cmd->index);
    break;
  case VAR_KIND_LOCAL_INT:
    if (!(0 <= cmd->index && (unsigned int)cmd->index < SCRIPT_VAR_COUNT)) {
      FUN_00157280(DAT_003834cc, DAT_00383570, DAT_0038350c, 362);
      for (;;) {
      }
    }
    result = *LocalInt(vars, cmd->index);
    break;
  case VAR_KIND_LOCAL_FLOAT:
    if (!(0 <= cmd->index && (unsigned int)cmd->index < SCRIPT_VAR_COUNT)) {
      FUN_00157280(DAT_003834cc, DAT_003835a0, DAT_0038350c, 368);
      for (;;) {
      }
    }
    result = (int)*LocalFloat(vars, cmd->index);
    break;
  case VAR_KIND_GLOBAL_INT:
    if (!(0 <= cmd->index && cmd->index < 32)) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375);
      for (;;) {
      }
    }
    result = DAT_003e9634[cmd->index];
    break;
  case VAR_KIND_GLOBAL_FLOAT:
    if (!(0 <= cmd->index && cmd->index < 32)) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 382);
      for (;;) {
      }
    }
    result = (int)DAT_003e96b4[cmd->index];
    break;
  }
  return result;
}
