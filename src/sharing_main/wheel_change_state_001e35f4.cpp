/* HSTMATCH module=hstp_trans_main.prx start=0x001e35f4 end=0x001e3fe8 symbol=FUN_001e35f4 lang=c++ rodata=0x002d6e4c helpers=FUN_001df9b4@0x001df9b4-0x001df9e0 */
/* Reconstruction by an AI agent: port of wheel_change_state_001d57f0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/wheel_slots.h"

extern "C" {
extern char DAT_003eaad8[];
extern const char DAT_002d72b4[];   /* "ERROR: MainMenu::Resource::ChangeState():%d: unknown state.\n" */
extern int DAT_003f343c;
extern int DAT_003f3458;
extern int DAT_003f398c;
extern PadState *DAT_003751d4;
int FUN_0001e6b0(PadState *, unsigned *, unsigned, int, unsigned);
void FUN_00105470(Rect *, bool);
void FUN_001bfc3c(void *, int);
void FUN_001c2130(void *, float);
unsigned char FUN_001e35b4(void);
unsigned char FUN_001e35d4(void);
int FUN_002b0bec(WheelGuide *);
int FUN_002b0c34(WheelGuide *);
void FUN_001df9e0(Wheel *);
void FUN_001df9f4(WheelPanel *);
void FUN_001dfde4(Wheel *);
void FUN_001dfe8c(Wheel *);
bool FUN_001dff1c(int, int);
void FUN_001dff28(WheelPanel *);
void FUN_001dff3c(Wheel *);
void FUN_001e35f4(Wheel *, int, int);
void FUN_001e3fe8(Rect *);
void FUN_001e4054(WheelCell *, unsigned *);
int FUN_001e7d7c(int);
void FUN_00241314(int);
void FUN_0027ce90(WheelWindows *);
void FUN_0029140c(WheelArrow *);
void FUN_002b0e70(int, int);
static void FUN_001df9b4(...) {}
}

/* Records the previous state and runs the entry action of the new one (same as in wheel_menu_input_001d2138.cpp). */
static inline void SetState(Wheel *self, int s)
{
    self->frame = 0;
    self->prevState = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        FUN_001dff3c(self);
        FUN_001dff28(self->panel);
        for (unsigned i = 0; i < 4; i++)
            FUN_001e3fe8(self->arrow[i]);
        FUN_001e3fe8(self->next);
        FUN_001e3fe8(self->front);
        FUN_001e4054(&self->cell, 0);
        self->unk178 = 1.86f;
        self->shade->color &= 0xffffff;
        break;
    case 1:
        self->frames = 6.0f;
        if (!FUN_001dff1c(self->nextCur, self->cur))
            FUN_001dfe8c(self);
        self->nextCur = self->cur - 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal - 1.0f;
        if (self->goal > 6.0f) {
            self->goal -= 6.0f;
            self->offset -= 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->arrowCell[0]);
        FUN_0029140c(&self->arrowCell[2]);
        break;
    case 2:
        self->frames = 6.0f;
        if (!FUN_001dff1c(self->nextCur, self->cur))
            FUN_001dfe8c(self);
        self->nextCur = self->cur + 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal + 1.0f;
        if (self->goal < 0.0f) {
            self->goal += 6.0f;
            self->offset += 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->arrowCell[1]);
        FUN_0029140c(&self->arrowCell[3]);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_003f343c = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            FUN_001df9f4(self->panel);
        } else if (self->menu == 2) {
            FUN_0027ce90(&self->windows);
            FUN_001df9f4(self->panel);
        } else if (self->menu == 3) {
            FUN_00241314(DAT_003f398c);
            FUN_001df9f4(self->panel);
        } else {
            FUN_001df9e0(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002b0e70(FUN_001e7d7c(DAT_003f3458), 24);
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
        FUN_001df9b4(DAT_002d72b4);
        break;
    }
}

/* Copies of the member functions that the first level of the state change has inline. */
static inline void ShowPanel(WheelPanel *panel) { panel->Show(1); }
static inline void HidePanel(WheelPanel *panel) { panel->Show(0); }
static inline void Hide(Rect *r) { FUN_00105470(r, true); }
static inline void ResetCell(WheelCell *cell, const int *phase)
{
    if (phase)
        cell->phase = *phase;
    cell->time = 0;
}
static inline void StopArrow(WheelArrow *cell) { FUN_0029140c(cell); }
static inline void StopMusic(Wheel *) { FUN_001c2130(DAT_003eaad8, 0.25f); }
static inline bool Same(int a, int b) { return a == b; }

static inline void Commit(Wheel *self)
{
    self->offset = self->goal;
    self->cur = (self->nextCur + 6) % 6;
    self->rects[0]->color = 0x80808080;
    self->rects[1]->color = 0x80808080;
    self->rects[2]->color = 0x80808080;
    self->rects[3]->color = 0x80808080;
    self->rects[4]->color = 0x80808080;
    self->rects[5]->color = 0x80808080;
    FUN_00105470(self->next, true);
    FUN_00105470(self->front, true);
}

static inline void Turn(Wheel *self)
{
    if (self->goal < 0.0f)
        self->goal += 6.0f;
    if (self->goal > 6.0f)
        self->goal -= 6.0f;
    const float &b = self->frames;
    float f = (float)(self->frame + 1) > b ? b : (float)(self->frame + 1);
    float t = (float)(int)f / self->frames;
    float f0 = self->offset;
    float f1 = self->goal;
    self->offset = t * f1 + (1.0f - t) * f0;
}

static inline void Input(Wheel *self)
{
    if (FUN_002b0bec(&self->guide) == 0 || FUN_002b0c34(&self->guide) != 0) {
        int s = self->state;
        switch (s) {
        case 5:
        case 6:
        case 3:
        case 4:
            break;
        default:
            if (s == 0 && FUN_001e35d4()) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                if (self->menu == 0) {
                    self->entering = 1;
                    FUN_001e35f4(self, 3, 0);
                } else {
                    FUN_001e35f4(self, 5, 0);
                }
            } else if (self->state == 0 && FUN_001e35b4()) {
                if (self->menu != 0) {
                    if (self->menu != 2)
                        FUN_001bfc3c(DAT_003eaad8, 4);
                    self->entering = 0;
                    FUN_001e35f4(self, 3, 0);
                }
            } else if (FUN_0001e6b0(DAT_003751d4, &self->repeatLeft, 0x80 /* LEFT */, 4, 9)) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_001e35f4(self, 1, 0);
            } else if (FUN_0001e6b0(DAT_003751d4, &self->repeatRight, 0x20 /* RIGHT */, 4, 9)) {
                FUN_001bfc3c(DAT_003eaad8, 1);
                FUN_001e35f4(self, 2, 0);
            }
            break;
        }
    }
}

/* Changes the state of the wheel menu and runs the entry action of the new state. */
extern "C" void FUN_001e35f4(Wheel *self, int state, int skipInput)
{
    self->frame = 0;
    self->prevState = self->state;
    self->state = state;
    switch (self->state) {
    case 0:
        if (!skipInput)
            Input(self);
        HidePanel(self->panel);
        for (unsigned i = 0; i < 4; i++)
            Hide(self->arrow[i]);
        Hide(self->next);
        Hide(self->front);
        ResetCell(&self->cell, 0);
        self->unk178 = 1.86f;
        self->shade->color &= 0xffffff;
        break;
    case 1:
        self->frames = 6.0f;
        if (!Same(self->nextCur, self->cur))
            Commit(self);
        self->nextCur = self->cur - 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal - 1.0f;
        if (self->goal > 6.0f) {
            self->goal -= 6.0f;
            self->offset -= 6.0f;
        }
        Turn(self);
        StopArrow(&self->arrowCell[0]);
        StopArrow(&self->arrowCell[2]);
        break;
    case 2:
        self->frames = 6.0f;
        if (!Same(self->nextCur, self->cur))
            Commit(self);
        self->nextCur = self->cur + 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal + 1.0f;
        if (self->goal < 0.0f) {
            self->goal += 6.0f;
            self->offset += 6.0f;
        }
        Turn(self);
        StopArrow(&self->arrowCell[1]);
        StopArrow(&self->arrowCell[3]);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_003f343c = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            ShowPanel(self->panel);
        } else if (self->menu == 2) {
            FUN_0027ce90(&self->windows);
            ShowPanel(self->panel);
        } else if (self->menu == 3) {
            FUN_00241314(DAT_003f398c);
            ShowPanel(self->panel);
        } else {
            StopMusic(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002b0e70(FUN_001e7d7c(DAT_003f3458), 24);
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
        StopMusic(self);
        break;
    case 7:
        SetState(self, 5);
        break;
    default:
        FUN_001df9b4(DAT_002d72b4, state);
        break;
    }
}
