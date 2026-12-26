/* HSTMATCH module=hstp_trans_main.prx start=0x001885a8 end=0x001888f8 symbol=FUN_001885a8 lang=c++ */
/* Reconstruction by an AI agent: port of step_state_machine_0017beb4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: in the arm of state 4 the owner's index and the two parts are read through inlines that take a const reference. */
/* Advances a step's state machine by one state: takes over the requested state, restarts the animation of the step and of its two parts, and returns the state reached or 0. */
struct Sub {
    virtual void m0();
    virtual void m1();
};
struct Owner {
    char pad[0x1b4];
    int idx;
};
struct Rec {
    char pad[0x24];
    unsigned char f24;
};
struct Part {
    char pad[0x108];
    float f108;
};
struct Self {
    volatile int cur;
    volatile int next;
    char pad8[8];
    Sub sub;
    char pad14[0x60 - 0x14];
    Owner *owner;
    char pad64[0x68 - 0x64];
    Part *objA;
    char pad6c[0x74 - 0x6c];
    Part *objB;
};
extern "C" {
int FUN_0020d144(int, int);
int FUN_001889f8(int, int);
void FUN_00095448(float, Sub *);
void FUN_00093d10(float, Sub *, int, int, int);
void FUN_00095714(Sub *, float, int);
void FUN_00213d18(float, Part *, int, int);
unsigned char *FUN_00177d4c();
void FUN_00058250(Part *, int, int);
void FUN_001782a8(int);
Rec *FUN_0019fc84(int);
}

static inline int Value(const int &v) { return v; }
static inline Part *ValueP(Part *const &v) { return v; }

static inline void Tail(Self *s, int idx, int mode)
{
    Part *a = s->objA;
    Part *b = s->objB;
    int flag = 0;
    unsigned char *tab = FUN_00177d4c();
    int c;
    if (idx >= 0 && idx < 15) {
        c = tab[idx + 0x1025];
    } else {
        c = 1;
    }
    if (c == 2) {
        flag = 1;
    }
    if (a != 0) {
        FUN_00058250(a, mode, flag);
    }
    if (b != 0) {
        FUN_00058250(b, mode, flag);
    }
    Sub *p = &s->sub;
    p->m1();
}

extern "C" int FUN_001885a8(Self *self, int idx, int idx2, Self *other, int p5, int p6)
{
    int state = self->next;
    int ret = 0;
    if (state != 0) {
        switch (state) {
        case 1:
        case 2:
        case 3:
        case 5:
            self->cur = self->next;
            self->next = 0;
            ret = self->cur;
            if (FUN_0020d144(p5, idx) == 0) {
                int oi = self->owner->idx;
                Rec *r = FUN_0019fc84(oi);
                int mode;
                if (r->f24 == 0) {
                    mode = 4;
                } else {
                    mode = 2;
                }
                if (FUN_001889f8(p6, mode) != 0) {
                    float fv = -1.0f;
                    FUN_00095448(1.0f, &self->sub);
                    FUN_00093d10(-1.0f, &self->sub, mode, 1, 0);
                    if (idx != idx2) {
                        if (self->cur == other->cur) {
                            if (other->objA != 0) {
                                fv = other->objA->f108;
                            } else {
                                fv = 0.0f;
                            }
                            FUN_00095714(&self->sub, fv, -1);
                        }
                    }
                    FUN_00213d18(fv, self->objB, mode, 1);
                    Tail(self, oi, mode);
                }
            }
            break;
        case 4:
            if (FUN_0020d144(p5, idx) == 0) {
                if (FUN_001889f8(p6, 1) != 0) {
                    int flag;
                    Part *b;
                    Part *a;
                    int oi;
                    oi = self->owner->idx;
                    FUN_00095448(1.0f, &self->sub);
                    FUN_00093d10(-1.0f, &self->sub, 1, 0, 0);
                    FUN_00213d18(-1.0f, self->objB, 1, 0);
                    a = ValueP(self->objA);
                    b = ValueP(self->objB);
                    flag = 0;
                    unsigned char *tab = FUN_00177d4c();
                    int c;
                    if (Value(oi) >= 0 && oi < 15) {
                        c = tab[Value(oi) + 0x1025];
                    } else {
                        c = 1;
                    }
                    if (c == 2) {
                        flag = 1;
                    }
                    if (a != 0) {
                        FUN_00058250(a, 1, flag);
                    }
                    if (b != 0) {
                        FUN_00058250(b, 1, flag);
                    }
                    Sub *p = &self->sub;
                    p->m1();
                }
                self->cur = self->next;
                self->next = 0;
                if (self->owner != 0) {
                    FUN_001782a8(self->owner->idx);
                }
                ret = self->cur;
            }
            break;
        default:
            self->cur = state;
            self->next = 0;
            ret = self->cur;
            break;
        }
    }
    return ret;
}
