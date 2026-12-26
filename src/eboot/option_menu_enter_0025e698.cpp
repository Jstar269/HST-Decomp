/* HSTMATCH module=EBOOT.BIN start=0x0025e698 end=0x0025eca0 symbol=FUN_0025e698 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/option_menu.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

struct PadState;
struct Peer;

extern "C" {
extern PadState *DAT_002cfc8c;
extern int DAT_00331b88;
extern int DAT_003415ac;
extern bool DAT_003417be;
extern int DAT_0034a120;
void FUN_0001dfe8(PadState *pad, int bits);
void FUN_0001e23c(PadState *pad, int bits, int on);
void FUN_00063d08(int fog, float a, int b, float c);
void FUN_00103480(OptionMenu *);
void FUN_0010b6d4(MenuCursor *, int first, int last);
void FUN_0010b8cc(MenuCursor *, int index, int mode);
void FUN_0010d4a8(MenuText *);
void FUN_00114168(int dialog, int kind, const char *text, int, int);
TextBank *FUN_0018c9f4(int bank);
Peer *FUN_001d9cc4(int);
void FUN_00261884(TargetCtx *);
void FUN_00261a18(TargetCtx *, int which);
void FUN_00261bbc(TargetCtx *, int index);
void FUN_00261d70(TargetCtx *);
void FUN_002a1a64(Peer *, int);
}

enum OptionMenuState { MENU_START, MENU_SEND, MENU_ASK, MENU_RULES, MENU_CLOSED };

enum {
    TEXT_BANK_MENU = 19,
    TEXT_GROUP_TARGETS = 7,
    TEXT_GROUP_ASK = 16
};

static inline void SetText(MenuText *w, const char *text)
{
    w->text = text;
    w->align = 0;
    FUN_0010d4a8(w);
}

/* Enters a state of the rule menu: shows its widgets, sets the cursor's range and refreshes the target items. */
extern "C" void FUN_0025e698(OptionMenu *self, int state)
{
    self->state = state;
    FUN_0001dfe8(DAT_002cfc8c, 0x2000);
    FUN_0001e23c(DAT_002cfc8c, 0x2000, 1);
    FUN_0001dfe8(DAT_002cfc8c, 0x4000);
    FUN_0001e23c(DAT_002cfc8c, 0x4000, 1);
    switch (self->state) {
    case MENU_START:
        self->rulePage->Show(0);
        self->startPage->Show(1);
        self->cursor->Show(0);
        self->cursor->SetMode(2);
        self->cursor->Refresh();
        FUN_0010b6d4(self->cursor, 0, 2);
        self->cursor->SetMode(2);
        FUN_0010b8cc(self->cursor, self->selected, 0);
        self->arrow->Show(1);
        SetText(self->lines[0].text, TextGet(FUN_0018c9f4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 0));
        SetText(self->lines[1].text, TextGet(FUN_0018c9f4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 1));
        SetText(self->lines[2].text, TextGet(FUN_0018c9f4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 2));
        FUN_00261884(&self->targets);
        FUN_00103480(self);
        break;
    case MENU_ASK:
        FUN_00114168(DAT_003415ac, 6, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_ASK, 19), 0, 0);
        break;
    case MENU_SEND:
        self->frames = 0;
        FUN_002a1a64(FUN_001d9cc4(DAT_0034a120), 24);
        self->cursor->SetMode(0);
        break;
    case MENU_RULES:
        self->frames = 0;
        if (self->enabled == 0)
            self->rules = 0;
        self->rulePage->Show(1);
        self->startPage->Show(0);
        self->cursor->Show(0);
        self->cursor->SetMode(2);
        self->cursor->Refresh();
        if (self->enabled != 0) {
            if (self->altFlag != 0)
                FUN_0010b6d4(self->cursor, 4, 9);
            else
                FUN_0010b6d4(self->cursor, 8, 8);
        } else if (self->players == 1) {
            FUN_0010b6d4(self->cursor, 4, 9);
        } else {
            FUN_0010b6d4(self->cursor, 3, 9);
        }
        if (self->players == 2) {
            DAT_003417be = true;
            if (self->enabled != 0)
                self->cursor->SetMode(2);
            else
                self->cursor->SetMode(0);
            self->arrow->Show(1);
        } else {
            DAT_003417be = false;
            self->cursor->SetMode(2);
            self->arrow->Show(0);
        }
        if (self->enabled != 0 && (self->altFlag == 0 || DAT_003417be)) {
            FUN_0010b6d4(self->cursor, 3, 8);
            FUN_0010b8cc(self->cursor, 0, 0);
            self->cursor->Show(0);
        }
        self->arrow->Show(DAT_003417be || self->enabled);
        FUN_00261bbc(&self->targets, 0);
        FUN_00261bbc(&self->targets, 1);
        FUN_00261bbc(&self->targets, 2);
        FUN_00261a18(&self->targets, self->players);
        if (self->enabled != 0) {
            for (int i = 0; i < 15; i++)
                FUN_00261d70(&self->targets);
        }
        FUN_00103480(self);
        break;
    case MENU_CLOSED:
        FUN_00063d08(DAT_00331b88, 65535.0f, 15, 200000.0f);
        break;
    }
    if (self->state != MENU_CLOSED)
        self->Update();
}
