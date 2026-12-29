/* HSTMATCH module=hstp_trans_main.prx start=0x00159b00 end=0x00159ccc symbol=FUN_00159b00 lang=c99 rodata=0x002d1e08 */
/* Reconstruction by an AI agent: port of FUN_0014dd38.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003834cc[];
extern const char DAT_003835d0[];
extern const char DAT_0038350c[];
extern void FUN_00157280(const char *, ...);
extern const char DAT_003835a0[];
extern const char DAT_00383570[];
#include "hst/types.h"
#include "hst/script_node.h"

extern int DAT_003e9634[];
extern float DAT_003e96b4[];
extern int * FUN_00239eb4();
extern float * FUN_00239f3c();
extern int * FUN_00239f98();
extern float * FUN_00239ff8();

static inline int *LocalInt(ScriptVars *vars, int i) { return &vars->ints[i]; }
static inline float *LocalFloat(ScriptVars *vars, int i) { return &vars->floats[i]; }

float FUN_00159b00(VarCmd *cmd,ScriptVars *vars)
{
  float result;

  result = 0.0f;
  switch(cmd->type) {
  case VAR_KIND_INT_A:
    result = (float)*FUN_00239eb4(cmd->index);
    break;
  case VAR_KIND_FLOAT_A:
    result = *FUN_00239f3c(cmd->index);
    break;
  case VAR_KIND_INT_B:
    result = (float)*FUN_00239f98(cmd->index);
    break;
  case VAR_KIND_FLOAT_B:
    result = *FUN_00239ff8(cmd->index);
    break;
  case VAR_KIND_LOCAL_INT:
    if (!(cmd->index >= 0 && (unsigned)cmd->index < 64)) { FUN_00157280(DAT_003834cc, DAT_00383570, DAT_0038350c, 362); for (;;) {} }
    result = (float)*LocalInt(vars, cmd->index);
    break;
  case VAR_KIND_LOCAL_FLOAT:
    if (!(cmd->index >= 0 && (unsigned)cmd->index < 64)) { FUN_00157280(DAT_003834cc, DAT_003835a0, DAT_0038350c, 368); for (;;) {} }
    result = *LocalFloat(vars, cmd->index);
    break;
  case VAR_KIND_GLOBAL_INT:
    if (!(cmd->index >= 0 && cmd->index < 32)) { FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375); for (;;) {} }
    result = (float)DAT_003e9634[cmd->index];
    break;
  case VAR_KIND_GLOBAL_FLOAT:
    if (!(cmd->index >= 0 && cmd->index < 32)) { FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 382); for (;;) {} }
    result = DAT_003e96b4[cmd->index];
  }
  return result;
}
