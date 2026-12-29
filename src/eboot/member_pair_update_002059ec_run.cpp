/* HSTMATCH module=EBOOT.BIN start=0x002059ec end=0x00205bc0 symbol=FUN_002059ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly; three-function run 0x2059ec..0x205bc0: the empty variadic stub 0x2059ec is a `static` helper defined earlier in the same file (MWCC then keeps `this` in a3 across the call), 0x205a18 and 0x205b4c are the bodies that were matched on their own before; corrected by an AI agent (Claude Code, claude-opus-5-6): one player type, and a state below 2 is stored and applied by one member function; exact match verified; names and types await human review. */
extern "C" {
static void FUN_002059ec(...)
{
}
}

extern char DAT_002ef6bc[];

struct Player {
    char pad00[0x30];
    float rx, ry, rz;
    char pad3c[0x48 - 0x3c];
    int unk48;
    int active;
    int nextActive;

    /* Takes `next` over at once; 0 clears a waiting state only. */
    void Apply(int next)
    {
        nextActive = next;
        if (nextActive != 0) {
            FUN_002059ec(DAT_002ef6bc, active, nextActive);
            active = nextActive;
            nextActive = 0;
        }
    }
};

inline void WrapAngle(float &a)
{
    if (a < -3.1415927f)
        a += 6.2831855f;
    else if (a > 3.1415927f)
        a -= 6.2831855f;
}
extern "C" void FUN_00205a18(Player *o)
{
    WrapAngle(o->rx);
    WrapAngle(o->ry);
    WrapAngle(o->rz);
}

extern "C" void FUN_00205b4c(Player *o, int v)
{
    o->unk48 = v;
}

extern "C" void FUN_00205b54(Player *self, int state)
{
    if (state != self->active) {
        if (state >= 2)
            self->nextActive = state;
        else
            self->Apply(state);
    } else {
        if (self->nextActive != 0) {
            self->nextActive = 0;
        }
    }
}
