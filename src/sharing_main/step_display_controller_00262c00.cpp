/* HSTMATCH module=hstp_trans_main.prx start=0x00262c00 end=0x00262fd8 symbol=FUN_00262c00 lang=c++ rodata=0x002dac4c */
/* Clone of src/eboot/step_display_controller_002528ac.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/disp_ctx.h"
struct DispVt {
    virtual void fn0();
    virtual void fn1();
    virtual void update();
    char pad04[0x2f4];
    int mode, index;
    char pad300[0x50];
    int **items;
};
extern "C" {
    extern char DAT_003eaad8[];
    extern unsigned DAT_003ba2c8;
    extern int DAT_003f3ab8;
    extern unsigned char DAT_003a490d;
    int FUN_001c0010(void *, int);
    void FUN_001c0018(void *, int *);
    void FUN_001c2130(void *, float);
    void FUN_0025e930(int, int, int);
    int FUN_001c0ce8(void *, int);
}
inline DispVt *display(DispCtx *p) { return static_cast<DispVt *>(p->obj); }
inline void change(DispCtx *p, int state)
{
    p->state = state;
    switch (p->state) {
        case 0: display(p)->fn1(); break;
        case 1: display(p)->fn1(); break;
        case 2: case 4: p->unk8 = 9; break;
        case 3: break;
    }
}
extern "C" void FUN_00262c00(DispCtx *p)
{
    switch (p->state) {
        case 2:
            if (--p->unk8 <= 0) {
                if (p->unkc >= 0 && FUN_001c0010(DAT_003eaad8, p->unkc))
                    return;
                if (p->unkc >= 0)
                    FUN_001c0018(DAT_003eaad8, &p->unkc);
                p->unkc = -1;
                change(p, 3);
                }
            return;
        case 4:
            if (--p->unk8 <= 0)
                change(p, 5);
            return;
        default:
            if (!p->state) {
                switch (display(p)->mode) {
                    case 0:
                        FUN_001c2130(DAT_003eaad8, 0.3f);
                        change(p, 4);
                        break;
                    case 1: case 2: case 3: case 4:
                break;
            case 5: case 6:
                        DAT_003ba2c8 = DAT_003ba2c8 * 214013 + 2531011;
                        DAT_003f3ab8 = (int)((DAT_003ba2c8 >> 16) & 0x7fff) % 5;
                        FUN_0025e930(1, 0, 0);
                        FUN_001c2130(DAT_003eaad8, 0.3f);
                        change(p, 2);
                        if (!DAT_003a490d) {
                            DispVt *obj = display(p);
                            p->unkc = FUN_001c0ce8(DAT_003eaad8, *obj->items[obj->index] + 50);
                            } else {
                            p->unk8 = 15;
                            }
                        break;
                    }
                }
            display(p)->update();
            break;
    }
}
