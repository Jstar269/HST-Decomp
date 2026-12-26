/* HSTMATCH module=hstp_trans_main.prx start=0x001e21b8 end=0x001e35ac symbol=FUN_001e21b8 lang=c++ rodata=0x002d6cfc */
/* Reconstruction by an AI agent: port of main_menu_update_001d43b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the main menu: the buttons that turn the wheel, open or leave a page, then the action of the state it is
   in (turning, waiting for a page to close, starting the chosen sequence). */
#include "hst/main_menu.h"
#include "hst/sequence_list.h"
#include "hst/singleton_holder.h"

extern "C" {
extern char DAT_002d72b4[];
extern int DAT_003f343c;
extern int DAT_003f3458;
extern SingletonHolder *DAT_003f398c;
extern int DAT_003751d4;
extern char DAT_003eaad8[];
extern char DAT_002d72f4[];
extern SequenceList DAT_003f39a8;
int FUN_002b0bec(void *);
int FUN_002b0c34(void *);
int FUN_001e35d4(void);
int FUN_001e35b4(void);
void FUN_001bfc3c(void *, int);
int FUN_0001e6b0(int pad, unsigned int *count, unsigned int mask, int interval, unsigned int delay);
void FUN_00105470(int, int);
void FUN_0001dc34(int, int);
void FUN_0001de88(int, int, int);
void FUN_00244258(SequenceList *, int);
void FUN_0024476c(SequenceList *);
float fabsf(float);
void FUN_001e21b8(MainMenuResource *self);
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
void FUN_00241314(SingletonHolder *);
void FUN_001df9e0(MainMenuResource *);
int FUN_001e7d7c(int);
void FUN_002b0e70(int, int);
void FUN_001e35f4(MainMenuResource *, int, int);
void FUN_001df9b4(...);
}

/* State change: records the previous state and runs the entry action of the new one. Inlined here; its own copy is
   FUN_001e35f4. */
static inline void ChangeState(MainMenuResource *self, int s, bool update)
{
    self->timer = 0;
    self->prev_state = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        if (update)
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

enum { COLOR_SLOTS = 6, COLOR_NEUTRAL = 0x80808080, LEAVE_FRAMES = 40 };

/* Buttons: the wheel turns, the chosen page opens, or the menu goes back. */
static inline void ReadButtons(MainMenuResource *self)
{
    if (FUN_002b0bec(self->sub290) == 0 || FUN_002b0c34(self->sub290) != 0) {
        switch (self->state) {
        case 5:
        case 6:
        case 3:
        case 4:
            break;
        default:
            if (self->state == 0 && FUN_001e35d4()) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                if (self->mode == MENU_WHEEL) {
                    self->flag524 = 1;
                    FUN_001e35f4(self, 3, 0);
                } else {
                    FUN_001e35f4(self, 5, 0);
                }
            } else if (self->state == 0 && FUN_001e35b4()) {
                if (self->mode != MENU_WHEEL) {
                    if (self->mode != MENU_PAGE_2)
                        FUN_001bfc3c(DAT_003eaad8, 4);
                    self->flag524 = 0;
                    FUN_001e35f4(self, 3, 0);
                }
            } else if (FUN_0001e6b0(DAT_003751d4, &self->repeat_left, 0x80 /* LEFT */, 4, 9)) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_001e35f4(self, 1, 0);
            } else if (FUN_0001e6b0(DAT_003751d4, &self->repeat_right, 0x20 /* RIGHT */, 4, 9)) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_001e35f4(self, 2, 0);
            }
            break;
        }
    }
}

/* Moves the shown position towards the chosen one (the inlined FUN_001dfde4). */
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

/* Makes the chosen entry the current one (the inlined FUN_001dfe8c). */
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
    FUN_00105470(self->w84, 1);
    FUN_00105470(self->w88, 1);
}

void FUN_001e21b8(MainMenuResource *self)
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
            if (DAT_003f398c->pending == HOLDER_PENDING_SET) {
                FUN_0001dc34(DAT_003751d4, 0x2000);
                FUN_0001de88(DAT_003751d4, 0x2000, 1);
                ChangeState(self, 0, true);
            }
        } else if (self->timer >= LEAVE_FRAMES) {
            switch (self->cur) {
            case 0:
                FUN_00244258(&DAT_003f39a8, 85);
                break;
            case 1:
                FUN_00244258(&DAT_003f39a8, 1);
                break;
            case 2:
                FUN_00244258(&DAT_003f39a8, 70);
                break;
            case 3:
                if (self->mode == MENU_PAGE_4)
                    FUN_00244258(&DAT_003f39a8, 72);
                else
                    FUN_00244258(&DAT_003f39a8, 71);
                break;
            case 4:
                FUN_00244258(&DAT_003f39a8, 73);
                break;
            case 5:
                FUN_00244258(&DAT_003f39a8, 77);
                break;
            }
        }
        break;
    case 6:
        if (self->timer >= LEAVE_FRAMES)
            FUN_0024476c(&DAT_003f39a8);
        break;
    case 7:
        if (!FUN_002b0bec((void *)FUN_001e7d7c(DAT_003f3458)))
            ChangeState(self, 5, true);
        break;
    default:
        FUN_001df9b4(DAT_002d72f4, self->state);
        break;
    }
}
