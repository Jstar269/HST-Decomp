/* HSTMATCH module=hstp_trans_main.prx start=0x0026e73c end=0x0026e800 symbol=FUN_0026e73c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h1, Gemini 4 Neon, high); exact match verified; names and types await human review. */

extern "C" {
extern void *DAT_003751d4;
extern char DAT_003eaad8;
extern void FUN_0001dc34(void *mgr, int flag);
extern void FUN_0001de88(void *mgr, int flag, int val);
extern void FUN_001c2130(void *obj, float t);
}

struct SubObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

struct ScreenObj {
    char pad00[0x40];
    SubObj *sub;
    int mode;
    int timer;
};

extern "C" void FUN_0026e73c(ScreenObj *self, int mode)
{
    FUN_0001dc34(DAT_003751d4, 0x2000);
    FUN_0001de88(DAT_003751d4, 0x2000, 1);
    FUN_0001dc34(DAT_003751d4, 0x4000);
    FUN_0001de88(DAT_003751d4, 0x4000, 1);
    self->mode = mode;
    self->timer = 0;
    switch (self->mode) {
    case 0:
        self->sub->v6();
        break;
    case 1:
        FUN_001c2130(&DAT_003eaad8, 0.25f);
        break;
    }
}
