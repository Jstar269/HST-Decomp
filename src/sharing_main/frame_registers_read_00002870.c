/* HSTMATCH module=hstp_trans_main.prx start=0x00002870 end=0x000029e8 symbol=FUN_00002870 lang=c99 */
/* Clone of src/eboot/frame_registers_read_00002870.c: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane oc4); exact match verified; names and types await human review. */
/* Reads the saved registers of a frame back into the throw context while the stack is unwound, and returns the
   return address. */
#include "hst/eh_runtime.h"

#define ALIGN16(size) (((size) + 15) & ~15)

int FUN_00002870(ThrowContext *context, const ActionInfo *info)
{
    int save_offset = context->regs.save_offset;
    unsigned int count = context->regs.gpr_count;
    int frame_size = context->regs.frame_size;
    int has_floats = *info->frame & 0x40;
    unsigned int fpr_count;
    char *floats;
    char *saved;
    int pc;
    int i;

    if (has_floats) {
        fpr_count = context->regs.fpr_count;
        floats = context->fp + save_offset + ALIGN16(fpr_count * 4);
        if (context->regs.has_fp)
            saved = floats + ALIGN16((count + 2) * 4) - 4;
        else
            saved = floats + ALIGN16((count + 1) * 4) - 4;
    } else {
        if (context->regs.has_fp)
            saved = context->fp + save_offset + ALIGN16((count + 2) * 4) - 4;
        else
            saved = context->fp + save_offset + ALIGN16((count + 1) * 4) - 4;
    }
    pc = *(int *)saved;
    if (context->regs.has_fp) {
        saved -= 4;
        context->regs.gpr[30] = *(int *)saved;
    } else if (count == 9) {
        saved -= 4;
        context->regs.gpr[30] = *(int *)saved;
        count--;
    }
    saved -= count * 4;
    for (i = 0; i < count; i++) {
        context->regs.gpr[16 + i] = *(int *)saved;
        saved += 4;
    }
    context->sp = context->fp + frame_size;
    if (has_floats) {
        floats -= fpr_count * 4;
        for (i = 0; i < fpr_count; i++) {
            context->regs.fpr[20 + i] = *(int *)floats;
            floats += 4;
        }
    }
    return pc;
}
