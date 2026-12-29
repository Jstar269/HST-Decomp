/* HSTMATCH module=EBOOT.BIN start=0x001dd28c end=0x001dd370 symbol=FUN_001dd28c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/main_result_obj.h"

extern "C" PaneItemDef DAT_002eba68[];
extern "C" char *DAT_002eba54[];
extern "C" char DAT_002eba80;
extern "C" char DAT_00309440;

extern "C" void FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, void *, int);
extern "C" void FUN_00103540(void *, float);
extern "C" PaneLayer *FUN_001039d8(void *, const char *, int);
extern "C" PaneItem *FUN_001026b8(PaneLayer *, const char *);

#define MAIN_RESULT_MODE_INITIAL 5
#define MAIN_RESULT_ITEM_COUNT 2

extern "C" MainResultObj *FUN_001dd28c(MainResultObj *self) {
    FUN_00102e38(self);
    self->vtable = &DAT_00309440;
    FUN_00104118(self, &DAT_002eba80, 0);
    FUN_00103540(self, 5000.0f);
    for (int i = 0; i < 1; i++) {
        self->layers[i] = FUN_001039d8(self, DAT_002eba54[i], 0);
    }
    for (int i = 0; i < MAIN_RESULT_ITEM_COUNT; i++) {
        PaneItemDef *r = &DAT_002eba68[i];
        int layer = r->layer;
        PaneItem *item = FUN_001026b8(self->layers[layer], r->name);
        self->items[i] = item;
        r->value = item->unk24;
    }
    self->mode = MAIN_RESULT_MODE_INITIAL;
    return self;
}
