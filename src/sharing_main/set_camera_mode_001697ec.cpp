/* HSTMATCH module=hstp_trans_main.prx start=0x001697ec end=0x001699ac symbol=FUN_001697ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Match {
    char pad0[0x517]; unsigned char replay; char pad1[0x8178 - 0x518];
    int kind; int phase; char pad2[0x8198 - 0x8180]; unsigned char paused;
    bool IsDemo() const { if (phase == 1 && kind == 1) return true; return false; }
    bool IsReplay() const { if (paused != 0 && replay != 0) return true; return false; }
};
struct Game { char pad[0xa0]; Match *match; };
struct Rally { char pad[0x45]; unsigned char doubles; };
extern "C" {
extern unsigned char DAT_003e9748;
extern Game *DAT_003e19f0;
extern Rally *DAT_003e1e84;
extern int DAT_00384184;
}
extern "C" void FUN_001697ec(int mode, unsigned char skip)
{
    DAT_003e9748 = 0;
    bool demo = false;
    bool replay = false;
    if (DAT_003e19f0) {
        Match *m = DAT_003e19f0->match;
        if (m) {
            demo = m->IsDemo();
            replay = m->IsReplay();
        }
    }
    DAT_003e9748 = 1;
    if (skip) {
        DAT_00384184 = 30;
    } else if (replay) {
        DAT_00384184 = 29;
    } else if (demo) {
        bool singles = false;
        if (DAT_003e1e84)
            singles = !DAT_003e1e84->doubles;
        switch (mode) {
        case 42:
            DAT_00384184 = singles ? 38 : 37;
            break;
        case 49:
            DAT_00384184 = singles ? 45 : 44;
            break;
        case 0:
            DAT_00384184 = 3;
            break;
        default:
            DAT_00384184 = 30;
            break;
        }
    } else {
        switch (mode) {
        case 42:
            DAT_00384184 = 32;
            break;
        case 49:
            DAT_00384184 = 43;
            break;
        case 0:
            DAT_00384184 = 30;
            break;
        default:
            DAT_00384184 = 30;
            break;
        }
    }
}
