/* HSTMATCH module=EBOOT.BIN start=0x000fb590 end=0x000fb5f4 symbol=FUN_000fb590 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct ModeTimerState_000fb590 {
    char pad00[0x54];
    unsigned char flag;
    char pad55[0x94 - 0x55];
    float remaining;
};

struct ModeCore_000fb590 {
    char pad00[0x68];
    ModeTimerState_000fb590 *state;
    bool IsDone() const {
        bool r = true;
        if (state != 0) {
            r = (state->flag != 0) || (state->remaining <= 0.0f);
        }
        return r;
    }
};

struct ModeScreen_000fb590 {
    char pad00[0x3c];
    ModeCore_000fb590 *core;
};

extern "C" bool FUN_000fb590(ModeScreen_000fb590 *self)
{
    if (self->core != 0) {
        return self->core->IsDone();
    }
    return true;
}
