/* HSTMATCH module=EBOOT.BIN start=0x002a1a64 end=0x002a1d7c symbol=FUN_002a1a64 lang=c++ rodata=0x002cbfe0 helpers=FUN_002a0b30@0x002a0b30-0x002a0b5c */
/* Clone of src/sharing_main/menu_set_voice_002b0e70.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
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
extern char DAT_00300744[];
void FUN_002a2488(Actor *, int);
void FUN_002a165c(Actor *, int);
void FUN_002a1398(Actor *, int, int);
void FUN_00058ddc(Actor *, int, int);
void FUN_00058ec4(float, Actor *, int);
void FUN_00059084(Actor *, int);
void FUN_00057bc0(Actor *, int, int, float, float, float);
void FUN_00057b58(float, Actor *, int, int);

/* Log call, empty in this build. */
static void FUN_002a0b30(...)
{
}
}

extern "C" void FUN_002a1a64(Actor *self, int event)
{
    if (self->state == 5)
        return;
    FUN_002a2488(self, 3);
    self->phase = 5;
    self->event = event;
    switch (event) {
    case 24:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002a165c(self, 5);
        self->motion = 13;
        FUN_002a1398(self, 1, 13);
        FUN_00058ddc(self, 1, 1);
        FUN_00058ec4(1.0f, self, 1);
        FUN_00059084(self, 1);
        break;
    case 23:
    case 25:
    case 33:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002a165c(self, 1);
        self->motion = 0;
        FUN_002a1398(self, 1, 0);
        FUN_00058ddc(self, 1, 1);
        FUN_00058ec4(1.0f, self, 1);
        FUN_00059084(self, 1);
        break;
    case 30:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002a165c(self, 6);
        self->motion = 14;
        FUN_00057bc0(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_00057b58(0.0f, self, 1, 14);
        FUN_00058ddc(self, 1, 1);
        FUN_00058ec4(1.0f, self, 1);
        FUN_00059084(self, 1);
        FUN_00058ddc(self, 0, 1);
        self->phase = 40;
        break;
    case 32:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002a165c(self, 6);
        self->motion = 14;
        FUN_00057bc0(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_00057b58(0.0f, self, 1, 14);
        FUN_00058ddc(self, 1, 1);
        FUN_00058ec4(1.0f, self, 1);
        FUN_00059084(self, 1);
        FUN_00058ddc(self, 0, 1);
        self->phase = 40;
        break;
    case 26:
    case 27:
    case 28:
        self->busy = true;
        self->unk1e5 = false;
        FUN_002a165c(self, 6);
        self->motion = 14;
        FUN_00057bc0(self, 1, -1, 0.0f, 0.0f, 0.0f);
        FUN_00057b58(0.0f, self, 1, 14);
        FUN_00058ddc(self, 1, 1);
        FUN_00058ec4(1.0f, self, 1);
        FUN_00059084(self, 1);
        FUN_00058ddc(self, 0, 1);
        self->phase = 40;
        break;
    case 34:
    default:
        FUN_002a0b30(DAT_00300744, event);
        break;
    }
}
