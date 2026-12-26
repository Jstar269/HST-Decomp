/* HSTMATCH module=EBOOT.BIN start=0x002a2488 end=0x002a2694 symbol=FUN_002a2488 lang=c++ rodata=0x002cc010 helpers=FUN_002a0b30@0x002a0b30-0x002a0b5c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Log call, empty in this build. */
extern "C" {
static void FUN_002a0b30(...)
{
}
}

#include "hst/menu_lady.h"

enum { NOTICE_NEW = 4 };
enum { STAMPS = 12 };

/* What the player owns. */
struct StampEntry {
    unsigned char state;
    unsigned char flags[4];
};
struct Owned {
    char pad0000[0xff3];
    unsigned char music[10];                /* 0x0ff3 */
    char pad0ffd[0x3444 - 0xffd];
    StampEntry stamps[STAMPS];              /* 0x3444 */

    StampEntry *GetStamp(int i)
    {
        if (i >= 0 && i < STAMPS)
            return &stamps[i];
        return 0;
    }
};
struct SaveData {
    char pad00[0x80];
    Owned owned;                            /* 0x80 */
};

extern "C" {
extern SaveData *DAT_003415a8;
void FUN_002a1898(MenuLady *, TalkRow *, unsigned char);
void FUN_0021bf00(float x, float y, LobbyPane *);
void FUN_0021bf24(LobbyPane *, int kind, int);
void FUN_002216cc(LobbyModels *);
}

enum { VIEW_MUSIC = 0, VIEW_STAMP = 1, VIEW_MODELS = 2 };

/* Gives the player what the line promises and shows it. */
static inline void Show(LobbyView *view, int kind)
{
    view->shown = kind;
    if (kind != VIEW_MODELS) {
        if (kind == VIEW_STAMP) {
            DAT_003415a8->owned.GetStamp(kind)->state = NOTICE_NEW;
        } else if (kind == VIEW_MUSIC) {
            DAT_003415a8->owned.music[0] = NOTICE_NEW;
            DAT_003415a8->owned.music[1] = NOTICE_NEW;
        }
    }
    FUN_0021bf00(100.0f, 136.0f, view->pane);
    if (kind == VIEW_MODELS)
        FUN_002216cc(view->models);
    else if (kind == VIEW_STAMP)
        FUN_0021bf24(view->pane, 13, 0);
    else if (kind == VIEW_MUSIC)
        FUN_0021bf24(view->pane, 8, 0);
}

/* Puts the character into a state and starts what belongs to it. */
extern "C" void FUN_002a2488(MenuLady *self, int state)
{
    self->state = state;
    self->frame = 0;
    switch (self->state) {
    case LADY_IDLE:
        self->busy = 0;
        break;
    case LADY_TALK:
        self->line = 0;
        self->closed = 0;
        FUN_002a1898(self, self->talk->Row(self->group, self->line), 0);
        break;
    case LADY_TALK_END:
        self->line = 0;
        FUN_002a1898(self, self->talk->Row(self->group, self->line), 1);
        break;
    case LADY_VIEW:
        Show(self->view, self->talk->Kind(self->group, self->line) - 1);
        break;
    case LADY_VOICE:
    case LADY_LETTER:
        break;
    }
}
