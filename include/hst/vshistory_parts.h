/* The four parts of the ad-hoc VS-history screen (hst/vshistory.h) and the widgets they own. C++ only. */
#ifndef HST_VSHISTORY_PARTS_H
#define HST_VSHISTORY_PARTS_H

#include "hst/vshistory.h"

/* Widget of a part: slot 1 switches it off or on. */
struct HistoryWidget {
    virtual void m0();
    virtual void m1(bool off);
    virtual void m2();
};

struct HistoryMenu : HistoryWidget {
    char pad04[0xdc - 0x04];
    int choice;                  /* 0xdc index into the sound table */
};

struct HistoryScroll {
    virtual void m0();
    virtual void m1(int hidden);
    char pad04[0xd8 - 0x04];
    int count;                   /* 0xd8 rows of the list */
    int visible;                 /* 0xdc rows shown at once */
    float value;                 /* 0xe0 first row shown */
};

struct HistoryTextBox {
    char pad00[0xf8];
    char *text;                  /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int unk138;                  /* 0x138 */
};

/* Common base of the parts: slot 1 starts a part, slot 2 steps it. */
struct HistoryPart {
    virtual ~HistoryPart();
    virtual void m1();
    virtual void m2();
};

struct CommonPanel : HistoryPart {
    virtual ~CommonPanel();
    char pad04[0x60 - 0x04];
    HistoryWidget *w60;          /* 0x60 */
    HistoryWidget *w64;          /* 0x64 */
    HistoryWidget *w68;          /* 0x68 */
    HistoryWidget *w6c;          /* 0x6c */
    char pad70[0xd4 - 0x70];
    HistoryWidget *wd4;          /* 0xd4 */
    char padd8[0xe0 - 0xd8];
    bool active;                 /* 0xe0 set while this part takes the input */
    char pade1[0xec - 0xe1];
};

struct Page1 : HistoryPart {
    virtual ~Page1();
    char pad04[0x170 - 0x04];
    HistoryTextBox *box170;      /* 0x170 */
    HistoryTextBox *box174;      /* 0x174 */
    HistoryMenu *menu;           /* 0x178 */
    bool active;                 /* 0x17c set while this part takes the input */
    char pad17d[0x77d - 0x17d];
    char line1[0x80];            /* 0x77d the player's text in two lines */
    char line2[0x87];            /* 0x7fd */
    int unk884;                  /* 0x884 */
    char pad888[0x1704 - 0x888];
};

struct Page2 : HistoryPart {
    virtual ~Page2();
    char pad04[0x358 - 0x04];
    HistoryWidget *list;         /* 0x358 */
    int unk35c;
    bool active;                 /* 0x360 set while this part takes the input */
    char pad361[0x1668 - 0x361];
    int unk1668;                 /* 0x1668 the sum of the two is the entry that is chosen */
    int unk166c;                 /* 0x166c */
    char pad1670[0x1694 - 0x1670];
};

struct Page3 : HistoryPart {
    virtual ~Page3();
    char pad0004[0x1034 - 0x04];
    HistoryWidget *selector;     /* 0x1034 */
    HistoryScroll *scroll;       /* 0x1038 */
    bool active;                 /* 0x103c set while this part takes the input */
    char pad103d[0x30c0 - 0x103d];
    int unk30c0;                 /* 0x30c0 */
    bool side_flag;              /* 0x30c4 */
    bool unk30c5;                /* 0x30c5 */
    char pad30c6[2];
    int unk30c8;                 /* 0x30c8 */
    int unk30cc;                 /* 0x30cc first row shown */
    int unk30d0;                 /* 0x30d0 */
    char pad30d4[0x30f0 - 0x30d4];
    CountRow rows[2];            /* 0x30f0 */
    char pad3108[0x3138 - 0x3108];
    bool NotFlag() { return !side_flag; }
};

#endif
