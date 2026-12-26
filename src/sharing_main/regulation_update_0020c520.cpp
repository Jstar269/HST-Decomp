/* HSTMATCH module=hstp_trans_main.prx start=0x0020c520 end=0x0020c7e0 symbol=FUN_0020c520 lang=c++ */
/* Reconstruction by an AI agent: port of wip/regulation_update_pending_001fdd50.cpp from the other module, addresses taken from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* State step of the regulation screen; the closing states restart the title animation. */
extern int DAT_003daec4;
extern void *DAT_003ea8ec;
extern char DAT_003f39a8;

#include "hst/menu_state.h"

struct RegulationScreen {
    char pad[0x3c];
    int f3c;
    int f40;
    int f44;
    int f48;
    char pad2[0x7d8 - 0x4c];
    int f7d8;
    char pad3[0x1290 - 0x7dc];
    unsigned char flag_1290;
};

extern "C" {
void FUN_000646f4(int, const Vec4 *, const Vec4 *, int, int, int, float, float);
void FUN_0024476c(char *);
int FUN_001204dc(void *);
void FUN_00108f54(void *, int);
int FUN_001205f0(void *);
}

static inline void HandleCase(RegulationScreen *self, int val)
{
    self->f3c = val;
    self->f44 = 9;
    if (self->flag_1290 != 0) {
        switch (self->f3c) {
        case 2:
        case 3:
        case 1: {
            Vec4 b;
            Vec4 a;
            a.x = 0.0f; a.y = 0.0f; a.z = 0.0f; a.w = 0.0f;
            b.x = 0.0f; b.y = 0.0f; b.z = 0.0f; b.w = 0.0f;
            FUN_000646f4(DAT_003daec4, &b, &a, 0, 0, 0, 0.0f, -1.0f);
            FUN_0024476c(&DAT_003f39a8);
            break;
        }
        }
    }
}

static inline int IsStateThree(const RegulationScreen *self)
{
    return self->f7d8 == 3;
}

extern "C" void FUN_0020c520(RegulationScreen *self)
{
    if (self->f44 != 0) {
        self->f40 = self->f44;
        self->f44 = 0;
    }

    switch (self->f40) {
    case 1:
        if (IsStateThree(self))
            self->f44 = 2;
        break;
    case 4:
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            if (FUN_001205f0(DAT_003ea8ec) == 0)
                self->f44 = 7;
            else
                self->f44 = self->f48;
        }
        break;
    case 6:
        HandleCase(self, 3);
        break;
    case 7:
        HandleCase(self, 2);
        break;
    case 8:
        HandleCase(self, 1);
        break;
    }
}
