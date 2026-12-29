/* HSTMATCH module=hstp_trans_main.prx start=0x001eb4b0 end=0x001eb594 symbol=FUN_001eb4b0 lang=c++ */
/* Clone of src/eboot/ctor_main_result_001dd28c.cpp (hstclone.py tag fm1): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. */

#include "hst/main_result_obj.h"

extern "C" PaneItemDef DAT_00393974[];
extern "C" char *DAT_00393960[];
extern "C" char DAT_0039398c;
extern "C" char DAT_003b270c;

extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" PaneLayer *FUN_00109304(void *, const char *, int);
extern "C" PaneItem *FUN_00108124(PaneLayer *, const char *);

#define MAIN_RESULT_MODE_INITIAL 5
#define MAIN_RESULT_ITEM_COUNT 2

extern "C" MainResultObj *FUN_001eb4b0(MainResultObj *self) {
    FUN_0010873c(self);
    self->vtable = &DAT_003b270c;
    FUN_00109a44(self, &DAT_0039398c, 0);
    FUN_00108e6c(self, 5000.0f);
    for (int i = 0; i < 1; i++) {
        self->layers[i] = FUN_00109304(self, DAT_00393960[i], 0);
    }
    for (int i = 0; i < MAIN_RESULT_ITEM_COUNT; i++) {
        PaneItemDef *r = &DAT_00393974[i];
        int layer = r->layer;
        PaneItem *item = FUN_00108124(self->layers[layer], r->name);
        self->items[i] = item;
        r->value = item->unk24;
    }
    self->mode = MAIN_RESULT_MODE_INITIAL;
    return self;
}
