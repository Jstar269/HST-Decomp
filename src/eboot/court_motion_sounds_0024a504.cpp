/* HSTMATCH module=EBOOT.BIN start=0x0024a504 end=0x0024aaf4 symbol=FUN_0024a504 lang=c++ rodata=0x002ca584 */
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
extern char DAT_0034179c[];
extern int DAT_0034a750, DAT_002fb294, DAT_002fb298, DAT_002fb29c;
extern const char DAT_002fb2a0[], DAT_002fb264[], DAT_002fb2ac[], DAT_002fb2b8[], DAT_002fb2c4[],
    DAT_002fb2d4[], DAT_002fb2e0[], DAT_002fb2ec[], DAT_002fb2f8[], DAT_002fb304[], DAT_002fb318[],
    DAT_002fb328[], DAT_002fb334[], DAT_002fb344[], DAT_002fb354[], DAT_002fb364[], DAT_002fb374[],
    DAT_002fb388[], DAT_002fb398[], DAT_002fb3a8[];
int FUN_001b28f0(void *, const char *);
int FUN_001b2218(void *, int *, Float4 *, int, int);
}
extern "C" void FUN_0024a504(Obj *p)
{
    if (p->active) {
        int frame = (int)p->frame;
        switch (p->motion) {
        case 101:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2a0);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            if (frame == 32) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2a0);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 102:
            if (p->start) {
                FUN_001b28f0(DAT_0034179c, DAT_002fb264);
            }
            break;
        case 106:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2ac);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
                handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2b8);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 107:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2c4);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 109:
        case 112:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2d4);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 108:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2e0);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 110:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2ec);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 111:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2c4);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 100:
            if (p->start && DAT_0034a750 == p->id) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb2f8);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 114:
            if (frame == DAT_002fb294) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb304);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            if (frame == 25) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb318);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 113:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb328);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 115:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb334);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
                handle = FUN_001b28f0(DAT_0034179c, DAT_002fb344);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            if (frame == DAT_002fb298) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb354);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 116:
            if (frame == 27) {
                FUN_001b28f0(DAT_0034179c, DAT_002fb364);
                FUN_001b28f0(DAT_0034179c, DAT_002fb374);
            }
            break;
        case 117:
            if (frame == 0) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb388);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            if (frame == DAT_002fb29c) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb398);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        case 118:
            if (p->start) {
                int handle = FUN_001b28f0(DAT_0034179c, DAT_002fb3a8);
                FUN_001b2218(DAT_0034179c, &handle, &p->pos, 0, 0);
            }
            break;
        }
    }
}