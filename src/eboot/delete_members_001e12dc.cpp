/* HSTMATCH module=EBOOT.BIN start=0x001e12dc end=0x001e1614 symbol=FUN_001e12dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane fm10), restructured by an AI agent; corrected by an AI agent (Codex, gpt-6.3-astra): release named ResultScene parts and walk its grid by index; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

struct ResultPart { virtual ~ResultPart(); };

extern int *DAT_0034a130;


static inline void Release(ResultPart *&part)
{
    if (part != 0) {
        delete part;
        part = 0;
    }
}

extern "C" void FUN_001e12dc(ResultScene *self)
{
    Release(self->part40);
    Release(self->part3c);
    Release(self->partd4);
    Release(self->part1f4);
    if (DAT_0034a130 != 0) {
        delete[] DAT_0034a130;
        DAT_0034a130 = 0;
    }
    Release(self->part9b4);
    Release(self->part810);
    Release(self->part175c);
    Release(self->part1d68);
    Release(self->part21e4);
    Release(self->part235c);
    Release(self->part2464);
    Release(self->part250c);
    for (int i = 0; i < RESULT_GRID_COUNT; i++) {
        if (self->grid[i] != 0) {
            delete (ResultPart *)self->grid[i];
            self->grid[i] = 0;
        }
    }
    Release(self->part1958);
    Release(self->part195c);
    Release(self->part1d64);
    Release(self->part1954);
    Release(self->part25b8);
}
