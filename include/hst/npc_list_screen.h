/* The NPC list of the lobby map with the members its per-frame update uses; hst/npc_list.h has the view of the sources
   that open and fill it. C++ only. */
#ifndef HST_NPC_LIST_SCREEN_H
#define HST_NPC_LIST_SCREEN_H

#include "hst/npc_list.h"
#include "hst/status_overlay.h"

/* A panel of the menu: hidden and updated through its virtual methods. */
struct ListPanel {
    virtual void d0();
    virtual void Hide(int hidden);  /* +0x0c */
    virtual void Update();          /* +0x10 */
    virtual void d3();
    virtual void d4();
    virtual void SetPriority(int priority); /* +0x1c */
};

struct CursorPanel : ListPanel {
    char pad04[0xdc - 4];
    int item;                       /* 0x0dc item under the cursor */
};

struct ListLayerData {
    char pad04[0x2c];
};

/* Where a layer stands; the second base of a layer. */
struct ListPlace {
    NpcListMatrix matrix;           /* 0x00 */
    void *parent;                   /* 0x40 */
    char pad44[4];
    float scale;                    /* 0x48 */
};

struct ListLayer : ListPanel, ListLayerData, ListPlace {
};

struct ScrollBar {
    char pad00[0xd8];
    int lines;                      /* 0xd8 */
    int page;                       /* 0xdc */
    float position;                 /* 0xe0 */
    void SetPages(int count, int perPage) { lines = count; page = perPage; }
};

/* Digits of a number. */
struct Digits {
    char pad000[0x118];
    int align;                      /* 0x118 */
};

/* A sprite shows one of its frames. */
struct ListSprite {
    char pad00[0x20];
    void *part;                     /* 0x20 bar or digits */
    int frame;                      /* 0x24 */
    int firstFrame;                 /* 0x28 */
    void SetFrame(int i) { frame = firstFrame + i; }
};

struct ClearOverlay {
    virtual void d0();
    virtual void Hide(int hidden);
    virtual void Update();          /* +0x10 */
    char pad04[0x5c - 4];
    int timer;                      /* 0x5c */
    int sound;                      /* 0x60 */
    OverlayEntity *entity;          /* 0x64 */

    bool Finished() const { return timer < 0 || entity->unk78 <= 0.0f; }
};

enum NpcListState { LIST_SCROLL_UP, LIST_SCROLL_DOWN, LIST_STILL };
enum NpcClearState { CLEAR_NONE, CLEAR_SEAL, CLEAR_LOBBY };

struct NpcListScreen {
    char pad000[0x3c];
    ListPanel layout;               /* 0x03c */
    char pad040[0x90 - 0x40];
    unsigned char closing;          /* 0x090 */
    char pad091[3];
    int kind;                       /* 0x094 list on show */
    RowVec rows[NPC_KINDS];         /* 0x098 */
    int total[NPC_KINDS];           /* 0x110 */
    int done[NPC_KINDS];            /* 0x138 */
    int doneCount;                  /* 0x160 */
    int count;                      /* 0x164 */
    unsigned char left;             /* 0x168 the list was left */
    unsigned char accepted;         /* 0x169 a place was chosen */
    unsigned char lobby;            /* 0x16a */
    unsigned char room;             /* 0x16b */
    int state;                      /* 0x16c */
    int slide;                      /* 0x170 frame of the scrolling */
    char pad174[0x180 - 0x174];
    NpcListMatrix card[NPC_CARDS];  /* 0x180 matrix of each card's layer */
    int slideFrames;                /* 0x380 */
    CursorPanel *cursorPanel;       /* 0x384 */
    unsigned char scrolled;         /* 0x388 */
    unsigned char asking;           /* 0x389 */
    unsigned char noticeOnly;       /* 0x38a the player is there already */
    char pad38b;
    ListPanel *help;                /* 0x38c */
    unsigned repeat[6];             /* 0x390 */
    int cursor[NPC_KINDS];          /* 0x3a8 */
    int scroll[NPC_KINDS];          /* 0x3d0 */
    int lastItem;                   /* 0x3f8 */
    float volume;                   /* 0x3fc */
    int clearState;                 /* 0x400 */
    int clearStep;                  /* 0x404 */
    unsigned char faded;            /* 0x408 */
    char pad409[0x418 - 0x409];
    int clearFrames;                /* 0x418 */
    char seal[0x4a8 - 0x41c];       /* 0x41c */
    ClearOverlay *lobbyClear;       /* 0x4a8 */
};

#endif
