/* HSTMATCH module=EBOOT.BIN start=0x001f898c end=0x001f92ec symbol=FUN_001f898c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/match_profile.h"
#include "hst/rival_chara.h"

typedef unsigned char u8;

/* Points of one player (0xe4 bytes); the first byte tells that nothing changes. */
struct PointCalc {
    u8 empty;
    char pad01[0xe3];
};

struct Prize {
    char pad0000[0x3cc];
    int player;            /* 0x3cc */
    int partner;           /* 0x3d0 */
    int rival;             /* 0x3d4 */
    char pad03d8[0x521 - 0x3d8];
    u8 unk521;             /* 0x521 */
    char pad0522[0x594 - 0x522];
    u8 unk594;             /* 0x594 */
    u8 unk595;
    u8 unk596;             /* 0x596 one flag for each part of the result */
    u8 unk597;
    u8 unk598;
    u8 unk599;
    u8 unk59a;
    u8 unk59b;
    u8 unk59c;
    u8 unk59d;
    u8 unk59e;
    u8 unk59f;
    u8 unk5a0;
    u8 unk5a1;
    u8 unk5a2;
    u8 unk5a3;
    u8 unk5a4;
    u8 unk5a5;
    u8 unk5a6;
    u8 unk5a7;
    u8 unk5a8;
    u8 unk5a9;
    u8 unk5aa;
    u8 unk5ab;
    u8 unk5ac;
    u8 unk5ad;
    u8 unk5ae;
    u8 unk5af;
    u8 unk5b0;
    u8 unk5b1;
    char pad05b2[0x5bd - 0x5b2];
    u8 unk5bd;             /* 0x5bd */
    char pad05be[0x5d0 - 0x5be];
    u8 unk5d0;             /* 0x5d0 */
    char pad05d1[3];
    int unk5d4;            /* 0x5d4 */
    u8 unk5d8;             /* 0x5d8 */
    u8 unk5d9;
    char pad05da[0x10fc - 0x5da];
    PointCalc own;         /* 0x10fc */
    PointCalc other;       /* 0x11e0 */
    char pad12c4[0x12d0 - 0x12c4];
    int unk12d0;           /* 0x12d0 */
};

struct Slot {
    short ids[6];          /* 0x00 */
    char pad0c[0xc8 - 0x0c];
    u8 unkc8;              /* 0xc8 */
    char padc9[2];
    u8 unkcb;              /* 0xcb */
    char padcc[0xec - 0xcc];
    u8 unkec;              /* 0xec */
    char paded[0x120 - 0xed];
};

/* The same records counted from the start of the block. */
struct PlayerSetup {
    char head[0x18];
    short chara;           /* 0x18 */
    char pad1a[0x120 - 0x1a];
};

struct Setup {
    u8 mode;               /* 0x00 */
    char pad01[3];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    char pad07[2];
    signed char unk9;
    signed char unka;
    char pad0b[0x18 - 0x0b];
    Slot slot[4];          /* 0x18 */
};

struct Chara {
    u8 kind;
};

extern "C" {
extern int DAT_0034a678;          /* game mode */
extern Setup DAT_003417b8;

extern Profile DAT_00341c54;      /* the match that was played */
extern u8 DAT_00341d7c;
void FUN_001fb008(Prize *);
const Chara *FUN_0016b21c(int id);
void FUN_0019335c(CharaRec **, CharaRec **, Profile *);
int FUN_0022ada4(unsigned short, unsigned short);
u8 FUN_0022af6c(unsigned short, unsigned short);
int FUN_0022ac78(unsigned short, unsigned short);
int FUN_0024e2dc(void);
void *FUN_00193474(int);
int FUN_0015d3fc(void);
int FUN_0024e064(void);
int FUN_0024e188(int);
int FUN_0024e158(int);
void FUN_001fb7cc(PointCalc *);
void FUN_001f7b6c(Prize *, bool);
void FUN_001f4f80(Prize *, bool);
void FUN_001f5980(Prize *, PointCalc *, int, bool, int, int, PointCalc *);
void FUN_001f6108(Prize *, bool);
void FUN_001f64d4(Prize *, bool);
void FUN_001f6bec(Prize *, bool);
void FUN_001f780c(Prize *, bool);
void FUN_001f5260(Prize *, bool);
}

static inline int CharaId(int i) { return ((const PlayerSetup *)&DAT_003417b8)[i].chara; }

/* Whether the played match opens something, by the game mode. */
static inline void SetOpened(Prize *self)
{
    if (DAT_0034a678 == 49 && DAT_003417b8.unk4 == 0) {
        self->unk5a1 = 1;
    } else if (DAT_0034a678 == 42 && DAT_003417b8.unk4 == 0) {
        CharaRec *first = 0;
        CharaRec *second = 0;
        FUN_0019335c(&first, &second, &DAT_00341c54);
        if ((u8)FUN_0022ada4(first->h20, first->h22))
            self->unk5a0 = 1;
        if (!self->unk521)
            self->unk5a0 = 1;
    }
}

/* Chooses the parts of the result that are shown after a match, and works out their values. */
extern "C" void FUN_001f898c(Prize *self)
{
    self->unk5b1 = 0;
    switch (DAT_0034a678) {
    case 42:
        self->unk5b1 = 1;
        break;
    }
    FUN_001fb008(self);
    FUN_0016b21c(CharaId(self->player));
    self->unk59f = 0;
    self->unk5a0 = 0;
    self->unk5a1 = 0;
    self->unk5a2 = 0;
    self->unk5a3 = 0;
    self->unk596 = 0;
    self->unk5a4 = 0;
    self->unk5a5 = 0;
    self->unk5a6 = 0;
    self->unk5a7 = 0;
    self->unk5a8 = 0;
    self->unk5a9 = 0;
    self->unk5aa = 0;
    self->unk5ab = 0;
    self->unk5ac = 0;
    self->unk5ad = 0;
    self->unk5af = 0;
    self->unk5b0 = 0;
    self->unk12d0 = -1;
    bool single = false;
    bool debug = 0;
    if (DAT_003417b8.mode == 1) {
        if (FUN_0016b21c(CharaId(self->partner))) {
            if (DAT_003417b8.unk4) {
                self->unk594 = 1;
                self->unk595 = 0;
            } else if (DAT_0034a678 == 68 && !DAT_003417b8.unk6 && !DAT_003417b8.slot[self->partner].unkc8) {
                self->unk594 = 1;
                self->unk595 = 0;
            } else {
                self->unk594 = 1;
                self->unk595 = 1;
            }
        } else {
            self->unk594 = 0;
            self->unk595 = 0;
        }
    } else {
        self->unk594 = 0;
        self->unk595 = 0;
    }
    if (DAT_003417b8.mode == 1)
        single = true;
    bool handicap = true;
    if (!DAT_003417b8.unk9 && !DAT_003417b8.unka && !DAT_003417b8.slot[self->player].unkcb &&
        !DAT_003417b8.slot[self->rival].unkcb)
        handicap = false;
    switch (DAT_0034a678) {
    case 0:
        self->unk59f = 1;
        self->unk5bd = 1;
        self->unk5a6 = 1;
        self->unk5a7 = 1;
        self->unk5a8 = 1;
        self->unk5a9 = 1;
        self->unk5aa = 1;
        self->unk5ab = 1;
        self->unk5ac = 1;
        self->unk5a0 = 1;
        debug = true;
        if (self->unk521)
            self->unk596 = 1;
        break;
    case 42:
    case 49:
        self->unk5bd = 1;
        self->unk59f = 1;
        if (DAT_003417b8.slot[self->player].unkec) {
            self->unk5ab = 1;
            self->unk59f = 1;
        } else {
            if (DAT_0034a678 == 42 && !self->unk521 && DAT_00341d7c) {
                self->unk5a3 = 1;
                self->unk59f = 0;
            }
            if (!self->unk5a3) {
                if (self->unk5ae) {
                    self->unk5a4 = 1;
                    self->unk59f = 0;
                    SetOpened(self);
                } else {
                    if (DAT_0034a678 == 42)
                        self->unk5aa = 1;
                    self->unk5ab = 1;
                    self->unk5ac = 1;
                    self->unk5a8 = 1;
                    if (!single) {
                        self->unk5a6 = 1;
                        if (DAT_0034a678 != 49 || !handicap)
                            self->unk5a9 = 1;
                    } else if (DAT_003417b8.unk4) {
                        self->unk5ad = 1;
                    }
                    if (DAT_0034a678 == 42 && !self->unk521 && DAT_00341d7c)
                        self->unk5a3 = 1;
                    SetOpened(self);
                    if (DAT_0034a678 == 42 && self->unk521)
                        self->unk5af = 1;
                }
                if (DAT_0034a678 == 49 && !handicap) {
                    switch (FUN_0024e2dc()) {
                    case 3:
                        if (FUN_00193474(DAT_003417b8.slot[1].ids[0]) &&
                            (DAT_00341c54.type == 0 || DAT_00341c54.type == 4))
                            self->unk596 = 1;
                        break;
                    }
                    self->unk5a5 = 1;
                }
                if (DAT_0034a678 == 42 && DAT_00341c54.c26 != 2)
                    self->unk596 = 1;
            }
        }
        break;
    case 53:
        break;
    case 68:
        self->unk5bd = 0;
        if (DAT_003417b8.unk6) {
            if (FUN_0015d3fc())
                self->unk5a2 = 1;
        } else {
            self->unk59f = 1;
            self->unk5ab = 1;
            self->unk5a8 = 1;
            if (!single) {
                self->unk5a6 = 1;
                if (DAT_003417b8.unk5)
                    self->unk5a7 = 1;
            }
        }
        break;
    case 87:
        self->unk5bd = 1;
        self->unk59f = 1;
        self->unk5aa = 1;
        self->unk5ab = 1;
        self->unk5ac = 1;
        break;
    }
    self->unk597 = 0;
    self->unk598 = 0;
    self->unk599 = 0;
    self->unk59a = 0;
    self->unk59b = 0;
    self->unk59c = 0;
    self->unk59d = 0;
    self->unk59e = 0;
    self->unk5d0 = 0;
    self->unk5d4 = 0;
    self->unk5d8 = 1;
    switch (DAT_0034a678) {
    case 42: {
        CharaRec *first = 0;
        CharaRec *second = 0;
        FUN_0019335c(&first, &second, &DAT_00341c54);
        u8 known = FUN_0022af6c(first->h20, first->h22);
        self->unk5d0 = 1;
        self->unk5d8 = known;
        if (!self->unk5d8)
            self->unk5d4 = FUN_0022ac78(first->h20, first->h22);
        break;
    }
    case 49:
        self->unk5d0 = 1;
        if (FUN_0024e188(FUN_0024e064())) {
            self->unk5d8 = 0;
            self->unk5d4 = FUN_0024e158(FUN_0024e064());
        }
        break;
    }
    self->unk5d9 = 0;
    switch (DAT_0034a678) {
    case 68:
        self->unk5d9 = 1;
        break;
    }
    if (self->unk596)
        FUN_001f7b6c(self, debug);
    if (self->unk5a7)
        FUN_001f4f80(self, debug);
    if (self->unk5ab) {
        FUN_001fb7cc(&self->own);
        FUN_001fb7cc(&self->other);
        FUN_001f5980(self, &self->own, self->player, debug, 0, 0, 0);
        if (!self->own.empty)
            self->unk59b = 1;
        if (self->unk595) {
            const short *own = &((const PlayerSetup *)&DAT_003417b8)[self->player].chara;
            const Chara *chara = FUN_0016b21c(DAT_003417b8.slot[self->partner].ids[0]);
            if (chara->kind == 4 || chara->kind == 5) {
                FUN_001f5980(self, &self->other, self->partner, debug, 1, *own, &self->own);
                if (self->other.empty)
                    self->unk595 = 0;
                else
                    self->unk59c = 1;
                if (!self->own.empty || !self->other.empty)
                    self->unk59a = 1;
            } else {
                self->unk595 = 0;
                if (!self->own.empty)
                    self->unk59a = 1;
            }
        } else if (!self->own.empty) {
            self->unk59a = 1;
        }
    }
    if (self->unk5a9)
        FUN_001f6108(self, debug);
    if (self->unk5aa) {
        self->unk59e = 1;
        FUN_001f64d4(self, debug);
    }
    if (self->unk5ac) {
        FUN_001f6bec(self, debug);
        FUN_001f780c(self, debug);
    }
    if (self->unk5a8)
        FUN_001f5260(self, debug);
}
