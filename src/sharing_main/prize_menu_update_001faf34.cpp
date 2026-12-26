/* HSTMATCH module=hstp_trans_main.prx start=0x001faf34 end=0x001fb3dc symbol=FUN_001faf34 lang=c++ rodata=0x002d91ec */
/* Reconstruction by an AI agent: port of prize_menu_update_001ecbc4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

/* Pad state of the frame: four two-bit fields per byte, 0 when the button counts as pressed. */
struct Bits {
    signed char b0 : 2;
    signed char b1 : 2;
    signed char b2 : 2;
    signed char b3 : 2;
};

struct Config {
    char pad00[0x88];
    Bits held;     /* 0x88 */
    char pad89[2];
    Bits trig;     /* 0x8b */
};

struct Game {
    char pad00[0x3c];
    int mode;           /* 0x3c */
    char pad40[0x4c - 0x40];
    unsigned char lock; /* 0x4c no input is read while set */
};

struct Pane {
    virtual void d0();
    virtual void d1();
    virtual void Update();
};

struct PaneSlot {
    Pane *pane;
};

struct Fader {
    char pad00[0xc];
    float value; /* 0x0c */
};

struct Record {
    char pad00[0x4c];
    int state;   /* 0x4c */
};

struct PrizeMenu {
    Pane *view;             /* 0x00 */
    Pane *text;             /* 0x04 */
    PaneSlot *extra;        /* 0x08 */
    unsigned int state;     /* 0x0c */
    int page;               /* 0x10 */
    int unk14;
    int wait;               /* 0x18 */
    unsigned char hasSave;  /* 0x1c */
    unsigned char canBack;  /* 0x1d */
    unsigned char onePage;  /* 0x1e */
};

enum {
    MENU_IDLE = 0,
    MENU_ASK = 1,
    MENU_BUSY = 3,
    MENU_CHECK = 4,
    MENU_OUT = 5,
    MENU_FADE = 6,
    MENU_FADED = 7,
    MENU_SAVE_OUT = 8,
    MENU_SAVE_WAIT = 9,
    MENU_SAVE_FADE = 10,
    MENU_LEAVE = 11
};

extern "C" {
extern Game *DAT_003e19f0;
extern unsigned char DAT_003e19f8;
extern Config *DAT_003751d4;
extern void *DAT_003e1f60;
extern void *DAT_003ea8ec;
extern Fader *DAT_003daec4;
extern char DAT_003eaad8[];
void FUN_001fa8a4(PrizeMenu *, int, int);
Record *FUN_00100f4c(void *);
void FUN_00108f54(void *, int);
int FUN_001204dc(void *);
int FUN_001205f0(void *);
void FUN_001fadcc(PrizeMenu *);
void FUN_00064614(Fader *);
void FUN_0020ae30(Record *, int);
void FUN_001bfc3c(void *, int);
void FUN_001f9f68(Pane *, int, int);
}

/* One frame of the prize menu: the waiting states first, then the buttons, then the panes. */
extern "C" void FUN_001faf34(PrizeMenu *self)
{
    if (DAT_003e19f0 != 0 && (DAT_003e19f0->mode == 9 || DAT_003e19f0->mode == 2)) {
        if (DAT_003751d4->held.b3 == 0 && self->state == MENU_IDLE)
            FUN_001fa8a4(self, MENU_LEAVE, 0);
        return;
    }
    switch (self->state) {
    case MENU_IDLE:
    case MENU_ASK:
    case 2:
    case MENU_BUSY:
    case MENU_FADED:
        break;
    case MENU_CHECK:
        if (FUN_00100f4c(DAT_003e1f60)->state == 5)
            FUN_001fa8a4(self, MENU_IDLE, 0);
        break;
    case MENU_SAVE_WAIT:
        if (--self->wait <= 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            FUN_001fa8a4(self, MENU_SAVE_FADE, 0);
        }
        return;
    case MENU_OUT:
    case MENU_SAVE_OUT:
        if (FUN_001204dc(DAT_003ea8ec)) {
            FUN_00108f54(DAT_003ea8ec, 1);
            FUN_001fadcc(self);
            if (FUN_001205f0(DAT_003ea8ec) == 0) {
                if (self->state == MENU_SAVE_OUT)
                    FUN_001fa8a4(self, MENU_SAVE_WAIT, 0);
                else
                    FUN_001fa8a4(self, MENU_FADE, 0);
            } else {
                if (self->state == MENU_SAVE_OUT)
                    FUN_001fa8a4(self, self->hasSave ? MENU_ASK : MENU_LEAVE, 1);
                else
                    FUN_001fa8a4(self, self->hasSave ? MENU_ASK : MENU_IDLE, 1);
            }
        }
        return;
    case MENU_FADE:
    case MENU_SAVE_FADE:
        if (DAT_003daec4->value == 0.0f)
            FUN_001fa8a4(self, MENU_FADED, 0);
        FUN_00064614(DAT_003daec4);
        return;
    }
    if (DAT_003e19f0->lock == 0) {
        if (DAT_003751d4->held.b3 == 0) {
            switch (self->state) {
            case MENU_BUSY:
            case MENU_CHECK:
                FUN_0020ae30(FUN_00100f4c(DAT_003e1f60), 5);
            case MENU_IDLE:
                FUN_001bfc3c(DAT_003eaad8, 12);
                FUN_001fa8a4(self, MENU_LEAVE, 0);
                break;
            }
        } else if (DAT_003751d4->trig.b2 == 0 && self->state == MENU_IDLE) {
            FUN_001bfc3c(DAT_003eaad8, 12);
            FUN_001fa8a4(self, MENU_LEAVE, 0);
        } else if (DAT_003751d4->trig.b1 == 0 && self->canBack && self->state == MENU_ASK) {
            FUN_001bfc3c(DAT_003eaad8, 12);
            FUN_001fa8a4(self, MENU_LEAVE, 0);
        } else if (DAT_003751d4->trig.b3 == 0 && self->state < 2) {
            if (self->onePage == 0) {
                self->page = (self->page + 1) % 3;
                int on = 1;
                if (self->page == 0 && self->hasSave == 0)
                    on = 0;
                FUN_001f9f68(self->view, on, self->page);
                FUN_001bfc3c(DAT_003eaad8, 6);
            }
        } else if (DAT_003751d4->held.b0 == 0 && self->state < 2) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            FUN_001fa8a4(self, DAT_003e19f8 ? MENU_SAVE_OUT : MENU_OUT, 0);
        }
    }
    self->view->Update();
    self->text->Update();
    self->extra->pane->Update();
}
