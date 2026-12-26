/* HSTMATCH module=hstp_trans_main.prx start=0x0025a70c end=0x0025acfc symbol=FUN_0025a70c lang=c++ rodata=0x002dab44 */
/* Clone of src/eboot/court_motion_sounds_0024a504.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/vec.h"
struct Obj {
    char pad0[0x40];
    Float4 pos;
    char pad50[0x344];
    float frame;
    char pad398[0xbc];
    int motion;
    char pad458[0xc];
    unsigned char start;
    unsigned char active;
    char pad466[0x1a];
    int id;
};

extern "C" {
extern char DAT_003eaad8[];
extern int DAT_003f3a80, DAT_003a3c6c, DAT_003a3c70, DAT_003a3c74;
extern const char DAT_003a3c78[], DAT_003a3c3c[], DAT_003a3c84[], DAT_003a3c90[], DAT_003a3c9c[],
    DAT_003a3cac[], DAT_003a3cb8[], DAT_003a3cc4[], DAT_003a3cd0[], DAT_003a3cdc[], DAT_003a3cf0[],
    DAT_003a3d00[], DAT_003a3d0c[], DAT_003a3d1c[], DAT_003a3d2c[], DAT_003a3d3c[], DAT_003a3d4c[],
    DAT_003a3d60[], DAT_003a3d70[], DAT_003a3d80[];
int FUN_001c0984(void *, const char *);
int FUN_001c02ac(void *, int *, Float4 *, int, int);
}
extern "C" void FUN_0025a70c(Obj *p)
{
    if (p->active) {
        int frame = (int)p->frame;
        switch (p->motion) {
        case 101:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c78);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            if (frame == 32) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c78);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 102:
            if (p->start) {
                FUN_001c0984(DAT_003eaad8, DAT_003a3c3c);
            }
            break;
        case 106:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c84);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
                handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c90);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 107:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c9c);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 109:
        case 112:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cac);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 108:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cb8);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 110:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cc4);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 111:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3c9c);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 100:
            if (p->start && DAT_003f3a80 == p->id) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cd0);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 114:
            if (frame == DAT_003a3c6c) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cdc);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            if (frame == 25) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3cf0);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 113:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d00);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 115:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d0c);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
                handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d1c);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            if (frame == DAT_003a3c70) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d2c);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 116:
            if (frame == 27) {
                FUN_001c0984(DAT_003eaad8, DAT_003a3d3c);
                FUN_001c0984(DAT_003eaad8, DAT_003a3d4c);
            }
            break;
        case 117:
            if (frame == 0) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d60);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            if (frame == DAT_003a3c74) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d70);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        case 118:
            if (p->start) {
                int handle = FUN_001c0984(DAT_003eaad8, DAT_003a3d80);
                FUN_001c02ac(DAT_003eaad8, &handle, &p->pos, 0, 0);
            }
            break;
        }
    }
}