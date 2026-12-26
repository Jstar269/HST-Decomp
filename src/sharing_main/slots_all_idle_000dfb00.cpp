/* HSTMATCH module=hstp_trans_main.prx start=0x000dfb00 end=0x000dfc24 symbol=FUN_000dfb00 lang=c++ */
/* Reconstruction by an AI agent: port of slots_all_idle_000dbae0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
struct PlayerRow {
    char pad00[0xe3];
    unsigned char mode;
    char pade4[0x120 - 0xe4];
};

struct SlotPanel;

extern "C" {
extern PlayerRow DAT_003eaaf0[2];
int FUN_000e30f8(SlotPanel *);
}

struct SlotPanel {
    char pad00[0x8c];
    int busy;
    char pad90[0xb8 - 0x90];
    int unkb8[2];
    char padc0[0xc4 - 0xc0];
    int unkc4[2];
    char padcc[0xd0 - 0xcc];
    int mode[2];

    /* one state word serves both players */
    int Busy(int) const { return busy; }
    int WantedMode(int player) { return FUN_000e30f8(this) ? 0 : DAT_003eaaf0[player].mode; }

    int NoneBusy()
    {
        for (int i = 0; i < 2; i++) {
            if (Busy(i) != 0)
                return 0;
        }
        return 1;
    }
    int ModesMatch()
    {
        for (int i = 0; i < 2; i++) {
            if (mode[i] != WantedMode(i))
                return 0;
        }
        return 1;
    }
    int AllClearC4()
    {
        for (int i = 0; i < 2; i++) {
            if (unkc4[i] != 0)
                return 0;
        }
        return 1;
    }
    int AllClearB8()
    {
        for (int i = 0; i < 2; i++) {
            if (unkb8[i] != 0)
                return 0;
        }
        return 1;
    }

    int Ready() { if (!NoneBusy()) return 0; return ModesMatch(); }
    int Settled() { if (!Ready()) return 0; return AllClearC4(); }
};

extern "C" int FUN_000dfb00(SlotPanel *self)
{
    if (!self->Settled())
        return 0;
    return self->AllClearB8();
}
