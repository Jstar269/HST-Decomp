/* HSTMATCH module=hstp_trans_main.prx start=0x001eb67c end=0x001ee644 symbol=__ct__11ResultPanelFv lang=c++ */
/* Reconstruction by an AI agent: port of result_panel_ctor_001dd458.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the result scene (include/hst/result_scene.h is its C view): every animator is cleared by its own
   constructor and every slot of the member arrays starts out empty; the scene starts in mode 2, before the first
   update. */
#include "hst/animator.h"
#define AnimatorInit FUN_0022664c

enum { MODE_NOT_STARTED = 2 };

struct PanelAnim;
extern "C" void *AnimatorInit(PanelAnim *);

struct PanelAnim {
    Animator state;
    PanelAnim() { AnimatorInit(this); }
};

struct PartSlot {
    void *part;
    PartSlot() : part(0) {}
};

struct ColorSlot {
    void *color;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    ColorSlot() : color(0), unk04(0), unk08(0), unk0c(0), unk10(0) {}
};

struct TextSlot {
    void *text;
    int unk04;
    int unk08;
    TextSlot() : text(0), unk04(0), unk08(0) {}
};

struct B_0001f06c {
    B_0001f06c();
    virtual void Destroy();
    virtual void Update();
    char pad04[0x3c - 4];
};

struct ResultPanel : B_0001f06c {
    int part3c;                         /* 0x3c */
    int part40;                         /* 0x40 */
    int mode;                           /* 0x44 */
    PanelAnim anim48;                   /* 0x48 */
    char padd4[0xd8 - 0xd4];
    PartSlot partsd8[1];                /* 0xd8 */
    ColorSlot slotsdc[5];               /* 0xdc */
    char pad140[0x168 - 0x140];
    PanelAnim anim168;                  /* 0x168 */
    char pad1f4[0x1f8 - 0x1f4];
    PartSlot parts1f8[5];               /* 0x1f8 */
    ColorSlot slots20c[20];             /* 0x20c */
    char pad39c[0x3ac - 0x39c];
    PanelAnim anim3ac;                  /* 0x3ac */
    bool flag438;                       /* 0x438 */
    char pad439[0x43c - 0x439];
    PanelAnim anim43c;                  /* 0x43c */
    PanelAnim anim4c8;                  /* 0x4c8 */
    PanelAnim anim554;                  /* 0x554 */
    PanelAnim anim5e0;                  /* 0x5e0 */
    PanelAnim anim66c;                  /* 0x66c */
    PanelAnim anim6f8;                  /* 0x6f8 */
    PanelAnim anim784;                  /* 0x784 */
    char pad810[0x814 - 0x810];
    PartSlot parts814[1];               /* 0x814 */
    ColorSlot slots818[6];              /* 0x818 */
    TextSlot texts890[1];               /* 0x890 */
    PanelAnim anim89c;                  /* 0x89c */
    PanelAnim anim928;                  /* 0x928 */
    char pad9b4[0x9b8 - 0x9b4];
    PartSlot parts9b8[5];               /* 0x9b8 */
    ColorSlot slots9cc[123];            /* 0x9cc */
    TextSlot texts1368[4];              /* 0x1368 */
    TextSlot texts1398[60];             /* 0x1398 */
    char pad1668[0x1760 - 0x1668];
    PartSlot parts1760[1];              /* 0x1760 */
    ColorSlot slots1764[9];             /* 0x1764 */
    TextSlot texts1818[3];              /* 0x1818 */
    PanelAnim anim183c;                 /* 0x183c */
    PanelAnim anim18c8;                 /* 0x18c8 */
    int part1954;                       /* 0x1954 */
    char pad1958[0x1960 - 0x1958];
    PartSlot parts1960[3];              /* 0x1960 */
    ColorSlot slots196c[16];            /* 0x196c */
    TextSlot texts1aac[1];              /* 0x1aac */
    TextSlot texts1ab8[3];              /* 0x1ab8 */
    int grid[21];                       /* 0x1adc */
    char pad1b30[0x1b34 - 0x1b30];
    PanelAnim anim1b34;                 /* 0x1b34 */
    PanelAnim anim1bc0;                 /* 0x1bc0 */
    PanelAnim anim1c4c;                 /* 0x1c4c */
    PanelAnim anim1cd8;                 /* 0x1cd8 */
    int part1d64;                       /* 0x1d64 */
    char pad1d68[0x1d6c - 0x1d68];
    PartSlot parts1d6c[5];              /* 0x1d6c */
    ColorSlot slots1d80[8];             /* 0x1d80 */
    TextSlot texts1e20[22];             /* 0x1e20 */
    PanelAnim anim1f28;                 /* 0x1f28 */
    PanelAnim anim1fb4;                 /* 0x1fb4 */
    PanelAnim anim2040;                 /* 0x2040 */
    PanelAnim anim20cc;                 /* 0x20cc */
    PanelAnim anim2158;                 /* 0x2158 */
    char pad21e4[0x21e8 - 0x21e4];
    PartSlot parts21e8[1];              /* 0x21e8 */
    ColorSlot slots21ec[10];            /* 0x21ec */
    TextSlot texts22b4[1];              /* 0x22b4 */
    char pad22c0[0x22c4 - 0x22c0];
    PanelAnim anim22c4;                 /* 0x22c4 */
    char pad2350[0x2354 - 0x2350];
    int slotIndex;                      /* 0x2354 */
    int pulseC;                         /* 0x2358 */
    char pad235c[0x2360 - 0x235c];
    PartSlot parts2360[1];              /* 0x2360 */
    ColorSlot slots2364[12];            /* 0x2364 */
    TextSlot texts2454[1];              /* 0x2454 */
    char pad2460[0x2468 - 0x2460];
    PartSlot parts2468[1];              /* 0x2468 */
    ColorSlot slots246c[1];             /* 0x246c */
    PanelAnim anim2480;                 /* 0x2480 */
    char pad250c[0x2510 - 0x250c];
    PartSlot parts2510[1];              /* 0x2510 */
    ColorSlot slots2514[1];             /* 0x2514 */
    int countdown2528;                  /* 0x2528 */
    PanelAnim anim252c;                 /* 0x252c */
    int part25b8;                       /* 0x25b8 */
    PartSlot parts25bc[5];              /* 0x25bc */
    ColorSlot slots25d0[23];            /* 0x25d0 */
    PanelAnim anim279c;                 /* 0x279c */
    PanelAnim anim2828;                 /* 0x2828 */
    int pulseA;                         /* 0x28b4 */
    int pulseB;                         /* 0x28b8 */

    ResultPanel();
    virtual void Destroy();
    virtual void Update();
};

ResultPanel::ResultPanel() : part3c(0), part40(0)
{
    mode = MODE_NOT_STARTED;
    flag438 = false;
    part1954 = 0;
    part1d64 = 0;
    countdown2528 = 0;
    slotIndex = 0;
    pulseC = 0;
    part25b8 = 0;
    pulseA = 0;
    pulseB = 0;
}
