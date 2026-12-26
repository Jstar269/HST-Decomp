/* HSTMATCH module=EBOOT.BIN start=0x001f1968 end=0x001f1e24 symbol=FUN_001f1968 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, after its neighbour screen_select_update_001f15d0.cpp; exact match verified; names and types await human review. */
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
extern char DAT_0034179c[];
extern const int DAT_002ee860;
extern Config *DAT_002cfc8c;
void FUN_001a5bcc(ChoiceVec *, unsigned, const int &, Tag);
void FUN_001f474c(Screen *, int);
void FUN_001e7770(void *);
void FUN_001e7714(void *);
void FUN_001e7af4(void *, int);
void FUN_001e7b08(void *);
void FUN_001e77f0(void *);
void FUN_0024f714(int);
void FUN_001f98f0(Screen *);
void FUN_001b1c44(void *, int);
void FUN_001f3770(Screen *);
void FUN_001fb928(void *, int, int);
void FUN_001f4bfc(Screen *);
void FUN_001f47a4(Screen *);
}

extern "C" void FUN_001f1968(Screen *self)
{
    if (self->started == 0) {
        if (self->choices.size == 0) {
            FUN_001a5bcc(&self->choices, 3, DAT_002ee860, Tag());
            self->choices[0] = 0;
            self->choices[1] = 1;
            self->choices[2] = 2;
            if (self->unk8180 != 0)
                self->sel = 0;
            else
                self->sel = 1;
        }
        FUN_001f474c(self, 0);
        FUN_001e7770(self->view);
        FUN_001e7714(self->view);
        FUN_001e7af4(self->view, 1);
        self->state = 0;
        self->count = 0;
        self->unk8180 = 0;
    }
    switch (self->state) {
    case 0:
        if (++self->count > 20) {
            self->count = 0;
            self->state = 1;
            FUN_001e7af4(self->view, 0);
        }
        break;
    case 1:
        if (DAT_002cfc8c->trig.b2 == 0) {
            FUN_001b1c44(DAT_0034179c, 4);
            for (int i = 0; i < self->choices.Size(); i++) {
                if (self->choices[i] == 2) {
                    self->sel = i;
                    break;
                }
            }
            self->done = 2;
            FUN_001e7af4(self->view, 1);
            FUN_001f3770(self);
        } else if (DAT_002cfc8c->trig.b1 == 0) {
            FUN_001b1c44(DAT_0034179c, 3);
            self->done = 2;
            switch (self->choices[self->sel]) {
            case 0:
                self->state = 2;
                self->count = 0;
                self->unk8180 = 1;
                FUN_001e7af4(self->view, 1);
                FUN_001e7b08(self->view);
                FUN_0024f714(1);
                FUN_001f98f0(self);
                break;
            case 1:
                self->state = 2;
                self->count = 0;
                FUN_001e7af4(self->view, 1);
                FUN_001e7b08(self->view);
                FUN_0024f714(0);
                break;
            case 2:
                self->state = 3;
                self->count = 0;
                FUN_001e7af4(self->view, 1);
                FUN_001e7b08(self->view);
                break;
            }
        } else if (DAT_002cfc8c->held.b0 == 0) {
            FUN_001b1c44(DAT_0034179c, 1);
            if (--self->sel < 0)
                self->sel = self->choices.size - 1;
            FUN_001e77f0(self->view);
        } else if (DAT_002cfc8c->held.b2 == 0) {
            FUN_001b1c44(DAT_0034179c, 1);
            if (++self->sel >= self->choices.size)
                self->sel = 0;
            FUN_001e77f0(self->view);
        }
        break;
    case 2:
        if (++self->count > 30)
            FUN_001fb928(self->sub, 19, 1);
        break;
    case 3:
        if (++self->count > 30)
            FUN_001f3770(self);
        break;
    }
    FUN_001f4bfc(self);
    FUN_001f47a4(self);
}
