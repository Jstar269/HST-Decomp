/* HSTMATCH module=hstp_trans_main.prx start=0x00169a1c end=0x00169e54 symbol=FUN_00169a1c lang=c++ */
/* Reconstruction by an AI agent: port of loading_stage_ctor_0015d4bc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the loading stage: creates the background track object if there is none, takes the way to load from the
   kind of the next stage and starts the load, or for the save kinds the save menu. */
enum { MODE_ANY, MODE_COURT, MODE_LESSON, MODE_LOBBY, MODE_SAVE };

struct Track {
    char pad0[8];
    int speed;
    char pad1[0x14 - 0xc];
    int state;
};

struct Snd {
    char pad0[0xc];
    int vol;
    char pad1[0x52 - 0x10];
    unsigned char on;
};

struct Save {
    char pad0[0xe020];
    int base;
};

struct Self {
    void *vptr;
    char pad0[0x3c - 4];
    int mode;
    int failed;
    void *menu;
    unsigned char flag;
};

extern "C" {
extern char DAT_003b2320;
extern Self *DAT_003e973c;
extern Track *DAT_003e9738;
extern Snd *DAT_003daec4;
extern void *DAT_003ea914;
extern void *DAT_003e1a08;
extern char DAT_003eaad8;
extern Save *DAT_003ea8e8;
extern unsigned char *DAT_003e9740;
extern unsigned char DAT_003eaaf6;  /* debug switch: load nothing but the default */
extern unsigned short DAT_003eac28;
extern signed char DAT_003ea34c[];
extern int DAT_00384188;
extern float DAT_00385c58;
void FUN_0001ec44(Self *);
void *FUN_00000bcc(int);
void FUN_00166480(void *, int);
void FUN_00166888(Track *, int);
int FUN_00166e1c(Track *);
void *FUN_0019c784(void *);
void FUN_0001ef34(void *, void *);
void FUN_000648f4(Snd *, int, float);
void FUN_001c1f44(void *, int);
void FUN_001c2280(void *, float, float);
int FUN_00166ff4(Track *);
void FUN_00167c4c(Track *, int, int, int);
int FUN_0025e52c(void);
}

struct RandState {
    unsigned seed;
};

struct Rand : RandState {
    Rand(unsigned s) { seed = s; }
};

static inline int Next(RandState *state)
{
    state->seed = state->seed * 0x343fd + 0x269ec3;
    return (state->seed >> 16) & 0x7fff;
}

extern "C" Self *FUN_00169a1c(Self *self, int kind)
{
    FUN_0001ec44(self);
    self->vptr = &DAT_003b2320;
    self->menu = 0;
    DAT_003e973c = self;
    self->flag = 0;
    self->failed = 0;
    if (DAT_003e9738 == 0) {
        void *p = FUN_00000bcc(0x470);
        if (p != 0)
            FUN_00166480(p, 0);
    }
    FUN_00166888(DAT_003e9738, 1);
    switch (kind) {
    default:
        self->mode = MODE_ANY;
        break;
    case 0x2a:
        self->mode = MODE_LESSON;
        break;
    case 0x31:
        self->mode = MODE_COURT;
        break;
    case 0x35:
    case 0x44:
    case 0x57:
    case 10:
        self->mode = MODE_ANY;
        break;
    case 0x4b:
    case 0xb:
    case 0x58:
        self->mode = MODE_SAVE;
        break;
    case 0x4c:
        self->mode = MODE_LOBBY;
        break;
    }
    if (self->mode != MODE_SAVE) {
        Snd *snd = DAT_003daec4;
        snd->vol = 0;
        snd->on = 0;
    }
    int mode = self->mode;
    if (mode != MODE_SAVE && DAT_003eaaf6) {
        FUN_00167c4c(DAT_003e9738, 0, 1, 1);
        return self;
    }
    Rand rand(1);
    switch (mode) {
    case MODE_ANY:
        FUN_00167c4c(DAT_003e9738, FUN_00166ff4(DAT_003e9738), 0, 1);
        DAT_003e9738->speed = DAT_00384188;
        break;
    case MODE_COURT: {
        int n = (short)DAT_003eac28 + 0x80;
        if (FUN_0025e52c() != 0 || (DAT_003ea34c[n] != 0 && Next(&rand) % 100 >= 50))
            n = FUN_00166ff4(DAT_003e9738);
        FUN_00167c4c(DAT_003e9738, n, 0, 1);
        DAT_003e9738->speed = DAT_00384188;
        break;
    }
    case MODE_LESSON:
        FUN_00167c4c(DAT_003e9738, DAT_003eac28 < 100 ? DAT_003eac28 + 0x80 : FUN_00166ff4(DAT_003e9738), 0, 1);
        DAT_003e9738->speed = DAT_00384188;
        break;
    case MODE_LOBBY: {
        int b = DAT_003ea8e8->base;
        FUN_00167c4c(DAT_003e9738, DAT_003e9740[b + 0x51] == 0 ? b + 0x41 : b + 0x51, 0, 1);
        DAT_003e9738->speed = (int)((float)DAT_00384188 / DAT_00385c58);
        break;
    }
    case MODE_SAVE:
        if (FUN_00166e1c(DAT_003e9738) >= 0) {
            if (DAT_003ea914 == 0) {
                void *p = FUN_00000bcc(0x40);
                if (p != 0)
                    p = FUN_0019c784(p);
                self->menu = p;
                FUN_0001ef34(DAT_003e1a08, DAT_003ea914);
            }
            FUN_000648f4(DAT_003daec4, 15, 65535.0f);
            FUN_001c1f44(&DAT_003eaad8, 0);
            FUN_001c2280(&DAT_003eaad8, 0.7f, 0.5f);
        } else {
            DAT_003e9738->state = 5;
            self->failed = 1;
        }
        break;
    }
    return self;
}
