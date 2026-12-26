/* HSTMATCH module=EBOOT.BIN start=0x002528ac end=0x00252c84 symbol=FUN_002528ac lang=c++ rodata=0x002ca68c */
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
    extern char DAT_0034179c[];
    extern unsigned DAT_00310fc8;
    extern int DAT_0034a788;
    extern unsigned char DAT_002fbef9;
    int FUN_001b1f7c(void *, int);
    void FUN_001b1f84(void *, int *);
    void FUN_001b3ea4(void *, float);
    void FUN_0024e6cc(int, int, int);
    int FUN_001b2bb8(void *, int);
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
extern "C" void FUN_002528ac(DispCtx *p)
{
    switch (p->state) {
        case 2:
            if (--p->unk8 <= 0) {
                if (p->unkc >= 0 && FUN_001b1f7c(DAT_0034179c, p->unkc))
                    return;
                if (p->unkc >= 0)
                    FUN_001b1f84(DAT_0034179c, &p->unkc);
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
                        FUN_001b3ea4(DAT_0034179c, 0.3f);
                        change(p, 4);
                        break;
                    case 1: case 2: case 3: case 4:
                break;
            case 5: case 6:
                        DAT_00310fc8 = DAT_00310fc8 * 214013 + 2531011;
                        DAT_0034a788 = (int)((DAT_00310fc8 >> 16) & 0x7fff) % 5;
                        FUN_0024e6cc(1, 0, 0);
                        FUN_001b3ea4(DAT_0034179c, 0.3f);
                        change(p, 2);
                        if (!DAT_002fbef9) {
                            DispVt *obj = display(p);
                            p->unkc = FUN_001b2bb8(DAT_0034179c, *obj->items[obj->index] + 50);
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
