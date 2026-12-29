/* HSTMATCH module=hstp_trans_main.prx start=0x001621b4 end=0x001623ac symbol=FUN_001621b4 lang=c++ rodata=0x002d1eec helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of num_to_sec_text_00155cac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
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
extern u8 DAT_003e9630;             /* script trace flag */
extern float DAT_003840fc;          /* shortest time, 0.00 */
extern float DAT_00384100;          /* longest time, 99.99 */
extern char DAT_00384104[];         /* "%5.2f" */
extern char DAT_0038410c[];         /* "NumToSecText index:%d (%d+%d)/%d=%s\n" */
extern TextDraw *DAT_003eaaac;
int *FUN_00157d48(ScriptVars *, int index);
float *FUN_00157d50(ScriptVars *, int index);
int *FUN_00157d58(ScriptVars *, int index);
float *FUN_00157d60(ScriptVars *, int index);
int *FUN_00157d68(ScriptVars *, int index);
float *FUN_00157dbc(ScriptVars *, int index);
int *FUN_00157e10(ScriptVars *, int index);
float *FUN_00157e68(ScriptVars *, int index);
void FUN_000143b0(char *, const char *, ...);   /* sprintf */
void FUN_00158b2c(ScriptRunCtx *);              /* indent of the trace line */
void FUN_0015bb68(const char *, ...);           /* trace print */
void FUN_001a576c(TextDraw *, int slot, char *);
}

enum { FRAME_RATE = 30 };

extern "C" void FUN_001469e0(DimGround *self)
{
    DimStep(self);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" int FUN_001621b4(NumToSecCmd *self, ScriptRunCtx *ctx)
{
    ScriptVars *vars = ctx->vars;
    int count = 0;
    switch (self->kind) {
    case VAR_KIND_INT_A:
        count = *FUN_00157d48(vars, self->index);
        break;
    case VAR_KIND_FLOAT_A:
        count = (int)*FUN_00157d50(vars, self->index);
        break;
    case VAR_KIND_INT_B:
        count = *FUN_00157d58(vars, self->index);
        break;
    case VAR_KIND_FLOAT_B:
        count = (int)*FUN_00157d60(vars, self->index);
        break;
    case VAR_KIND_LOCAL_INT:
        count = *FUN_00157d68(vars, self->index);
        break;
    case VAR_KIND_LOCAL_FLOAT:
        count = (int)*FUN_00157dbc(vars, self->index);
        break;
    case VAR_KIND_GLOBAL_INT:
        count = *FUN_00157e10(vars, self->index);
        break;
    case VAR_KIND_GLOBAL_FLOAT:
        count = (int)*FUN_00157e68(vars, self->index);
        break;
    }
    float seconds = (float)(count + self->frames) / 30.0f;
    char text[8];
    FUN_000143b0(text, DAT_00384104, (double)Clamp(seconds, DAT_003840fc, DAT_00384100));
    if (DAT_003e9630) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_0038410c, self->slot, count, self->index, FRAME_RATE, text);
    }
    FUN_001a576c(DAT_003eaaac, self->slot, text);
    return 0;
}
