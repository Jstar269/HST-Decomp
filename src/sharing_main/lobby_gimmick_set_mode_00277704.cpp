/* HSTMATCH module=hstp_trans_main.prx start=0x00277704 end=0x00277768 symbol=FUN_00277704 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h1, Gemini 4 Neon, high); exact match verified; names and types await human review. */

extern "C" {
extern void FUN_00277768(...);
extern const char DAT_003a6b50[];
extern const char DAT_003a6b7c[];
extern const char DAT_003a6b84[];
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00277768(DAT_003a6b50, txt, DAT_003a6b84, line); for (;;) {} } } while (0)

struct LobbyGimmick {
    char pad000[0x1f0];
    int mode;
    int prev_mode;
};

extern "C" void FUN_00277704(LobbyGimmick *self, int mode)
{
    if (self->mode == mode) {
        return;
    }
    self->prev_mode = self->mode;
    self->mode = mode;
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    default:
        HST_ASSERT(0, DAT_003a6b7c, 213);
        break;
    }
}
