/* HSTMATCH module=EBOOT.BIN start=0x00155cac end=0x00155ea4 symbol=FUN_00155cac lang=c++ rodata=0x002c1b0c helpers=FUN_0013b394@0x0013b394-0x0013b868 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x0013b394 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Script command "NumToSecText": reads a number of frames from a script variable, adds the command's own count and puts it
   as seconds ("%5.2f") into one of the name strings of the text object. */
#include "hst/ground_dim.h"
#include "hst/script_node.h"

struct TextDraw;

struct NumToSecCmd {
    ScriptNode base;
    int slot;               /* 0x08 name string that takes the text */
    int kind;               /* 0x0c VAR_KIND_* */
    int index;              /* 0x10 */
    int frames;             /* 0x14 added to the variable */
};

extern "C" {
extern u8 DAT_003402f0;             /* script trace flag */
extern float DAT_002dcba4;          /* shortest time, 0.00 */
extern float DAT_002dcba8;          /* longest time, 99.99 */
extern char DAT_002dcbac[];         /* "%5.2f" */
extern char DAT_002dcbb4[];         /* "NumToSecText index:%d (%d+%d)/%d=%s\n" */
extern TextDraw *DAT_0034176c;
int *FUN_0014c344(ScriptVars *, int index);
float *FUN_0014c34c(ScriptVars *, int index);
int *FUN_0014c354(ScriptVars *, int index);
float *FUN_0014c35c(ScriptVars *, int index);
int *FUN_0014c364(ScriptVars *, int index);
float *FUN_0014c374(ScriptVars *, int index);
int *FUN_0014c384(ScriptVars *, int index);
float *FUN_0014c398(ScriptVars *, int index);
void FUN_000143b0(char *, const char *, ...);   /* sprintf */
void FUN_0014d044(ScriptRunCtx *);              /* indent of the trace line */
void FUN_0014fd94(const char *, ...);           /* trace print */
void FUN_00198d68(TextDraw *, int slot, char *);
}

enum { FRAME_RATE = 30 };

extern "C" void FUN_0013b394(DimGround *self)
{
    DimStep(self);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" int FUN_00155cac(NumToSecCmd *self, ScriptRunCtx *ctx)
{
    ScriptVars *vars = ctx->vars;
    int count = 0;
    switch (self->kind) {
    case VAR_KIND_INT_A:
        count = *FUN_0014c344(vars, self->index);
        break;
    case VAR_KIND_FLOAT_A:
        count = (int)*FUN_0014c34c(vars, self->index);
        break;
    case VAR_KIND_INT_B:
        count = *FUN_0014c354(vars, self->index);
        break;
    case VAR_KIND_FLOAT_B:
        count = (int)*FUN_0014c35c(vars, self->index);
        break;
    case VAR_KIND_LOCAL_INT:
        count = *FUN_0014c364(vars, self->index);
        break;
    case VAR_KIND_LOCAL_FLOAT:
        count = (int)*FUN_0014c374(vars, self->index);
        break;
    case VAR_KIND_GLOBAL_INT:
        count = *FUN_0014c384(vars, self->index);
        break;
    case VAR_KIND_GLOBAL_FLOAT:
        count = (int)*FUN_0014c398(vars, self->index);
        break;
    }
    float seconds = (float)(count + self->frames) / 30.0f;
    char text[8];
    FUN_000143b0(text, DAT_002dcbac, (double)Clamp(seconds, DAT_002dcba4, DAT_002dcba8));
    if (DAT_003402f0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dcbb4, self->slot, count, self->index, FRAME_RATE, text);
    }
    FUN_00198d68(DAT_0034176c, self->slot, text);
    return 0;
}
