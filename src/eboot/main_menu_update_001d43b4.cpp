/* HSTMATCH module=EBOOT.BIN start=0x001d43b4 end=0x001d57a8 symbol=FUN_001d43b4 lang=c++ rodata=0x002c67b4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of the main menu: the buttons that turn the wheel, open or leave a page, then the action of the state it is
   in (turning, waiting for a page to close, starting the chosen sequence). */
#include "hst/main_menu.h"
#include "hst/sequence_list.h"
#include "hst/singleton_holder.h"

extern "C" {
extern char DAT_002c6ed0[];
extern int DAT_0034a104;
extern int DAT_0034a120;
extern SingletonHolder *DAT_0034a65c;
extern int DAT_002cfc8c;
extern char DAT_0034179c[];
extern char DAT_002c6f10[];
extern SequenceList DAT_0034a678;
int FUN_002a17e0(void *);
int FUN_002a1828(void *);
int FUN_001d57d0(void);
int FUN_001d57b0(void);
void FUN_001b1c44(void *, int);
int FUN_0001ea64(int pad, unsigned int *count, unsigned int mask, int interval, unsigned int delay);
void FUN_000ffb3c(int, int);
void FUN_0001dfe8(int, int);
void FUN_0001e23c(int, int, int);
void FUN_00234158(SequenceList *, int);
void FUN_0023466c(SequenceList *);
float fabsf(float);
void FUN_001d43b4(MainMenuResource *self);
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
void FUN_00231214(SingletonHolder *);
void FUN_001d1bdc(MainMenuResource *);
int FUN_001d9cc4(int);
void FUN_002a1a64(int, int);
void FUN_001d57f0(MainMenuResource *, int, int);
void FUN_001d08f0(...);
}

/* State change: records the previous state and runs the entry action of the new one. Inlined here; its own copy is
   FUN_001d57f0. */
static inline void ChangeState(MainMenuResource *self, int s, bool update)
{
    self->timer = 0;
    self->prev_state = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        if (update)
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

enum { COLOR_SLOTS = 6, COLOR_NEUTRAL = 0x80808080, LEAVE_FRAMES = 40 };

/* Buttons: the wheel turns, the chosen page opens, or the menu goes back. */
static inline void ReadButtons(MainMenuResource *self)
{
    if (FUN_002a17e0(self->sub290) == 0 || FUN_002a1828(self->sub290) != 0) {
        switch (self->state) {
        case 5:
        case 6:
        case 3:
        case 4:
            break;
        default:
            if (self->state == 0 && FUN_001d57d0()) {
                FUN_001b1c44(DAT_0034179c, 3);
                if (self->mode == MENU_WHEEL) {
                    self->flag524 = 1;
                    FUN_001d57f0(self, 3, 0);
                } else {
                    FUN_001d57f0(self, 5, 0);
                }
            } else if (self->state == 0 && FUN_001d57b0()) {
                if (self->mode != MENU_WHEEL) {
                    if (self->mode != MENU_PAGE_2)
                        FUN_001b1c44(DAT_0034179c, 4);
                    self->flag524 = 0;
                    FUN_001d57f0(self, 3, 0);
                }
            } else if (FUN_0001ea64(DAT_002cfc8c, &self->repeat_left, 0x80 /* LEFT */, 4, 9)) {
                FUN_001b1c44(DAT_0034179c, 1);
                FUN_001d57f0(self, 1, 0);
            } else if (FUN_0001ea64(DAT_002cfc8c, &self->repeat_right, 0x20 /* RIGHT */, 4, 9)) {
                FUN_001b1c44(DAT_0034179c, 1);
                FUN_001d57f0(self, 2, 0);
            }
            break;
        }
    }
}

/* Moves the shown position towards the chosen one (the inlined FUN_001d1fe0). */
static inline void Turn(MainMenuResource *self)
{
    if (self->f274 < 0.0f)
        self->f274 += 6.0f;
    if (self->f274 > 6.0f)
        self->f274 -= 6.0f;
    const float &frames = self->f510;
    float frame = (float)(self->timer + 1) > frames ? frames : (float)(self->timer + 1);
    float t = (float)(int)frame / self->f510;
    float from = self->f270;
    float to = self->f274;
    self->f270 = t * to + (1.0f - t) * from;
}

/* Makes the chosen entry the current one (the inlined FUN_001d2088). */
static inline void Settle(MainMenuResource *self)
{
    self->f270 = self->f274;
    self->cur = (self->next + COLOR_SLOTS) % COLOR_SLOTS;
    *self->colors[0] = COLOR_NEUTRAL;
    *self->colors[1] = COLOR_NEUTRAL;
    *self->colors[2] = COLOR_NEUTRAL;
    *self->colors[3] = COLOR_NEUTRAL;
    *self->colors[4] = COLOR_NEUTRAL;
    *self->colors[5] = COLOR_NEUTRAL;
    FUN_000ffb3c(self->w84, 1);
    FUN_000ffb3c(self->w88, 1);
}

void FUN_001d43b4(MainMenuResource *self)
{
    ReadButtons(self);
    switch (self->state) {
    case 0:
        break;
    case 1:
    case 2:
        Turn(self);
        if (fabsf(self->f274 - self->f270) < 0.001f) {
            Settle(self);
            ChangeState(self, 0, false);
        }
        break;
    case 3:
    case 4:
        break;
    case 5:
        if (self->mode == MENU_PAGE_1) {
            if (!((MenuPage *)self->obj1110)->IsOpen())
                ChangeState(self, 0, true);
        } else if (self->mode == MENU_PAGE_2) {
            if (!self->open10ec)
                ChangeState(self, 0, true);
        } else if (self->mode == MENU_PAGE_3) {
            if (DAT_0034a65c->pending == HOLDER_PENDING_SET) {
                FUN_0001dfe8(DAT_002cfc8c, 0x2000);
                FUN_0001e23c(DAT_002cfc8c, 0x2000, 1);
                ChangeState(self, 0, true);
            }
        } else if (self->timer >= LEAVE_FRAMES) {
            switch (self->cur) {
            case 0:
                FUN_00234158(&DAT_0034a678, 85);
                break;
            case 1:
                FUN_00234158(&DAT_0034a678, 1);
                break;
            case 2:
                FUN_00234158(&DAT_0034a678, 70);
                break;
            case 3:
                if (self->mode == MENU_PAGE_4)
                    FUN_00234158(&DAT_0034a678, 72);
                else
                    FUN_00234158(&DAT_0034a678, 71);
                break;
            case 4:
                FUN_00234158(&DAT_0034a678, 73);
                break;
            case 5:
                FUN_00234158(&DAT_0034a678, 77);
                break;
            }
        }
        break;
    case 6:
        if (self->timer >= LEAVE_FRAMES)
            FUN_0023466c(&DAT_0034a678);
        break;
    case 7:
        if (!FUN_002a17e0((void *)FUN_001d9cc4(DAT_0034a120)))
            ChangeState(self, 5, true);
        break;
    default:
        FUN_001d08f0(DAT_002c6f10, self->state);
        break;
    }
}
