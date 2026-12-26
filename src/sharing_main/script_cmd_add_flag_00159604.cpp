/* HSTMATCH module=hstp_trans_main.prx start=0x00159604 end=0x00159924 symbol=FUN_00159604 lang=c++ rodata=0x002d1db8 helpers=FUN_00157280@0x00157280-0x001572ac */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/script_node.h"

extern "C" int DAT_003e9634[];
extern "C" float DAT_003e96b4[];
extern "C" const char DAT_003834cc[];
extern "C" const char DAT_0038350c[];
extern "C" const char DAT_00383570[];
extern "C" const char DAT_003835a0[];
extern "C" const char DAT_003835d0[];
extern "C" {
static void FUN_00157280(...) {}
}
extern "C" unsigned char DAT_003e9630;
extern "C" const char DAT_003836b8[], DAT_003836c4[], DAT_00383764[], DAT_00383778[];
extern "C" const char *DAT_002d1da0[];

extern "C" int * FUN_00239eb4(int);
extern "C" float * FUN_00239f3c(int);
extern "C" int * FUN_00239f98(int);
extern "C" float * FUN_00239ff8(int);

/* Reads the variable named by the command as an int (floats are truncated). */
static inline int *LocalInt(ScriptVars *vars, int i) { return &vars->ints[i]; }
static inline float *LocalFloat(ScriptVars *vars, int i) { return &vars->floats[i]; }

extern "C" int FUN_00159604(VarCmd *cmd, ScriptRunCtx *ctx)
{
  if (DAT_003e9630) {
    if (DAT_003e9630) {
      int i;
      FUN_00157280(DAT_003836b8);
      for (i = 0; i < ctx->depth + 1; i++)
        FUN_00157280(DAT_003836c4);
    }
    switch (cmd->type) {
    case 1:
    case 3:
    case 5:
      FUN_00157280(DAT_00383764, DAT_002d1da0[cmd->type], cmd->value.f);
      break;
    default:
      FUN_00157280(DAT_00383778, DAT_002d1da0[cmd->type], cmd->value.i);
      break;
    }
  }
  ScriptVars *vars = ctx->vars;
  switch (cmd->type) {
  case VAR_KIND_INT_A:
    *FUN_00239eb4(cmd->index) += cmd->value.i;
    break;
  case VAR_KIND_FLOAT_A:
    {
      float *p = FUN_00239f3c(cmd->index);
      *p += cmd->value.f;
    }
    break;
  case VAR_KIND_INT_B:
    *FUN_00239f98(cmd->index) += cmd->value.i;
    break;
  case VAR_KIND_FLOAT_B:
    {
      float *p = FUN_00239ff8(cmd->index);
      *p += cmd->value.f;
    }
    break;
  case VAR_KIND_LOCAL_INT:
    if (!(0 <= cmd->index && (unsigned int)cmd->index < SCRIPT_VAR_COUNT)) {
      FUN_00157280(DAT_003834cc, DAT_00383570, DAT_0038350c, 362);
      for (;;) {
      }
    }
    *LocalInt(vars, cmd->index) += cmd->value.i;
    break;
  case VAR_KIND_LOCAL_FLOAT:
    if (!(0 <= cmd->index && (unsigned int)cmd->index < SCRIPT_VAR_COUNT)) {
      FUN_00157280(DAT_003834cc, DAT_003835a0, DAT_0038350c, 368);
      for (;;) {
      }
    }
    *LocalFloat(vars, cmd->index) += cmd->value.f;
    break;
  case VAR_KIND_GLOBAL_INT:
    if (!(0 <= cmd->index && cmd->index < 32)) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375);
      for (;;) {
      }
    }
    DAT_003e9634[cmd->index] += cmd->value.i;
    break;
  case VAR_KIND_GLOBAL_FLOAT:
    if (!(0 <= cmd->index && cmd->index < 32)) {
      FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 382);
      for (;;) {
      }
    }
    DAT_003e96b4[cmd->index] += cmd->value.f;
    break;
  }
  return 0;
}
