/* HSTMATCH module=hstp_trans_main.prx start=0x001ffd6c end=0x00200228 symbol=FUN_001ffd6c lang=c++ */
/* Reconstruction by an AI agent: port of screen_choice_update_001f1968.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

struct Tag {};

/* vector<int>: the row of choices, each entry one of the three actions below */
struct ChoiceVec {
    int *data;
    unsigned size;
    unsigned cap;
    unsigned Size() const { return size; }
    int &operator[](unsigned i) { return data[i]; }
};

struct Screen {
    char pad00[0x3c];
    char sub[8];
    int started;
    char pad48[0x510 - 0x48];
    void *view;
    char pad514[0x8170 - 0x514];
    int state;
    int count;
    int sel;
    int done;
    unsigned char unk8180;
    char pad8181[3];
    ChoiceVec choices;
};

extern "C" {
extern char DAT_003eaad8[];
extern const int DAT_00396808;
extern Config *DAT_003751d4;
void FUN_001b3198(ChoiceVec *, unsigned, const int &, Tag);
void FUN_00202cdc(Screen *, int);
void FUN_001f5988(void *);
void FUN_001f592c(void *);
void FUN_001f5d0c(void *, int);
void FUN_001f5d20(void *);
void FUN_001f5a08(void *);
void FUN_0025fa68(int);
void FUN_00207fa8(Screen *);
void FUN_001bfc3c(void *, int);
void FUN_00201c30(Screen *);
void FUN_0020a040(void *, int, int);
void FUN_002031c4(Screen *);
void FUN_00202d34(Screen *);
}

extern "C" void FUN_001ffd6c(Screen *self)
{
    if (self->started == 0) {
        if (self->choices.size == 0) {
            FUN_001b3198(&self->choices, 3, DAT_00396808, Tag());
            self->choices[0] = 0;
            self->choices[1] = 1;
            self->choices[2] = 2;
            if (self->unk8180 != 0)
                self->sel = 0;
            else
                self->sel = 1;
        }
        FUN_00202cdc(self, 0);
        FUN_001f5988(self->view);
        FUN_001f592c(self->view);
        FUN_001f5d0c(self->view, 1);
        self->state = 0;
        self->count = 0;
        self->unk8180 = 0;
    }
    switch (self->state) {
    case 0:
        if (++self->count > 20) {
            self->count = 0;
            self->state = 1;
            FUN_001f5d0c(self->view, 0);
        }
        break;
    case 1:
        if (DAT_003751d4->trig.b2 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 4);
            for (int i = 0; i < self->choices.Size(); i++) {
                if (self->choices[i] == 2) {
                    self->sel = i;
                    break;
                }
            }
            self->done = 2;
            FUN_001f5d0c(self->view, 1);
            FUN_00201c30(self);
        } else if (DAT_003751d4->trig.b1 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            self->done = 2;
            switch (self->choices[self->sel]) {
            case 0:
                self->state = 2;
                self->count = 0;
                self->unk8180 = 1;
                FUN_001f5d0c(self->view, 1);
                FUN_001f5d20(self->view);
                FUN_0025fa68(1);
                FUN_00207fa8(self);
                break;
            case 1:
                self->state = 2;
                self->count = 0;
                FUN_001f5d0c(self->view, 1);
                FUN_001f5d20(self->view);
                FUN_0025fa68(0);
                break;
            case 2:
                self->state = 3;
                self->count = 0;
                FUN_001f5d0c(self->view, 1);
                FUN_001f5d20(self->view);
                break;
            }
        } else if (DAT_003751d4->held.b0 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 1);
            if (--self->sel < 0)
                self->sel = self->choices.size - 1;
            FUN_001f5a08(self->view);
        } else if (DAT_003751d4->held.b2 == 0) {
            FUN_001bfc3c(DAT_003eaad8, 1);
            if (++self->sel >= self->choices.size)
                self->sel = 0;
            FUN_001f5a08(self->view);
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
