/* HSTMATCH module=hstp_trans_main.prx start=0x0001c73c end=0x0001c7e8 symbol=FUN_0001c73c lang=c99 */
/* Reconstruction by an AI agent from src/eboot/clear_flags_0001cb88.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Clears the loader's result, loaded and +0x100c flags; this build also logs the heap and video memory in use, in KB. */
#include "hst/loader_obj.h"

struct MemInfo {
    char pad00[0x1c];
    int used;
    char pad20[0x28 - 0x20];
};

extern char DAT_003b3e6c[];
extern char DAT_003751a0[];
extern int DAT_003b8ee8;
extern unsigned int DAT_003b8ef8;

extern void FUN_0001bc34(char *msg);
extern void FUN_0004f5f0(unsigned int *a, unsigned int *b);
extern void FUN_0001298c(struct MemInfo *info);
extern void FUN_0001c7e8(const char *fmt, ...);

void FUN_0001c73c(LoaderObj *self)
{
    unsigned int vram_total;
    unsigned int vram_free;
    struct MemInfo info;
    int heap_kb;
    unsigned int vram_kb;

    if (self->result) {
        self->result = 0;
        FUN_0001bc34(DAT_003b3e6c);
    }
    FUN_0004f5f0(&vram_total, &vram_free);
    FUN_0001298c(&info);
    heap_kb = (info.used - DAT_003b8ee8 + 1023) / 1024;
    vram_kb = (DAT_003b8ef8 - vram_free + 1023) / 1024;
    if (heap_kb != 0 || vram_kb != 0) {
        FUN_0001c7e8(DAT_003751a0, heap_kb + vram_kb, heap_kb, vram_kb);
    }
    self->loaded = 0;
    self->unk100c = 0;
}
