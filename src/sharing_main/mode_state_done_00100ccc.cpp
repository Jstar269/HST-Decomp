/* HSTMATCH module=hstp_trans_main.prx start=0x00100ccc end=0x00100d30 symbol=FUN_00100ccc lang=c++ */
/* Clone of src/eboot/mode_state_done_000fb590.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct ModeTimerState_00100ccc {
    char pad00[0x54];
    unsigned char flag;
    char pad55[0x94 - 0x55];
    float remaining;
};

struct ModeCore_00100ccc {
    char pad00[0x68];
    ModeTimerState_00100ccc *state;
    bool IsDone() const {
        bool r = true;
        if (state != 0) {
            r = (state->flag != 0) || (state->remaining <= 0.0f);
        }
        return r;
    }
};

struct ModeScreen_00100ccc {
    char pad00[0x3c];
    ModeCore_00100ccc *core;
};

extern "C" bool FUN_00100ccc(ModeScreen_00100ccc *self)
{
    if (self->core != 0) {
        return self->core->IsDone();
    }
    return true;
}
