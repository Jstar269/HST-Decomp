/* HSTMATCH module=hstp_trans_main.prx start=0x00204708 end=0x00204b00 symbol=FUN_00204708 lang=c++ */
/* Reconstruction by an AI agent: port of hole_advance_001f6108.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003963d4[];
extern const char DAT_00396950[];
extern const char DAT_00396428[];
extern "C" void FUN_001fbc18(const char *, ...);
struct Course {
    unsigned char holes;
    char pad[288 - 1];
};

struct Stats {
    char pad[0x1054];
    int hole;
    char pad1058[0x33fc - 0x1058];
    int tries;
};

struct Round {
    char pad0[0x3d4];
    int course;
    char pad3d8[0x521 - 0x3d8];
    unsigned char online;
    char pad522[0x58f - 0x522];
    unsigned char locked;
    char pad590[0x599 - 0x590];
    unsigned char changed;
    char pad59a[0x103c - 0x59a];
    int cur;
    int next;
    int prev;
    unsigned char back;
    char pad1049[0x1050 - 0x1049];
    unsigned char fwd;
    unsigned char skip;
    char pad1052[2];
    char holes[4];
};

extern "C" {
extern Course DAT_003eab6c[];
extern int DAT_003f39a8;
extern char DAT_00396944[];
extern char DAT_00396960[];
extern char DAT_00396974[];
extern const int DAT_00396934;
extern const int DAT_00396938;
extern const int DAT_0039693c;
extern const int DAT_00396940;
Stats *FUN_00177d4c(void);
int FUN_000663b8(void *, const char *);
int FUN_00066038(void *, int, int);
void *FUN_0025e29c(void);
int FUN_0025e4a0(void *, int, int);
int FUN_0025e520(void);
int FUN_0025e508(void);
int FUN_0025e514(void);
}

inline int Clamp(int v, int lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

extern "C" void FUN_00204708(Round *self, int force)
{
    self->fwd = 0;
    self->skip = 0;
    int h = FUN_00177d4c()->hole;
    self->cur = h;
    self->next = h;
    int base = FUN_000663b8(self->holes, DAT_00396944);
    if (!(base >= 0)) { FUN_001fbc18(DAT_003963d4, DAT_00396950, DAT_00396428, 5837); for (;;) {} }
    int typeA = FUN_00066038(self->holes, base + self->cur, 1);
    int typeB = FUN_00066038(self->holes, base + self->cur, 2);
    int last = DAT_003eab6c[self->course].holes;
    bool ok = true;
    for (int i = 0; i < 15; i++) {
        int st = FUN_0025e4a0(FUN_0025e29c(), 1, i);
        if (DAT_003f39a8 == 49 && (unsigned char)FUN_0025e520() == 1 && FUN_0025e508() == i && FUN_0025e514() == 3) {
            if (self->online == 0) {
                ok = false;
                FUN_001fbc18(DAT_00396960);
            }
        } else if (st != 15) {
            ok = false;
            FUN_001fbc18(DAT_00396974, 1, i, st);
        }
    }
    int go = self->online;
    if (force) {
        if (self->locked)
            go = 0;
        else
            go = 1;
    }
    if (go) {
        if (self->cur < last)
            self->fwd = 1;
        if (force)
            self->fwd = 1;
        switch (typeA) {
        case 1:
            if (self->fwd)
                self->next = self->cur + 1;
            break;
        case 2:
            if (self->fwd) {
                if (FUN_00177d4c()->tries + 1 >= 5)
                    self->next = self->cur + 1;
            }
            break;
        case 3:
            break;
        }
        if (ok)
            self->next = 16;
        self->next = Clamp(self->next, DAT_00396934, DAT_00396938);
    } else {
        switch (typeB) {
        case 1: {
            int lt = self->cur < last;
            unsigned char back = 0;
            if (!lt)
                back = 1;
            if (force)
                back = true;
            if (back)
                self->next = self->cur - 1;
            break;
        }
        }
    }
    self->next = Clamp(self->next, DAT_0039693c, DAT_00396940);
    self->prev = self->cur;
    if (self->next != self->cur)
        self->changed = 1;
    if (self->next < self->cur)
        self->back = 1;
    else
        self->back = 0;
    if (self->cur < self->next) {
        if (FUN_00066038(self->holes, base + self->next, 1) == 2)
            self->skip = 1;
    }
    if (force) {
        self->changed = 1;
        self->back = 0;
    }
}
