/* HSTMATCH module=hstp_trans_main.prx start=0x00249790 end=0x00249a24 symbol=FUN_00249790 rodata=0x002da518 lang=c++ */
/* Clone of src/eboot/state_machine_002395f8.cpp (hstclone.py tag clean-pilot-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Fader {
    char pad0[0xc];
    float alpha;            /* 0x0c */
};

struct Settings {
    char pad0[0x18b8];
    int blinkFrames;        /* 0x18b8 */
};

struct Child {
    char pad0[0x21];
    unsigned char unk21;
};

struct Self {
    char pad0[0x3c];
    int mode;               /* 0x3c */
    int state;              /* 0x40 */
    int nextState;          /* 0x44, 0 when none waits */
    int substate;           /* 0x48 */
    char pad4c[4];
    char unk50[0x1510 - 0x50];
    Child *unk1510;
    char pad1514[0x17f4 - 0x1514];
    int busy;               /* 0x17f4 */
    char pad17f8[4];
    int ready;              /* 0x17fc */
    char pad1800[0x1850 - 0x1800];
    int frame;              /* 0x1850 */
    int unk1854;
};

extern "C" {
extern Fader *DAT_003daec4;
extern Settings *DAT_003f39ec;
extern char DAT_003f39a8;

extern void FUN_00249474(Self *);
extern void FUN_000646f4(float, float, void *, void *, void *, int, int, int);
extern void FUN_0024c6b8(char *);
extern void FUN_0024c700(char *);
extern void FUN_0024d8ac(char *);
extern void FUN_00249a24(Self *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void FUN_0024e600(char *);
extern void FUN_0024476c(void *);

/* Enters a substate and runs what it does on entry. */
static inline void SetSubstate(Self *self, int substate)
{
    self->substate = substate;
    switch (self->substate) {
    case 1:
        FUN_0024476c(&DAT_003f39a8);
        break;
    }
}

void FUN_00249790(Self *self)
{
    char uStack[8];
    int local_30[6];
    int local_20[4];

    int v1 = self->nextState;
    if (v1 != 0) {
        self->state = v1;
        self->nextState = 0;
        self->unk1854 = 0;
    }

    switch (self->state) {
    case 0:
    case 4:
    case 5:
    case 6:
        break;

    case 1: {
        FUN_00249474(self);
        self->nextState = 8;
        local_20[0] = 0;
        local_20[1] = 0;
        local_20[2] = 0;
        local_20[3] = 0;
        local_30[0] = 0;
        local_30[1] = 0;
        local_30[2] = 0;
        local_30[3] = 0;
        FUN_000646f4(65535.0f, -1.0f, DAT_003daec4, local_30, local_20, 10, 0, 0);
        self->mode = 1;
        FUN_0024c6b8(self->unk50);
        FUN_0024c700(self->unk50);
        break;
    }

    case 2:
        if (self->busy == 0 && self->ready == 1) {
            int iVar3 = self->frame;
            int iVar2 = DAT_003f39ec->blinkFrames;
            bool before = (iVar3 / iVar2 & 1U) != 0;
            int iVar1 = iVar3 + 1;
            self->frame = iVar1;
            bool after = (iVar1 / DAT_003f39ec->blinkFrames & 1U) != 0;
            if (before != after) {
                FUN_0024d8ac(self->unk50);
            }
        }
        break;

    case 3:
        if (self->ready == 1) {
            int iVar3 = self->frame;
            int iVar2 = DAT_003f39ec->blinkFrames;
            bool before = (iVar3 / iVar2 & 1U) != 0;
            int iVar1 = iVar3 + 1;
            self->frame = iVar1;
            bool after = (iVar1 / DAT_003f39ec->blinkFrames & 1U) != 0;
            if (before != after) {
                FUN_0024d8ac(self->unk50);
            }
        }
        break;

    case 7:
        FUN_00249a24(self, &uStack[7], &uStack[6], &uStack[5], &uStack[4],
                     &uStack[3], &uStack[2], &uStack[1], &uStack[0]);
        if (self->unk1510->unk21 != 0) {
            FUN_0024e600(self->unk50);
            self->state = 6;
        }
        break;

    case 8:
        if (DAT_003daec4->alpha == 0.0f) {
            self->mode = 2;
            self->nextState = 2;
        }
        break;

    case 9:
        if (DAT_003daec4->alpha == 0.0f) {
            self->nextState = 10;
            self->mode = 1;
            SetSubstate(self, 1);
        }
        break;
    }
}
}
