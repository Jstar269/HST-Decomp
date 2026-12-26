/* HSTMATCH module=hstp_trans_main.prx start=0x001aac18 end=0x001aafa4 symbol=FUN_001aac18 lang=c++ */
/* Reconstruction by an AI agent: port of seq_dispatch_0019d6e0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Seq {
    int state;
};

struct Opts {
    char pad[0x178];
    unsigned char flag;
};

struct Item {
    char pad[0x28];
    unsigned char kind;
};

extern Seq DAT_003f39a8;
extern Opts *DAT_003e1e04;

extern "C" {
void FUN_002446f8(Seq *);
void FUN_00244258(Seq *, int);
void FUN_0024476c(Seq *);
}

extern "C" void FUN_001aac18(int mode, Item *item, int alt)
{
    switch (mode) {
    case 1:
        FUN_002446f8(&DAT_003f39a8);
        break;
    case 2:
        switch (DAT_003f39a8.state) {
        case 41:
            if (alt != 0) {
                if (DAT_003e1e04->flag != 0)
                    FUN_00244258(&DAT_003f39a8, 39);
                else
                    FUN_00244258(&DAT_003f39a8, 56);
            } else {
                switch (item->kind) {
                case 0:
                case 3:
                case 4:
                    FUN_00244258(&DAT_003f39a8, 39);
                    break;
                default:
                    FUN_00244258(&DAT_003f39a8, 40);
                    break;
                }
            }
            break;
        case 48:
            if (alt != 0) {
                if (DAT_003e1e04->flag != 0)
                    FUN_00244258(&DAT_003f39a8, 46);
                else
                    FUN_00244258(&DAT_003f39a8, 58);
            } else {
                switch (item->kind) {
                case 0:
                case 3:
                case 4:
                    FUN_00244258(&DAT_003f39a8, 46);
                    break;
                default:
                    FUN_00244258(&DAT_003f39a8, 47);
                    break;
                }
            }
            break;
        case 52:
            FUN_00244258(&DAT_003f39a8, 51);
            break;
        case 67:
            FUN_00244258(&DAT_003f39a8, 63);
            break;
        case 86:
            FUN_00244258(&DAT_003f39a8, 85);
            break;
        default:
            FUN_0024476c(&DAT_003f39a8);
            break;
        }
        break;
    case 3:
        switch (DAT_003f39a8.state) {
        case 48:
            switch (item->kind) {
            case 0:
            case 3:
            case 4:
                FUN_00244258(&DAT_003f39a8, 44);
                break;
            default:
                FUN_00244258(&DAT_003f39a8, 45);
                break;
            }
            break;
        case 41:
            switch (item->kind) {
            case 0:
            case 3:
            case 4:
                FUN_00244258(&DAT_003f39a8, 37);
                break;
            default:
                FUN_00244258(&DAT_003f39a8, 38);
                break;
            }
            break;
        default:
            FUN_0024476c(&DAT_003f39a8);
            break;
        }
        break;
    case 4:
        switch (DAT_003f39a8.state) {
        case 41:
            if (DAT_003e1e04->flag != 0)
                FUN_00244258(&DAT_003f39a8, 32);
            else
                FUN_00244258(&DAT_003f39a8, 30);
            break;
        case 48:
            if (DAT_003e1e04->flag != 0)
                FUN_00244258(&DAT_003f39a8, 43);
            else
                FUN_00244258(&DAT_003f39a8, 30);
            break;
        default:
            FUN_00244258(&DAT_003f39a8, 30);
            break;
        }
        break;
    }
}
