/* HSTMATCH module=hstp_trans_main.prx start=0x001f9c3c end=0x001f9f68 symbol=FUN_001f9c3c lang=c++ */
/* Reconstruction by an AI agent: port of panel_sync_001eb960.cpp from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the number of sets is read through a getter instead of a cast; exact match verified; names and types await human review. */
extern const char DAT_002d9270[];
extern const char DAT_002d924c[];
extern const char DAT_002d9244[];
extern "C" void FUN_001f6e3c(const char *, ...);
struct Game {
    char pad0[0xb4];
    int numSets;            /* 0xb4 */
    int fb8[2];             /* 0xb8 */
    char padc0[0xd8 - 0xc0];
    int fd8[2][6];          /* 0xd8 */
    int NumSets() const { return numSets; }
};

struct Panel {
    char pad0[0x9c];
    void *f9c[2];           /* 0x9c */
    void *fa4[2];           /* 0xa4 */
    char padac[0xe0 - 0xac];
    int fe0;                /* 0xe0 */
    int fe4[2];             /* 0xe4 */
    int fec[2][6];          /* 0xec */
    int f11c[2];            /* 0x11c */
    int f124[2];            /* 0x124 */
    unsigned char f12c;     /* 0x12c */
    unsigned char f12d;     /* 0x12d */
    unsigned char f12e;     /* 0x12e */
    unsigned char f12f;     /* 0x12f */
};

extern "C" {
extern Game *DAT_003e1e84;
unsigned char FUN_000e3144(Game *);
unsigned char FUN_000e30f8(Game *);
void FUN_000e22ec(Game *, int *, unsigned char *, int *);
int FUN_000e2c0c(Game *, int);
int FUN_000e2708(Game *, int);
int FUN_000e24b4(Game *, int);
int FUN_000e25dc(Game *, int);
void FUN_00105470(void *, bool);
}

static inline const int &Min(const int &a, const int &b)
{
    return b < a ? b : a;
}

extern "C" void FUN_001f9c3c(Panel *self)
{
    unsigned char ok;
    int side;
    int i;
    unsigned char lock = FUN_000e3144(DAT_003e1e84);

    self->fe0 = Min(DAT_003e1e84->fb8[0] + DAT_003e1e84->fb8[1] + 1, DAT_003e1e84->NumSets());
    FUN_000e22ec(DAT_003e1e84, self->f11c, &ok, &side);
    for (i = 0; i < 2; i++) {
        int j;
        self->fe4[i] = DAT_003e1e84->fb8[i];
        for (j = 0; j < self->fe0; j++) {
            Game *game = DAT_003e1e84;
            if (!((unsigned)j < 6)) { FUN_001f6e3c(DAT_002d9270, DAT_002d924c, DAT_002d9244, 138); for (;;) {} }
            self->fec[i][j] = game->fd8[i][j];
        }
        if (ok != 0) {
            self->f11c[i] = 4;
        } else if (side == 0) {
            self->f11c[0] = 5;
            self->f11c[1] = 3;
        } else if (side == 1) {
            self->f11c[0] = 3;
            self->f11c[1] = 5;
        }
        if (FUN_000e2c0c(DAT_003e1e84, i))
            self->f124[i] = 3;
        else if (FUN_000e2c0c(DAT_003e1e84, 1 - i))
            self->f124[i] = 4;
        else if (FUN_000e2708(DAT_003e1e84, i))
            self->f124[i] = 2;
        else if (FUN_000e24b4(DAT_003e1e84, i))
            self->f124[i] = 0;
        else if (FUN_000e25dc(DAT_003e1e84, i))
            self->f124[i] = 1;
        else
            self->f124[i] = -1;
    }
    self->f12c = FUN_000e30f8(DAT_003e1e84);
    self->f12d = FUN_000e24b4(DAT_003e1e84, -1) != 0 || FUN_000e25dc(DAT_003e1e84, -1) != 0;
    self->f12e = FUN_000e2708(DAT_003e1e84, -1);
    self->f12f = FUN_000e2c0c(DAT_003e1e84, -1);
    for (int k = 0; k < 2; k++) {
        FUN_00105470(self->fa4[k], lock || self->f12c);
        FUN_00105470(self->f9c[k], lock || !self->f12c);
    }
}
