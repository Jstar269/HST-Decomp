/* HSTMATCH module=hstp_trans_main.prx start=0x00110f78 end=0x001112e4 symbol=FUN_00110f78 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/mode_calls_0010b150.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Of the three shown items, clears the flag of the highlighted one (chosen by mode) and sets it on the other two. */
#include "hst/types.h"
#include "hst/mode_list.h"

extern "C" {
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
void FUN_00110f4c(const char *, ...);
void FUN_00105470(ModeItem *, int);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, text, DAT_002d1344, line); for (;;) {} } } while (0)

static inline ModeItem *GetSprite(ModeList *self, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < self->item_count, DAT_002d1350, 1014);
    return self->items[(unsigned)sprite_index]; /* the array class takes an unsigned index */
}

extern "C" void FUN_00110f78(ModeList *self)
{
    int first = self->first;
    switch (self->mode) {
    case 1:
        FUN_00105470(GetSprite(self, first), 0);
        FUN_00105470(GetSprite(self, first + 1), 1);
        FUN_00105470(GetSprite(self, first + 2), 1);
        break;
    case 2:
        FUN_00105470(GetSprite(self, first + 2), 0);
        FUN_00105470(GetSprite(self, first), 1);
        FUN_00105470(GetSprite(self, first + 1), 1);
        break;
    case 0:
    default:
        FUN_00105470(GetSprite(self, first + 1), 0);
        FUN_00105470(GetSprite(self, first), 1);
        FUN_00105470(GetSprite(self, first + 2), 1);
        break;
    }
}
