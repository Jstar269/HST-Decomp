/* The title resource (name from its error texts): textures, panels, menu and logo of the title screen. C++ only. */
#ifndef HST_TITLE_RESOURCE_H
#define HST_TITLE_RESOURCE_H

#include "hst/vshistory.h"

struct TitleTexture {
    char pad00[0x48];
};

struct TitleModel {
    char pad00[0x80];
    float frame;            /* 0x80 */
    char pad84[0xc0 - 0x84];
    bool loop;              /* 0xc0 */
    char padc1[0xc4 - 0xc1];
    float speed;            /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float startSpeed;       /* 0xd0 */
};

/* The list "start, continue, ..." of the title screen. */
struct TitlePanel {
    virtual void unk0();
    virtual void Hide(int hidden);
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void Open();
    virtual void Step();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void Refresh();
#ifdef HST_TITLE_SHARING    /* hstp_trans_main.prx opens the panel in steps */
    char pad004[0x60 - 4];
    float x;                /* 0x060 */
    float y;                /* 0x064 */
    char pad068[0x138 - 0x68];
    int phase;              /* 0x138 */
    char pad13c[0x1c0 - 0x13c];
    int openFrames;         /* 0x1c0 */
#else
    char pad004[0xdc - 4];
    int selected;           /* 0x0dc */
    char pad0e0[0x138 - 0xe0];
    int phase;              /* 0x138 */
#endif
};

/* The question of the install screen. */
struct TitleDialog {
    char pad00[0xdc];
    int answer;             /* 0xdc */
    char pade0[0xe8 - 0xe0];
    bool closed;            /* 0xe8 */
};

/* The install screen that is part of the resource. */
struct TitleInstall {
    virtual void unk0();
    virtual void unk1();
    virtual void Update();
    virtual void Draw();
    char pad04[0x54 - 4];
    TitleDialog *question;  /* 0x54 */
    char pad58[0xa0 - 0x58];
};

struct TitleSaveState;
struct TitleText;

struct TitleResource {
    void *vtable;           /* 0x000 */
    char pad004[0x54 - 4];
    TitleTexture *textures; /* 0x054: the picture and the strip below it */
    TitleSaveState *saveState; /* 0x058 */
    TitlePanel *panel;      /* 0x05c */
    TitleText *text;        /* 0x060 */
    int frame;              /* 0x064 */
    StrPair message;        /* 0x068 */
    int random;             /* 0x080 */
    int unk84;              /* 0x084 */
    int idleFrames;         /* 0x088 */
    TitleModel *logo;       /* 0x08c */
    int state;              /* 0x090 */
    int lastState;          /* 0x094 */
    char pad98[0xa0 - 0x98];
    TitleInstall install;   /* 0x0a0 */
    char textBuffer[0x400]; /* 0x140 */
};

#endif
