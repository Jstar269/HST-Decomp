/* HSTMATCH module=hstp_trans_main.prx start=0x001d4a00 end=0x001d4be0 symbol=FUN_001d4a00 lang=c++ */
/* Reconstruction by an AI agent: port of FUN_001c6608.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Display {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct Panel {
    int pad0, mode, time;
    char pad0c[0x20 - 12];
    Display *display;
    char pad24[0x61 - 0x24];
    unsigned char visible, pending, active;
    char pad64[0xfc - 0x64];
    int limit;
};
struct Scene { char pad[0x15c]; Panel *panel; };

extern "C" {
extern int DAT_003f3b4c;
extern char DAT_003ba4b0[];
extern void FUN_001d474c(Scene *self);
extern int FUN_00050e10(char *name);
extern void FUN_00051d38(int id, float f);
extern void FUN_00051e30(int id, int a, int b, int c, int d, int e, int f);
extern void FUN_00052354(void *tex, float u0, float v0, float x0, float y0,
                         float u1, float v1, float x1, float y1, float z,
                         unsigned color);
extern void FUN_000522c0(int id);
extern void FUN_00050cac(char *msg, float v);
extern void FUN_002a2db8(int tex);
}

extern "C" void FUN_001d4a00(Scene *self)
{
    Panel *p = self->panel;
    int mode;
    int b;

    b = 0;
    b = p->mode == 0xc;
    if (b)
        b = p->time < p->limit;
    if (b) {
        FUN_001d474c(self);
        return;
    }

    if (p->visible != 0) {
        if (p->visible != 0) {
            if (p->pending != 0) {
                FUN_00050cac(DAT_003ba4b0, 3999.89990234375f);
                p->pending = 0;
            } else {
                int tex = FUN_00050e10(DAT_003ba4b0);
                if (tex != 0) {
                    unsigned char col[4];
                    int i;
                    int packed;
                    float y;

                    FUN_00051d38(tex, 0.0f);
                    col[0] = 128;
                    col[1] = 128;
                    col[2] = 128;
                    col[3] = 128;
                    y = 0.0f;
                    FUN_00051e30(tex, 0, 0, 0x1e0, 0x110, 0, 0);
                    packed = *(int *)col;
                    for (i = 0; i < 4; i++) {
                        FUN_00052354((void *)tex, y, 0.0f, y, 0.0f,
                                     y + 120.0f, 272.0f, y + 120.0f, 272.0f,
                                     0.0f, packed);
                        y = y + 120.0f;
                    }
                    FUN_000522c0(tex);
                }
            }
        }
    }
    mode = p->mode;

    switch (mode) {
    case 2:
        if (p->active != 0)
            p->display->v3();
        break;
    case 0xc:
        if (DAT_003f3b4c != 0) {
            if (p->time >= p->limit)
                FUN_002a2db8(DAT_003f3b4c);
        }
        break;
    }
}
