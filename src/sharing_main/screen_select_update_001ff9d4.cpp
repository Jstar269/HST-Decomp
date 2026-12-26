/* HSTMATCH module=hstp_trans_main.prx start=0x001ff9d4 end=0x001ffd6c symbol=FUN_001ff9d4 lang=c++ */
/* Reconstruction by an AI agent: port of screen_select_update_001f15d0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Bits {
    signed char b0 : 2;
    signed char b1 : 2;
    signed char b2 : 2;
    signed char b3 : 2;
};

struct Config {
    char pad[0x89];
    Bits held;
    char pad8a;
    Bits trig;
};

struct Screen {
    char pad00[0x3c];
    char sub[8];
    int started;
    char pad48[0x510 - 0x48];
    void *view;
    char pad514[0x521 - 0x514];
    unsigned char alt;
    char pad522[0x8170 - 0x522];
    int state;
    int count;
    int sel;
    int done;
};

extern "C" {
extern char DAT_003eaad8[];
extern Config *DAT_003751d4;
void FUN_00202cdc(Screen *, int);
void FUN_001f56ec(void *);
void FUN_001f592c(void *);
void FUN_001f5918(void *, int);
void FUN_001f5948(void *);
void FUN_001f5724(void *);
void FUN_001bfc3c(void *, int);
void FUN_00201c30(Screen *);
void FUN_0020a040(void *, int, int);
void FUN_002031c4(Screen *);
void FUN_00202d34(Screen *);
}

extern "C" void FUN_001ff9d4(Screen *self)
{
    if (self->started == 0) {
        if (self->alt != 0)
            self->sel = 2;
        else
            self->sel = 0;
        FUN_00202cdc(self, 0);
        FUN_001f56ec(self->view);
        FUN_001f592c(self->view);
        FUN_001f5918(self->view, 1);
        self->state = 0;
        self->count = 0;
    }
    switch (self->state) {
    case 0:
        if (++self->count > 20) {
            self->count = 0;
            self->state = 1;
            FUN_001f5918(self->view, 0);
        }
        break;
    case 1:
        if (DAT_003751d4->trig.b2 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            self->sel = 2;
            self->done = 1;
            FUN_001f5918(self->view, 1);
            FUN_00201c30(self);
        } else if (DAT_003751d4->trig.b1 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            self->done = 1;
            switch (self->sel) {
            case 0:
                self->state = 2;
                self->count = 0;
                FUN_001f5918(self->view, 1);
                FUN_001f5948(self->view);
                break;
            case 1:
                self->state = 3;
                self->count = 0;
                FUN_001f5918(self->view, 1);
                FUN_001f5948(self->view);
                break;
            case 2:
                self->state = 3;
                self->count = 0;
                FUN_001f5918(self->view, 1);
                FUN_001f5948(self->view);
                break;
            }
        } else if (DAT_003751d4->held.b0 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 1);
            if (--self->sel < 0)
                self->sel = 2;
            FUN_001f5724(self->view);
        } else if (DAT_003751d4->held.b2 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 1);
            if (++self->sel >= 3)
                self->sel = 0;
            FUN_001f5724(self->view);
        }
        break;
    case 2:
        if (++self->count > 30)
            FUN_0020a040(self->sub, 19, 1);
        break;
    case 3:
        if (++self->count > 30)
            FUN_00201c30(self);
        break;
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
}
