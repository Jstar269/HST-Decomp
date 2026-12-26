/* HSTMATCH module=hstp_trans_main.prx start=0x00100d30 end=0x00100e70 symbol=FUN_00100d30 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Checks whether the current scene/mode can be skipped or advances the state flag / invokes state transition 30. */
struct SubA0 {
    char pad[0x514];
    unsigned char b514;
};

struct GlobalState {
    char pad[0x3c];
    int f3c;
    char pad5a[0x5a - 0x40];
    unsigned char b5a;
    char padA0[0xa0 - 0x5b];
    SubA0 *fa0;
};

struct ParamSub3 {
    char pad[0xc];
    int f0c;
};

struct ParamSub2 {
    char pad[0x94];
    ParamSub3 *f94;
};

struct ParamSub1 {
    char pad[0x3c];
    ParamSub2 *f3c;
};

struct Ac4Obj {
    char pad[0x198];
    int f198;
};

struct TableEntry {
    unsigned char flag;
    char pad[0x11f];
};

extern "C" {
extern GlobalState *DAT_003e19f0;
extern unsigned char DAT_003e19f8;
extern Ac4Obj *DAT_003e1e04;
extern TableEntry DAT_003eabf4[];
extern int DAT_003f39a8;
void FUN_00244258(int *p, int n);

int FUN_00100d30(ParamSub1 *param_1)
{
    GlobalState *gs = DAT_003e19f0;
    if (9 == gs->f3c) {
        if (gs->fa0 != 0 && gs->fa0->b514 != 0)
            return 0;
        return 1;
    }

    int code = param_1->f3c->f94->f0c;
    if (code == 11)
        return 1;
    if (code == 7) {
        int idx = (DAT_003e19f8 && DAT_003e1e04) ? DAT_003e1e04->f198 : 0;

        if (DAT_003eabf4[idx].flag != 0) {
            FUN_00244258(&DAT_003f39a8, 30);
        } else {
            switch (DAT_003f39a8) {
            case 42:
                gs->b5a = 1;
                return 1;
            case 68:
                FUN_00244258(&DAT_003f39a8, 30);
                break;
            case 49:
                gs->b5a = 1;
                return 1;
            default:
                FUN_00244258(&DAT_003f39a8, 30);
                break;
            }
        }
        return 1;
    }
    return 0;
}
}
