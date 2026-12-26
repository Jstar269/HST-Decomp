/* HSTMATCH module=EBOOT.BIN start=0x001ecbc4 end=0x001ed06c symbol=FUN_001ecbc4 lang=c++ rodata=0x002c8dac */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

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
extern Game *DAT_003386b0;
extern unsigned char DAT_003386b8;
extern Config *DAT_002cfc8c;
extern void *DAT_00338c20;
extern void *DAT_003415ac;
extern Fader *DAT_00331b84;
extern char DAT_0034179c[];
void FUN_001ec564(PrizeMenu *, int, int);
Record *FUN_000fb810(void *);
void FUN_00103628(void *, int);
int FUN_001155c0(void *);
int FUN_001156d4(void *);
void FUN_001eca5c(PrizeMenu *);
void FUN_00063750(Fader *);
void FUN_001fc718(Record *, int);
void FUN_001b1c44(void *, int);
void FUN_001ebc5c(Pane *, int, int);
}

/* One frame of the prize menu: the waiting states first, then the buttons, then the panes. */
extern "C" void FUN_001ecbc4(PrizeMenu *self)
{
    if (DAT_003386b0 != 0 && (DAT_003386b0->mode == 9 || DAT_003386b0->mode == 2)) {
        if (DAT_002cfc8c->held.b3 == 0 && self->state == MENU_IDLE)
            FUN_001ec564(self, MENU_LEAVE, 0);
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
        if (FUN_000fb810(DAT_00338c20)->state == 5)
            FUN_001ec564(self, MENU_IDLE, 0);
        break;
    case MENU_SAVE_WAIT:
        if (--self->wait <= 0) {
            FUN_00103628(DAT_003415ac, 1);
            FUN_001ec564(self, MENU_SAVE_FADE, 0);
        }
        return;
    case MENU_OUT:
    case MENU_SAVE_OUT:
        if (FUN_001155c0(DAT_003415ac)) {
            FUN_00103628(DAT_003415ac, 1);
            FUN_001eca5c(self);
            if (FUN_001156d4(DAT_003415ac) == 0) {
                if (self->state == MENU_SAVE_OUT)
                    FUN_001ec564(self, MENU_SAVE_WAIT, 0);
                else
                    FUN_001ec564(self, MENU_FADE, 0);
            } else {
                if (self->state == MENU_SAVE_OUT)
                    FUN_001ec564(self, self->hasSave ? MENU_ASK : MENU_LEAVE, 1);
                else
                    FUN_001ec564(self, self->hasSave ? MENU_ASK : MENU_IDLE, 1);
            }
        }
        return;
    case MENU_FADE:
    case MENU_SAVE_FADE:
        if (DAT_00331b84->value == 0.0f)
            FUN_001ec564(self, MENU_FADED, 0);
        FUN_00063750(DAT_00331b84);
        return;
    }
    if (DAT_003386b0->lock == 0) {
        if (DAT_002cfc8c->held.b3 == 0) {
            switch (self->state) {
            case MENU_BUSY:
            case MENU_CHECK:
                FUN_001fc718(FUN_000fb810(DAT_00338c20), 5);
            case MENU_IDLE:
                FUN_001b1c44(DAT_0034179c, 12);
                FUN_001ec564(self, MENU_LEAVE, 0);
                break;
            }
        } else if (DAT_002cfc8c->trig.b2 == 0 && self->state == MENU_IDLE) {
            FUN_001b1c44(DAT_0034179c, 12);
            FUN_001ec564(self, MENU_LEAVE, 0);
        } else if (DAT_002cfc8c->trig.b1 == 0 && self->canBack && self->state == MENU_ASK) {
            FUN_001b1c44(DAT_0034179c, 12);
            FUN_001ec564(self, MENU_LEAVE, 0);
        } else if (DAT_002cfc8c->trig.b3 == 0 && self->state < 2) {
            if (self->onePage == 0) {
                self->page = (self->page + 1) % 3;
                int on = 1;
                if (self->page == 0 && self->hasSave == 0)
                    on = 0;
                FUN_001ebc5c(self->view, on, self->page);
                FUN_001b1c44(DAT_0034179c, 6);
            }
        } else if (DAT_002cfc8c->held.b0 == 0 && self->state < 2) {
            FUN_001b1c44(DAT_0034179c, 3);
            FUN_001ec564(self, DAT_003386b8 ? MENU_SAVE_OUT : MENU_OUT, 0);
        }
    }
    self->view->Update();
    self->text->Update();
    self->extra->pane->Update();
}
