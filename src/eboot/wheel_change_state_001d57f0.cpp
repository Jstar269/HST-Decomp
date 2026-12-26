/* HSTMATCH module=EBOOT.BIN start=0x001d57f0 end=0x001d61e4 symbol=FUN_001d57f0 lang=c++ rodata=0x002c6904 helpers=FUN_001d08f0@0x001d08f0-0x001d091c */
/* Reconstruction by an AI agent from the disassembly (state change from wheel_menu_input_001d2138.cpp, layout from hst/wheel_slots.h); exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/wheel_slots.h"

extern "C" {
extern char DAT_0034179c[];
extern const char DAT_002c6ed0[];   /* "ERROR: MainMenu::Resource::ChangeState():%d: unknown state.\n" */
extern int DAT_0034a104;
extern int DAT_0034a120;
extern int DAT_0034a65c;
extern PadState *DAT_002cfc8c;
int FUN_0001ea64(PadState *, unsigned *, unsigned, int, unsigned);
void FUN_000ffb3c(Rect *, bool);
void FUN_001b1c44(void *, int);
void FUN_001b3ea4(void *, float);
unsigned char FUN_001d57b0(void);
unsigned char FUN_001d57d0(void);
int FUN_002a17e0(WheelGuide *);
int FUN_002a1828(WheelGuide *);
void FUN_001d1bdc(Wheel *);
void FUN_001d1bf0(WheelPanel *);
void FUN_001d1fe0(Wheel *);
void FUN_001d2088(Wheel *);
bool FUN_001d2118(int, int);
void FUN_001d2124(WheelPanel *);
void FUN_001d2138(Wheel *);
void FUN_001d57f0(Wheel *, int, int);
void FUN_001d61e4(Rect *);
void FUN_001d6264(WheelCell *, unsigned *);
int FUN_001d9cc4(int);
void FUN_00231214(int);
void FUN_0026beb8(WheelWindows *);
void FUN_0027ff98(WheelArrow *);
void FUN_002a1a64(int, int);
static void FUN_001d08f0(...) {}
}

/* Records the previous state and runs the entry action of the new one (same as in wheel_menu_input_001d2138.cpp). */
static inline void SetState(Wheel *self, int s)
{
    self->frame = 0;
    self->prevState = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        FUN_001d2138(self);
        FUN_001d2124(self->panel);
        for (unsigned i = 0; i < 4; i++)
            FUN_001d61e4(self->arrow[i]);
        FUN_001d61e4(self->next);
        FUN_001d61e4(self->front);
        FUN_001d6264(&self->cell, 0);
        self->unk178 = 1.86f;
        self->shade->color &= 0xffffff;
        break;
    case 1:
        self->frames = 6.0f;
        if (!FUN_001d2118(self->nextCur, self->cur))
            FUN_001d2088(self);
        self->nextCur = self->cur - 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal - 1.0f;
        if (self->goal > 6.0f) {
            self->goal -= 6.0f;
            self->offset -= 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->arrowCell[0]);
        FUN_0027ff98(&self->arrowCell[2]);
        break;
    case 2:
        self->frames = 6.0f;
        if (!FUN_001d2118(self->nextCur, self->cur))
            FUN_001d2088(self);
        self->nextCur = self->cur + 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal + 1.0f;
        if (self->goal < 0.0f) {
            self->goal += 6.0f;
            self->offset += 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->arrowCell[1]);
        FUN_0027ff98(&self->arrowCell[3]);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_0034a104 = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            FUN_001d1bf0(self->panel);
        } else if (self->menu == 2) {
            FUN_0026beb8(&self->windows);
            FUN_001d1bf0(self->panel);
        } else if (self->menu == 3) {
            FUN_00231214(DAT_0034a65c);
            FUN_001d1bf0(self->panel);
        } else {
            FUN_001d1bdc(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002a1a64(FUN_001d9cc4(DAT_0034a120), 24);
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
        FUN_001d08f0(DAT_002c6ed0);
        break;
    }
}

/* Copies of the member functions that the first level of the state change has inline. */
static inline void ShowPanel(WheelPanel *panel) { panel->Show(1); }
static inline void HidePanel(WheelPanel *panel) { panel->Show(0); }
static inline void Hide(Rect *r) { FUN_000ffb3c(r, true); }
static inline void ResetCell(WheelCell *cell, const int *phase)
{
    if (phase)
        cell->phase = *phase;
    cell->time = 0;
}
static inline void StopArrow(WheelArrow *cell) { FUN_0027ff98(cell); }
static inline void StopMusic(Wheel *) { FUN_001b3ea4(DAT_0034179c, 0.25f); }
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
    FUN_000ffb3c(self->next, true);
    FUN_000ffb3c(self->front, true);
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
    if (FUN_002a17e0(&self->guide) == 0 || FUN_002a1828(&self->guide) != 0) {
        int s = self->state;
        switch (s) {
        case 5:
        case 6:
        case 3:
        case 4:
            break;
        default:
            if (s == 0 && FUN_001d57d0()) {
                FUN_001b1c44(DAT_0034179c, 3);
                if (self->menu == 0) {
                    self->entering = 1;
                    FUN_001d57f0(self, 3, 0);
                } else {
                    FUN_001d57f0(self, 5, 0);
                }
            } else if (self->state == 0 && FUN_001d57b0()) {
                if (self->menu != 0) {
                    if (self->menu != 2)
                        FUN_001b1c44(DAT_0034179c, 4);
                    self->entering = 0;
                    FUN_001d57f0(self, 3, 0);
                }
            } else if (FUN_0001ea64(DAT_002cfc8c, &self->repeatLeft, 0x80 /* LEFT */, 4, 9)) {
                FUN_001b1c44(DAT_0034179c, 1);
                FUN_001d57f0(self, 1, 0);
            } else if (FUN_0001ea64(DAT_002cfc8c, &self->repeatRight, 0x20 /* RIGHT */, 4, 9)) {
                FUN_001b1c44(DAT_0034179c, 1);
                FUN_001d57f0(self, 2, 0);
            }
            break;
        }
    }
}

/* Changes the state of the wheel menu and runs the entry action of the new state. */
extern "C" void FUN_001d57f0(Wheel *self, int state, int skipInput)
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
        DAT_0034a104 = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            ShowPanel(self->panel);
        } else if (self->menu == 2) {
            FUN_0026beb8(&self->windows);
            ShowPanel(self->panel);
        } else if (self->menu == 3) {
            FUN_00231214(DAT_0034a65c);
            ShowPanel(self->panel);
        } else {
            StopMusic(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002a1a64(FUN_001d9cc4(DAT_0034a120), 24);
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
        FUN_001d08f0(DAT_002c6ed0, state);
        break;
    }
}
