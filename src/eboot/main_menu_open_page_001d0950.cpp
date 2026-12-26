/* HSTMATCH module=EBOOT.BIN start=0x001d0950 end=0x001d1bdc symbol=FUN_001d0950 lang=c++ rodata=0x002c6534 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Main menu: opens the page of the chosen wheel entry, or goes back to the wheel. The state change is the inlined
   MainMenu::Resource::ChangeState of wheel_menu_input_001d2138.cpp. */
#include "hst/main_menu.h"

extern "C" {
extern char DAT_002c6ed0[];
extern int DAT_0034a104;
extern int DAT_0034a120;
extern int DAT_0034a65c;
void FUN_001d0950(MainMenuResource *self, int open);
void FUN_001d2138(MainMenuResource *self);
void FUN_001d2124(MenuPanel *);
void FUN_001d1bf0(MenuPanel *);
void FUN_001d61e4(int);
void FUN_001d6264(MenuCell *, unsigned int *);
void FUN_0027ff98(MenuCell *);
int FUN_001d2118(int, int);
void FUN_001d2088(MainMenuResource *);
void FUN_001d1fe0(MainMenuResource *);
void FUN_0026beb8(void *);
void FUN_00231214(int);
void FUN_001d1bdc(MainMenuResource *);
int FUN_001d9cc4(int);
void FUN_002a1a64(int, int);
void FUN_001d57f0(MainMenuResource *, int, int);
void FUN_001d08f0(...);
}

/* Inlined state change: records the previous state and runs the entry action of the new one. */
static inline void SetState(MainMenuResource *self, int s)
{
    self->timer = 0;
    self->prev_state = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        FUN_001d2138(self);
        FUN_001d2124(self->panel);
        for (unsigned i = 0; i < 4; i++) {
            FUN_001d61e4(self->w114[i]);
        }
        FUN_001d61e4(self->w84);
        FUN_001d61e4(self->w88);
        FUN_001d6264(&self->cell90, 0);
        self->f178 = 1.86f;
        *self->color &= 0xffffff;
        break;
    case 1:
        self->f510 = 6.0f;
        if (!FUN_001d2118(self->next, self->cur)) {
            FUN_001d2088(self);
        }
        self->next = self->cur - 1;
        self->f274 = 6.0f - (float)self->next;
        self->f270 = self->f274 - 1.0f;
        if (self->f274 > 6.0f) {
            self->f274 -= 6.0f;
            self->f270 -= 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->c124);
        FUN_0027ff98(&self->c144);
        break;
    case 2:
        self->f510 = 6.0f;
        if (!FUN_001d2118(self->next, self->cur)) {
            FUN_001d2088(self);
        }
        self->next = self->cur + 1;
        self->f274 = 6.0f - (float)self->next;
        self->f270 = self->f274 + 1.0f;
        if (self->f274 < 0.0f) {
            self->f274 += 6.0f;
            self->f270 += 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->c134);
        FUN_0027ff98(&self->c154);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_0034a104 = self->cur;
        if (self->mode == 1) {
            ((MenuPage *)self->obj1110)->v6();
            FUN_001d1bf0(self->panel);
        } else if (self->mode == 2) {
            FUN_0026beb8(self->sub530);
            FUN_001d1bf0(self->panel);
        } else if (self->mode == 3) {
            FUN_00231214(DAT_0034a65c);
            FUN_001d1bf0(self->panel);
        } else {
            FUN_001d1bdc(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002a1a64(FUN_001d9cc4(DAT_0034a120), 0x18);
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            }
        }
        break;
    case 6:
        FUN_001d1bdc(self);
        break;
    case 7:
        FUN_001d57f0(self, 5, 0);
        break;
    default:
        FUN_001d08f0(DAT_002c6ed0, self->state);
        break;
    }
}

void FUN_001d0950(MainMenuResource *self, int open)
{
    switch (self->mode) {
    case MENU_WHEEL:
        if (open) {
            switch (self->cur) {
            case 0:
                self->mode = MENU_PAGE_1;
                SetState(self, 5);
                break;
            case 1:
                self->mode = MENU_PAGE_2;
                SetState(self, 5);
                break;
            case 2:
                SetState(self, 5);
                break;
            case 3:
                SetState(self, 7);
                break;
            case 4:
                SetState(self, 5);
                break;
            case 5:
                self->mode = MENU_PAGE_3;
                SetState(self, 5);
                break;
            }
        }
        break;
    case MENU_PAGE_1:
    case MENU_PAGE_2:
    case MENU_PAGE_3:
        if (!open) {
            self->mode = MENU_WHEEL;
            self->unk51c = 6;
        }
        break;
    }
}
