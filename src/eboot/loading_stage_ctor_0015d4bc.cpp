/* HSTMATCH module=EBOOT.BIN start=0x0015d4bc end=0x0015d8b8 symbol=FUN_0015d4bc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern char DAT_00309054;
extern Self *DAT_003403fc;
extern Track *DAT_003403f8;
extern Snd *DAT_00331b84;
extern void *DAT_003415d4;
extern void *DAT_003386c8;
extern char DAT_0034179c;
extern Save *DAT_003415a8;
extern unsigned char *DAT_00340400;
extern unsigned short DAT_003418f0;
extern signed char DAT_0034100c[];
extern int DAT_002dcc20;
extern float DAT_002de69c;
void FUN_0001f06c(Self *);
void *FUN_00000bcc(int);
void FUN_00159f08(void *, int);
void FUN_0015a2b0(Track *, int);
int FUN_0015a844(Track *);
void *FUN_0018ff74(void *);
void FUN_0001f21c(void *, void *);
void FUN_00063a30(Snd *, int, float);
void FUN_001b3ce8(void *, int);
void FUN_001b413c(void *, float, float);
int FUN_0015aa1c(Track *);
void FUN_0015b6a4(Track *, int, int, int);
int FUN_0024e2f4(void);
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

extern "C" Self *FUN_0015d4bc(Self *self, int kind)
{
    FUN_0001f06c(self);
    self->vptr = &DAT_00309054;
    self->menu = 0;
    DAT_003403fc = self;
    self->flag = 0;
    self->failed = 0;
    if (DAT_003403f8 == 0) {
        void *p = FUN_00000bcc(0x470);
        if (p != 0)
            FUN_00159f08(p, 0);
    }
    FUN_0015a2b0(DAT_003403f8, 1);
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
        Snd *snd = DAT_00331b84;
        snd->vol = 0;
        snd->on = 0;
    }
    Rand rand(1);
    switch (self->mode) {
    case MODE_ANY:
        FUN_0015b6a4(DAT_003403f8, FUN_0015aa1c(DAT_003403f8), 0, 1);
        DAT_003403f8->speed = DAT_002dcc20;
        break;
    case MODE_COURT: {
        int n = (short)DAT_003418f0 + 0x80;
        if (FUN_0024e2f4() != 0 || (DAT_0034100c[n] != 0 && Next(&rand) % 100 >= 50))
            n = FUN_0015aa1c(DAT_003403f8);
        FUN_0015b6a4(DAT_003403f8, n, 0, 1);
        DAT_003403f8->speed = DAT_002dcc20;
        break;
    }
    case MODE_LESSON:
        FUN_0015b6a4(DAT_003403f8, DAT_003418f0 < 100 ? DAT_003418f0 + 0x80 : FUN_0015aa1c(DAT_003403f8), 0, 1);
        DAT_003403f8->speed = DAT_002dcc20;
        break;
    case MODE_LOBBY: {
        int b = DAT_003415a8->base;
        FUN_0015b6a4(DAT_003403f8, DAT_00340400[b + 0x51] == 0 ? b + 0x41 : b + 0x51, 0, 1);
        DAT_003403f8->speed = (int)((float)DAT_002dcc20 / DAT_002de69c);
        break;
    }
    case MODE_SAVE:
        if (FUN_0015a844(DAT_003403f8) >= 0) {
            if (DAT_003415d4 == 0) {
                void *p = FUN_00000bcc(0x40);
                if (p != 0)
                    p = FUN_0018ff74(p);
                self->menu = p;
                FUN_0001f21c(DAT_003386c8, DAT_003415d4);
            }
            FUN_00063a30(DAT_00331b84, 15, 65535.0f);
            FUN_001b3ce8(&DAT_0034179c, 0);
            FUN_001b413c(&DAT_0034179c, 0.7f, 0.5f);
        } else {
            DAT_003403f8->state = 5;
            self->failed = 1;
        }
        break;
    }
    return self;
}
