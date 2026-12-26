/* HSTMATCH module=hstp_trans_main.prx start=0x001de728 end=0x001df9b4 symbol=FUN_001de728 lang=c++ rodata=0x002d6a7c */
/* Reconstruction by an AI agent: port of main_menu_open_page_001d0950.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Main menu: opens the page of the chosen wheel entry, or goes back to the wheel. The state change is the inlined
   MainMenu::Resource::ChangeState of wheel_menu_input_001d2138.cpp. */
#include "hst/main_menu.h"

extern "C" {
extern char DAT_002d72b4[];
extern int DAT_003f343c;
extern int DAT_003f3458;
extern int DAT_003f398c;
void FUN_001de728(MainMenuResource *self, int open);
void FUN_001dff3c(MainMenuResource *self);
void FUN_001dff28(MenuPanel *);
void FUN_001df9f4(MenuPanel *);
void FUN_001e3fe8(int);
void FUN_001e4054(MenuCell *, unsigned int *);
void FUN_0029140c(MenuCell *);
int FUN_001dff1c(int, int);
void FUN_001dfe8c(MainMenuResource *);
void FUN_001dfde4(MainMenuResource *);
void FUN_0027ce90(void *);
void FUN_00241314(int);
void FUN_001df9e0(MainMenuResource *);
int FUN_001e7d7c(int);
void FUN_002b0e70(int, int);
void FUN_001e35f4(MainMenuResource *, int, int);
void FUN_001df9b4(...);
}

/* Inlined state change: records the previous state and runs the entry action of the new one. */
static inline void SetState(MainMenuResource *self, int s)
{
    self->timer = 0;
    self->prev_state = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        FUN_001dff3c(self);
        FUN_001dff28(self->panel);
        for (unsigned i = 0; i < 4; i++) {
            FUN_001e3fe8(self->w114[i]);
        }
        FUN_001e3fe8(self->w84);
        FUN_001e3fe8(self->w88);
        FUN_001e4054(&self->cell90, 0);
        self->f178 = 1.86f;
        *self->color &= 0xffffff;
        break;
    case 1:
        self->f510 = 6.0f;
        if (!FUN_001dff1c(self->next, self->cur)) {
            FUN_001dfe8c(self);
        }
        self->next = self->cur - 1;
        self->f274 = 6.0f - (float)self->next;
        self->f270 = self->f274 - 1.0f;
        if (self->f274 > 6.0f) {
            self->f274 -= 6.0f;
            self->f270 -= 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->c124);
        FUN_0029140c(&self->c144);
        break;
    case 2:
        self->f510 = 6.0f;
        if (!FUN_001dff1c(self->next, self->cur)) {
            FUN_001dfe8c(self);
        }
        self->next = self->cur + 1;
        self->f274 = 6.0f - (float)self->next;
        self->f270 = self->f274 + 1.0f;
        if (self->f274 < 0.0f) {
            self->f274 += 6.0f;
            self->f270 += 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->c134);
        FUN_0029140c(&self->c154);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_003f343c = self->cur;
        if (self->mode == 1) {
            ((MenuPage *)self->obj1110)->v6();
            FUN_001df9f4(self->panel);
        } else if (self->mode == 2) {
            FUN_0027ce90(self->sub530);
            FUN_001df9f4(self->panel);
        } else if (self->mode == 3) {
            FUN_00241314(DAT_003f398c);
            FUN_001df9f4(self->panel);
        } else {
            FUN_001df9e0(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002b0e70(FUN_001e7d7c(DAT_003f3458), 0x18);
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
        FUN_001df9e0(self);
        break;
    case 7:
        FUN_001e35f4(self, 5, 0);
        break;
    default:
        FUN_001df9b4(DAT_002d72b4, self->state);
        break;
    }
}

void FUN_001de728(MainMenuResource *self, int open)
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
