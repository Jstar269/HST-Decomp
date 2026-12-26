/* HSTMATCH module=hstp_trans_main.prx start=0x002b0e70 end=0x002b1188 symbol=FUN_002b0e70 lang=c++ rodata=0x002dc080 helpers=FUN_002aff58@0x002aff58-0x002aff84 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15); exact match verified; names and types await human review. */
/* Starts one of the scripted motions of the character: resets the state, picks the motion and starts it at full speed. */
struct Actor {
    char pad000[0x1b0];
    int state;                  /* 0x1b0 */
    char pad1b4[0x1e0 - 0x1b4];
    int motion;                 /* 0x1e0 */
    bool busy;                  /* 0x1e4 */
    bool unk1e5;
    char pad1e6[2];
    int event;                  /* 0x1e8 */
    char pad1ec[0x1f8 - 0x1ec];
    int phase;                  /* 0x1f8 */
};

extern "C" {
extern char DAT_003a9774[];
void FUN_002b1820(Actor *, int);
void FUN_002b0a68(Actor *, int);
void FUN_002b07a4(Actor *, int, int);
void FUN_00059ac0(Actor *, int, int);
void FUN_00059ba8(float, Actor *, int);
void FUN_00059d68(Actor *, int);
void FUN_00058814(Actor *, int, int, float, float, float);
void FUN_000587ac(float, Actor *, int, int);

/* Log call, empty in this build. */
static void FUN_002aff58(...)
{
}
}

extern "C" void FUN_002b0e70(Actor *self, int event)
{
    if (self->state == 5)
        return;
    FUN_002b1820(self, 3);
    self->phase = 5;
    self->event = event;
    switch (event) {
    case 24:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002b0a68(self, 5);
        self->motion = 13;
        FUN_002b07a4(self, 1, 13);
        FUN_00059ac0(self, 1, 1);
        FUN_00059ba8(1.0f, self, 1);
        FUN_00059d68(self, 1);
        break;
    case 23:
    case 25:
    case 33:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002b0a68(self, 1);
        self->motion = 0;
        FUN_002b07a4(self, 1, 0);
        FUN_00059ac0(self, 1, 1);
        FUN_00059ba8(1.0f, self, 1);
        FUN_00059d68(self, 1);
        break;
    case 30:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002b0a68(self, 6);
        self->motion = 14;
        FUN_00058814(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_000587ac(0.0f, self, 1, 14);
        FUN_00059ac0(self, 1, 1);
        FUN_00059ba8(1.0f, self, 1);
        FUN_00059d68(self, 1);
        FUN_00059ac0(self, 0, 1);
        self->phase = 40;
        break;
    case 32:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002b0a68(self, 6);
        self->motion = 14;
        FUN_00058814(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_000587ac(0.0f, self, 1, 14);
        FUN_00059ac0(self, 1, 1);
        FUN_00059ba8(1.0f, self, 1);
        FUN_00059d68(self, 1);
        FUN_00059ac0(self, 0, 1);
        self->phase = 40;
        break;
    case 26:
    case 27:
    case 28:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002b0a68(self, 6);
        self->motion = 14;
        FUN_00058814(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_000587ac(0.0f, self, 1, 14);
        FUN_00059ac0(self, 1, 1);
        FUN_00059ba8(1.0f, self, 1);
        FUN_00059d68(self, 1);
        FUN_00059ac0(self, 0, 1);
        self->phase = 40;
        break;
    case 34:
    default:
        FUN_002aff58(DAT_003a9774, event);
        break;
    }
}
