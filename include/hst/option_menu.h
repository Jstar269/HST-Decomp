/* Rule menu of a wireless game (six rows, three text lines, three target items): the menu object and its widgets.
   Field names are a guess from the sources that use them. */
#ifndef HST_OPTION_MENU_H
#define HST_OPTION_MENU_H

#include "hst/target_items.h"

struct MenuPart {
    virtual void s0();
    virtual void Show(bool on);          /* slot 1 */
};

/* Finger cursor over the rows. */
struct MenuCursor {
    virtual void s0();
    virtual void Show(bool on);          /* slot 1 */
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void Refresh();             /* slot 10 */
    char pad04[0xd8 - 4];
    int mode;                           /* 0xd8 */
    char paddc[0x114 - 0xdc];
    unsigned char changed;              /* 0x114 */
    void SetMode(int m) { mode = m; changed = 1; }
};

struct MenuText {
    char pad00[0xf8];
    const char *text;                   /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int align;                          /* 0x138 */
};

struct MenuLine {
    MenuText *text;
    void *unk4;
};

enum { OPTION_MENU_LINES = 3 };

struct OptionMenu {
    virtual void s0();
    virtual void s1();
    virtual void Update();              /* slot 2 */
    char pad04[0x58 - 4];
    MenuCursor *cursor;                 /* 0x58 */
    char pad5c[4];
    int state;                          /* 0x60 */
    unsigned char enabled;              /* 0x64 */
    unsigned char altFlag;              /* 0x65 */
    char pad66[2];
    int frames;                         /* 0x68 */
    char pad6c[0x70 - 0x6c];
    MenuPart *arrow;                    /* 0x70 */
    MenuPart *rulePage;                 /* 0x74 */
    MenuPart *startPage;                /* 0x78 */
    char pad7c[0xac - 0x7c];
    MenuLine lines[OPTION_MENU_LINES];  /* 0xac */
    char padc4[0xe0 - 0xc4];
    int players;                        /* 0xe0 */
    char pade4[0x250 - 0xe4];
    unsigned rules;                     /* 0x250 */
    char pad254[0x2f0 - 0x254];
    TargetCtx targets;                  /* 0x2f0 */
    char pad5cc[0x5d0 - 0x2f0 - sizeof(TargetCtx)];
    int selected;                       /* 0x5d0 */
};

#endif
