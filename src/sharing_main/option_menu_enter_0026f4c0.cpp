/* HSTMATCH module=hstp_trans_main.prx start=0x0026f4c0 end=0x0026fac8 symbol=FUN_0026f4c0 lang=c++ */
/* Reconstruction by an AI agent: port of option_menu_enter_0025e698.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/option_menu.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

struct PadState;
struct Peer;

extern "C" {
extern PadState *DAT_003751d4;
extern int DAT_003daec8;
extern int DAT_003ea8ec;
extern bool DAT_003eaaf6;
extern int DAT_003f3458;
void FUN_0001dc34(PadState *pad, int bits);
void FUN_0001de88(PadState *pad, int bits, int on);
void FUN_00064bcc(int fog, float a, int b, float c);
void FUN_00108dac(OptionMenu *);
void FUN_001118ac(MenuCursor *, int first, int last);
void FUN_00111aa4(MenuCursor *, int index, int mode);
void FUN_00113a50(MenuText *);
void FUN_0011e940(int dialog, int kind, const char *text, int, int);
TextBank *FUN_001991d4(int bank);
Peer *FUN_001e7d7c(int);
void FUN_002726ac(TargetCtx *);
void FUN_00272840(TargetCtx *, int which);
void FUN_002729e4(TargetCtx *, int index);
void FUN_00272b98(TargetCtx *);
void FUN_002b0e70(Peer *, int);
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
    FUN_00113a50(w);
}

/* Enters a state of the rule menu: shows its widgets, sets the cursor's range and refreshes the target items. */
extern "C" void FUN_0026f4c0(OptionMenu *self, int state)
{
    self->state = state;
    FUN_0001dc34(DAT_003751d4, 0x2000);
    FUN_0001de88(DAT_003751d4, 0x2000, 1);
    FUN_0001dc34(DAT_003751d4, 0x4000);
    FUN_0001de88(DAT_003751d4, 0x4000, 1);
    switch (self->state) {
    case MENU_START:
        self->rulePage->Show(0);
        self->startPage->Show(1);
        self->cursor->Show(0);
        self->cursor->SetMode(2);
        self->cursor->Refresh();
        FUN_001118ac(self->cursor, 0, 2);
        self->cursor->SetMode(2);
        FUN_00111aa4(self->cursor, self->selected, 0);
        self->arrow->Show(1);
        SetText(self->lines[0].text, TextGet(FUN_001991d4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 0));
        SetText(self->lines[1].text, TextGet(FUN_001991d4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 1));
        SetText(self->lines[2].text, TextGet(FUN_001991d4(TEXT_BANK_MENU), TEXT_GROUP_TARGETS, 2));
        FUN_002726ac(&self->targets);
        FUN_00108dac(self);
        break;
    case MENU_ASK:
        FUN_0011e940(DAT_003ea8ec, 6, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), TEXT_GROUP_ASK, 19), 0, 0);
        break;
    case MENU_SEND:
        self->frames = 0;
        FUN_002b0e70(FUN_001e7d7c(DAT_003f3458), 24);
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
                FUN_001118ac(self->cursor, 4, 9);
            else
                FUN_001118ac(self->cursor, 8, 8);
        } else if (self->players == 1) {
            FUN_001118ac(self->cursor, 4, 9);
        } else {
            FUN_001118ac(self->cursor, 3, 9);
        }
        if (self->players == 2) {
            DAT_003eaaf6 = true;
            if (self->enabled != 0)
                self->cursor->SetMode(2);
            else
                self->cursor->SetMode(0);
            self->arrow->Show(1);
        } else {
            DAT_003eaaf6 = false;
            self->cursor->SetMode(2);
            self->arrow->Show(0);
        }
        if (self->enabled != 0 && (self->altFlag == 0 || DAT_003eaaf6)) {
            FUN_001118ac(self->cursor, 3, 8);
            FUN_00111aa4(self->cursor, 0, 0);
            self->cursor->Show(0);
        }
        self->arrow->Show(DAT_003eaaf6 || self->enabled);
        FUN_002729e4(&self->targets, 0);
        FUN_002729e4(&self->targets, 1);
        FUN_002729e4(&self->targets, 2);
        FUN_00272840(&self->targets, self->players);
        if (self->enabled != 0) {
            for (int i = 0; i < 15; i++)
                FUN_00272b98(&self->targets);
        }
        FUN_00108dac(self);
        break;
    case MENU_CLOSED:
        FUN_00064bcc(DAT_003daec8, 65535.0f, 15, 200000.0f);
        break;
    }
    if (self->state != MENU_CLOSED)
        self->Update();
}
