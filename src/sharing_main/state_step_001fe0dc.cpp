/* HSTMATCH module=hstp_trans_main.prx start=0x001fe0dc end=0x001fe4cc symbol=FUN_001fe0dc lang=c++ */
/* Reconstruction by an AI agent: port of state_step_001efcd8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Pad {                /* DAT_003751d4 */
    char pad0[0x8b];
    signed char b0 : 2;     /* 0x8b bits 0-1 */
    signed char b1 : 2;     /* 0x8b bits 2-3 */
};

struct Owner {
    char pad[0x90];
    void *f90;
};

struct Self {
    char pad0[0x44];
    int f44;
    char pad48[0x3c4 - 0x48];
    int f3c4;
    char pad3c8[0x510 - 0x3c8];
    void *f510;
    char pad514[0x584 - 0x514];
    Owner *f584;
    char pad588[0x58c - 0x588];
    unsigned char f58c;
    char pad58d[0x5b8 - 0x58d];
    int f5b8;
    char pad5bc[0x5dc - 0x5bc];
    int state;
    int counter;
    char pad5e4[0x5ec - 0x5e4];
    float f5ec;
    float f5f0;
    unsigned char f5f4;
    unsigned char f5f5;
};

extern "C" {
extern Pad *DAT_003751d4;
extern int DAT_003967d0;
extern int DAT_003967d4;
extern char DAT_003967d8[];
extern char DAT_003eaad8[];

int FUN_00066a84(void *, char *, int);
void FUN_001bfc3c(char *, int);
int FUN_001c0bb0(char *, int);
void FUN_001eec00(void *, int);
void FUN_001f0b34(void *);
void FUN_001f0be4(void *);
void FUN_001f36f4(void *, int);
void FUN_001f373c(void *, unsigned char);
void FUN_001f3b70(void *);
void FUN_001f3be8(void *);
void FUN_001f3bf0(void *);
void FUN_00201c30(Self *);
void FUN_00202bac(Self *, int);
void FUN_00202c44(Self *, int);
void FUN_00202cdc(Self *, int);
void FUN_00202d34(Self *);
void FUN_002031c4(Self *);
void FUN_002034e0(Self *, int);
void FUN_00207a48(Self *);
void FUN_00207a94(Self *);
void FUN_00207b5c(Self *);
void FUN_00207b64(Self *);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline bool Pressed(Self *self)
{
    if (self->f58c != 0)
        return false;
    return DAT_003751d4->b1 == 0;
}

extern "C" void FUN_001fe0dc(Self *self)
{
    if (self->f44 == 0) {
        self->state = 0;
        self->counter = 0;
        FUN_00207a48(self);
        self->f5f0 = self->f5ec;
        FUN_00202cdc(self, 0);
        FUN_001eec00(self->f510, 2);
        FUN_001f0be4(self->f510);
        FUN_001f36f4(self->f510, 0);
        FUN_001f3bf0(self->f510);
    }
    switch (self->state) {
    case 0:
        if (++self->counter > 40) {
            FUN_001bfc3c(DAT_003eaad8, 8);
            self->state = 1;
            self->counter = 0;
            FUN_001f373c(self->f510, 0);
        }
        break;
    case 1:
        if (++self->counter > 25) {
            FUN_001bfc3c(DAT_003eaad8, 8);
            self->state++;
            self->counter = 0;
            FUN_001f373c(self->f510, 0);
        } else if (Pressed(self)) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            self->state = 3;
            self->counter = 0;
        }
        break;
    case 2:
        if (++self->counter > 25) {
            FUN_001bfc3c(DAT_003eaad8, 8);
            self->state++;
            self->counter = 0;
        } else if (Pressed(self)) {
            FUN_001bfc3c(DAT_003eaad8, 3);
            self->state = 3;
            self->counter = 0;
            FUN_001f373c(self->f510, 0);
        }
        break;
    case 3:
        self->state++;
        self->counter = 0;
        if (self->f5f4 != 0) {
            if (self->f5f5 != 0) {
                self->f5b8 = FUN_001c0bb0(DAT_003eaad8, 14);
                FUN_00202c44(self, 0);
                FUN_001f3b70(self->f510);
                FUN_00207a94(self);
            } else {
                self->f5b8 = FUN_001c0bb0(DAT_003eaad8, 15);
                FUN_00202bac(self, 0);
                FUN_002034e0(self, self->f3c4);
                FUN_00207b5c(self);
            }
        }
        FUN_001f373c(self->f510, self->f5f4);
        break;
    case 4: {
        ++self->counter;
        int c = Clamp(self->counter, DAT_003967d0, DAT_003967d4);
        self->counter = c;
        if (c == FUN_00066a84(self->f584->f90, DAT_003967d8, 1)) {
            if (self->f5f4 != 0 && self->f5f5 != 0)
                FUN_001f3be8(self->f510);
        }
        if (self->counter == 10)
            FUN_001f0b34(self->f510);
        if (self->counter > 10) {
            if (Pressed(self)) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_00207a48(self);
                FUN_00207b64(self);
                FUN_00201c30(self);
            }
        }
        break;
    }
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
}
