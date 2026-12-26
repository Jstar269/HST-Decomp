/* The main menu (MainMenu::Resource): the wheel and its pages. Names provisional. */
#ifndef HST_MAIN_MENU_H
#define HST_MAIN_MENU_H

/* What the main menu shows. */
enum { MENU_WHEEL, MENU_PAGE_1, MENU_PAGE_2, MENU_PAGE_3, MENU_PAGE_4 };

struct MenuPanel { virtual void v0(); virtual void v1(int on); };
struct MenuPage {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool IsOpen();
};
struct MenuCell { int a; int b; int c; int d; };
/* The main menu's own object: a wheel of six entries, its state and the pages it opens. */
struct MainMenuResource {
    char pad00[0x54];
    int state;              /* 0x54 */
    int prev_state;
    int pad5c;
    int timer;              /* 0x60 frames in this state */
    int pad64;
    MenuPanel *panel;
    unsigned int *colors[6];
    int w84;
    int w88;
    char pad8c[0x90 - 0x8c];
    MenuCell cell90;
    char padA0[0xd4 - 0xa0];
    int cur;                /* 0xd4 entry of the wheel */
    int next;               /* 0xd8 entry it turns to */
    unsigned int repeat_left;
    unsigned int repeat_right;
    char padE4[0x114 - 0xe4];
    int w114[4];
    MenuCell c124;
    MenuCell c134;
    MenuCell c144;
    MenuCell c154;
    char pad164[0x16c - 0x164];
    unsigned int *color;
    char pad170[0x178 - 0x170];
    float f178;
    char pad17c[0x270 - 0x17c];
    float f270;             /* 0x270 position shown */
    float f274;             /* 0x274 position to reach */
    char pad278[0x290 - 0x278];
    char sub290[0x510 - 0x290];
    float f510;             /* 0x510 frames of a turn */
    char pad514[0x51c - 0x514];
    int unk51c;
    int mode;               /* 0x520 MENU_ */
    unsigned char flag524;
    char pad525[0x530 - 0x525];
    char sub530[0xbbc];
    unsigned char open10ec;
    char pad10ed[0x1110 - 0x10ed];
    char obj1110[4];
};

#endif
