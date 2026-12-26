/* HSTMATCH module=EBOOT.BIN start=0x001a2450 end=0x001a3fe0 symbol=FUN_001a2450 lang=c++ rodata=0x002c2e4c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Buttons of the character confirmation screen: on the main row, in its menu, and on each page of the menu. */
#include "hst/kak_manager.h"
#include "hst/pad_state.h"

/* States of the screen (KakManager::state) and the ones that follow them (KakManager::next). */
enum {
    KAK_MAIN = 2, KAK_MENU = 3, KAK_OPTIONS = 4, KAK_PRIZES = 5, KAK_COURTS = 9, KAK_SHOTS = 10, KAK_ITEMS = 11,
    KAK_PAGE_12 = 12, KAK_PAGE_14 = 14, KAK_WAIT = 15, KAK_BACK = 22, KAK_START = 24
};

enum { SOUND_MOVE = 1, SOUND_OK = 3, SOUND_CANCEL = 4, SOUND_ERROR = 5, SOUND_VIEW = 6 };
enum { PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80, PAD_L = 0x100, PAD_R = 0x200 };
enum { SCENE_4 = 4, ITEM_PAIRS = 21, ITEM_ROWS = 2, ITEM_CELLS = 3, COURT_SOUND = 80 };

/* Two items of one group exclude each other. */
struct ItemPair {
    int group;
    int item;
};

struct MsgList { void *list; };

struct MsgManager {
    char pad00[0x58];
    MsgList *lists;         /* 0x58 */
};

extern "C" {
extern PadState *DAT_002cfc8c;
extern char DAT_0034179c[];
extern MsgManager *DAT_003415ac;
extern int DAT_0034a678;
extern const ItemPair DAT_002c2d70[ITEM_PAIRS];

bool FUN_0001ea64(PadState *, int *, unsigned, int, unsigned);
bool FUN_001fe080(int *, unsigned, unsigned);
void FUN_0001e23c(PadState *, unsigned, int);
void FUN_001b1c44(void *, int);
void FUN_001b3ea4(void *, float);
bool FUN_001b1f7c(void *, int);
void FUN_001b1f84(void *, int *);
int FUN_001b2bb8(void *, int);
void FUN_0019da6c(int);
void FUN_001fe0f4(int);
char *FUN_001fea10(int, int, int);
void FUN_00114168(MsgManager *, int, char *, int, int);
void FUN_00115040(MsgManager *, int, char *, int, int);
void FUN_0010b8cc(void *, int, int);
int FUN_001fed8c(int, int, int, int);
void FUN_001fedc4(int *, int *, int, int, int, int);
void FUN_001a5a1c(int *, int *, int, int, int, KakNames *, int);
void FUN_001a5808(int *, int *, int, int, int, KakNames *, int);
int FUN_001a2370(KakManager *);
void FUN_001a3fe0(KakManager *);
void FUN_001a4180(KakManager *);
void FUN_001a41ac(KakManager *, int);
void FUN_001a41b4(KakManager *, int);
void FUN_001a41d0(KakManager *, int);
void FUN_001a4224(KakManager *);
void FUN_001a4278(KakManager *, int);
void FUN_001a4294(KakManager *, int);
void FUN_001a429c(KakManager *, int);
void FUN_001a42b8(KakManager *, int);
void FUN_001a44a4(KakManager *);
void FUN_001a4578(KakManager *, int);
void FUN_001a4580(KakManager *, int);
void FUN_001a4954(KakManager *, int);
void FUN_001a4998(KakManager *, int);
int FUN_001a49f4(KakManager *, int);
int FUN_001a4a0c(KakManager *);
int FUN_001a4b74(KakManager *, int);
int FUN_001a4bc8(KakManager *, int);
void FUN_001aee54(KakPages *, int);
void FUN_001af0d8(KakPages *);
void FUN_001af218(KakPages *);
void FUN_001af30c(KakPages *);
void FUN_001af400(KakPages *);
void FUN_001af500(KakPages *);
void FUN_001af600(KakPages *);
void FUN_001af6f4(KakPages *);
void FUN_001af6fc(KakPages *);
void FUN_001af704(KakPages *);
void FUN_001af80c(KakPages *);
void FUN_001af8d8(KakPages *);
void FUN_001af8e4(KakPages *);
void FUN_001af9f4(KakPages *);
void FUN_001afa00(KakPages *);
void FUN_001afa0c(KakPages *);
void FUN_001afa18(KakPages *);
void FUN_001a2450(KakManager *);
}

static inline bool Pressed(int state) { return state == 0; }

/* A held button of the pad: true at once, and after nine frames every second frame. */
static inline bool Repeat(int *held, unsigned button) { return FUN_0001ea64(DAT_002cfc8c, held, button, 2, 9); }

static inline void Sound(int id) { FUN_001b1c44(DAT_0034179c, id); }

/* Leaves the screen for another scene. */
static inline void Leave(KakManager *self, int next)
{
    self->next = next;
    FUN_0019da6c(next);
    if (DAT_0034a678 == SCENE_4)
        FUN_001b3ea4(DAT_0034179c, 1.0f / 3.0f);
    FUN_001fe0f4(1);
}

/* Waits for the other console. */
static inline void WaitForPeer(KakManager *self)
{
    self->next = KAK_WAIT;
    FUN_001aee54(&self->pages, 1);
    FUN_00114168(DAT_003415ac, 1, FUN_001fea10(17, 11, 1), 0, 0);
}

/* Closes the menu and whatever page of it is open. */
static inline void CloseMenu(KakManager *self)
{
    FUN_001a4294(self, 0);
    FUN_001a41d0(self, 0);
    FUN_001a42b8(self, 0);
    FUN_001a4578(self, 0);
    FUN_001a4580(self, 0);
    FUN_001a41ac(self, 0);
    self->next = KAK_MAIN;
    FUN_001a3fe0(self);
}

static inline void BackToMenu(KakManager *self)
{
    self->next = KAK_MENU;
    FUN_001af0d8(&self->pages);
}

static inline const ItemPair *FindPair(int i)
{
    if (i >= 0 && i < sizeof(DAT_002c2d70) / sizeof(DAT_002c2d70[0]))
        return &DAT_002c2d70[i];
    return 0;
}

void FUN_001a2450(KakManager *self)
{
    switch (self->state) {
    case KAK_MAIN: {
        int old = self->unk2bc;
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        Repeat(&self->heldUp, PAD_UP);
        Repeat(&self->heldDown, PAD_DOWN);
        bool l = FUN_001fe080(&self->unke4, PAD_L, PAD_R);
        bool r = FUN_001fe080(&self->unke8, PAD_R, PAD_L);
        if (DAT_002cfc8c->byte8b.st2 == 0) {
            if (self->unk4d || self->unk4e) {
                Sound(SOUND_ERROR);
            } else if (self->online) {
                if (FUN_001a4bc8(self, 3)) {
                    Sound(SOUND_CANCEL);
                    WaitForPeer(self);
                } else {
                    Sound(SOUND_ERROR);
                }
            } else {
                Sound(SOUND_CANCEL);
                Leave(self, KAK_BACK);
            }
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            int kind = self->kinds[self->unk2bc];
            if (self->kindOn[self->unk2bc]) {
                Sound(SOUND_OK);
                switch (kind) {
                case 3:
                    self->next = KAK_PAGE_14;
                    FUN_00114168(DAT_003415ac, 1, FUN_001fea10(17, 11, 0), 0, 0);
                    FUN_0010b8cc(DAT_003415ac->lists->list, 0, 0);
                    FUN_001aee54(&self->pages, 1);
                    self->timeoutCount = 0;
                    break;
                case 1:
                    if (self->online)
                        WaitForPeer(self);
                    else
                        Leave(self, KAK_START);
                    break;
                case 2:
                    self->unk2dc = 0;
                    FUN_001a4180(self);
                    FUN_001af0d8(&self->pages);
                    if (self->unk58 && !self->unk5b && !self->returning) {
                        self->next = KAK_PAGE_12;
                        self->unk5b = 1;
                        FUN_00115040(DAT_003415ac, 0, FUN_001fea10(17, 11, 5), 0, 0);
                    } else {
                        self->next = KAK_MENU;
                    }
                    break;
                }
            } else {
                Sound(SOUND_ERROR);
            }
        } else if (DAT_002cfc8c->byte8b.st3 == 0) {
            Sound(SOUND_VIEW);
            self->altView ^= 1;
            FUN_001afa18(&self->pages);
        } else if (DAT_002cfc8c->byte8b.st0 == 0) {
            if (FUN_001a4b74(self, 3)) {
                int row = self->courtRow;
                self->courtRow = FUN_001fed8c(row, 1, 1, self->courts.count);
                if (row != self->courtRow) {
                    Sound(SOUND_MOVE);
                    FUN_001fedc4(&self->unk2fc, &self->unk304, self->courts.count, 9, 1, 0);
                    FUN_001a44a4(self);
                    FUN_001af6fc(&self->pages);
                }
            }
        } else if (l) {
            if (FUN_001a4b74(self, 2)) {
                int row = self->prizeRow;
                self->prizeRow = FUN_001fed8c(row, -1, Pressed(DAT_002cfc8c->byte8a.st0), self->prizes.count);
                if (row != self->prizeRow) {
                    Sound(SOUND_MOVE);
                    FUN_001fedc4(&self->unk2c0, &self->unk2c8, self->prizes.count, 6, -1, row < self->prizeRow);
                    FUN_001af704(&self->pages);
                    FUN_001a4224(self);
                }
            }
        } else if (r) {
            if (FUN_001a4b74(self, 2)) {
                int row = self->prizeRow;
                self->prizeRow = FUN_001fed8c(row, 1, Pressed(DAT_002cfc8c->byte8a.st1), self->prizes.count);
                if (row != self->prizeRow) {
                    Sound(SOUND_MOVE);
                    FUN_001fedc4(&self->unk2c0, &self->unk2c8, self->prizes.count, 6, 1, self->prizeRow < row);
                    FUN_001af704(&self->pages);
                    FUN_001a4224(self);
                }
            }
        } else if (left) {
            self->unk2bc = FUN_001fed8c(self->unk2bc, -1, Pressed(DAT_002cfc8c->byte89.st3), self->kinds.count);
            if (self->unk2bc != old) {
                Sound(SOUND_MOVE);
                FUN_001af6f4(&self->pages);
            }
        } else if (right) {
            self->unk2bc = FUN_001fed8c(self->unk2bc, 1, Pressed(DAT_002cfc8c->byte89.st1), self->kinds.count);
            if (self->unk2bc != old) {
                Sound(SOUND_MOVE);
                FUN_001af6f4(&self->pages);
            }
        } else if (DAT_002cfc8c->byte88.st0 == 0) {
            if (FUN_001a2370(self))
                Sound(SOUND_OK);
        }
        break;
    }
    case KAK_MENU: {
        int old = self->unk2dc;
        Repeat(&self->heldLeft, PAD_LEFT);
        Repeat(&self->heldRight, PAD_RIGHT);
        bool up = Repeat(&self->heldUp, PAD_UP);
        bool down = Repeat(&self->heldDown, PAD_DOWN);
        bool open = false;
        if (DAT_002cfc8c->byte8b.st1 == 0)
            open = true;
        else if (DAT_002cfc8c->byte89.st1 == 0 && self->items[self->unk2dc] != 6)
            open = true;
        if (DAT_002cfc8c->byte8b.st2 == 0) {
            Sound(SOUND_CANCEL);
            FUN_001a41ac(self, 0);
            self->next = KAK_MAIN;
            FUN_001a3fe0(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (open) {
            if (self->itemOn[self->unk2dc]) {
                bool ok = true;
                switch (self->items[self->unk2dc]) {
                case 1:
                    FUN_001a4278(self, 1);
                    self->next = KAK_OPTIONS;
                    FUN_001af218(&self->pages);
                    break;
                case 2:
                    FUN_001a41b4(self, 1);
                    self->next = KAK_PRIZES;
                    FUN_001af30c(&self->pages);
                    break;
                case 3:
                    FUN_001a429c(self, 1);
                    self->next = KAK_COURTS;
                    FUN_001af400(&self->pages);
                    break;
                case 4:
                    self->next = KAK_ITEMS;
                    FUN_001af500(&self->pages);
                    break;
                case 5:
                    self->next = KAK_SHOTS;
                    FUN_001af600(&self->pages);
                    break;
                case 6:
                    FUN_001a41ac(self, 1);
                    self->next = KAK_MAIN;
                    FUN_001a3fe0(self);
                    break;
                default:
                    ok = false;
                    break;
                }
                if (ok) {
                    FUN_0001e23c(DAT_002cfc8c, PAD_RIGHT, 1);
                    Sound(SOUND_OK);
                }
            } else {
                Sound(SOUND_ERROR);
            }
        } else if (up) {
            self->unk2dc = FUN_001fed8c(old, -1, Pressed(DAT_002cfc8c->byte89.st0), self->items.count);
            if (old != self->unk2dc) {
                Sound(SOUND_MOVE);
                FUN_001af80c(&self->pages);
            }
        } else if (down) {
            self->unk2dc = FUN_001fed8c(old, 1, Pressed(DAT_002cfc8c->byte89.st2), self->items.count);
            if (old != self->unk2dc) {
                Sound(SOUND_MOVE);
                FUN_001af80c(&self->pages);
            }
        }
        break;
    }
    case KAK_OPTIONS: {
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        Repeat(&self->heldUp, PAD_UP);
        Repeat(&self->heldDown, PAD_DOWN);
        bool close = false;
        if (DAT_002cfc8c->byte8b.st2 == 0)
            close = true;
        else if (DAT_002cfc8c->byte89.st3 == 0 && self->unk2e0 == 0)
            close = true;
        if (close) {
            Sound(SOUND_CANCEL);
            FUN_001a4294(self, 0);
            BackToMenu(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (left) {
            if (self->unk2e0 > 0) {
                self->unk2e0--;
                Sound(SOUND_MOVE);
                FUN_001af8d8(&self->pages);
            }
        } else if (right) {
            if (self->unk2e0 < 2) {
                self->unk2e0++;
                Sound(SOUND_MOVE);
                FUN_001af8d8(&self->pages);
            }
        } else if (DAT_002cfc8c->byte89.st0 == 0) {
            switch (self->unk2e0) {
            case 0:
                if (self->unk2e4 < 2) {
                    self->unk2e4++;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            case 1:
                if (self->unk2ec < 2) {
                    self->unk2ec++;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            case 2:
                if (self->unk2f4 < 1) {
                    self->unk2f4++;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            }
        } else if (DAT_002cfc8c->byte89.st2 == 0) {
            switch (self->unk2e0) {
            case 0:
                if (self->unk2e4 > 0) {
                    self->unk2e4--;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            case 1:
                if (self->unk2ec > 0) {
                    self->unk2ec--;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            case 2:
                if (self->unk2f4 > 0) {
                    self->unk2f4--;
                    Sound(SOUND_MOVE);
                    FUN_001af8d8(&self->pages);
                }
                break;
            }
        }
        break;
    }
    case KAK_PRIZES: {
        int old = self->prizeRow;
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        Repeat(&self->heldUp, PAD_UP);
        Repeat(&self->heldDown, PAD_DOWN);
        bool close = false;
        if (DAT_002cfc8c->byte8b.st2 == 0)
            close = true;
        else if (DAT_002cfc8c->byte89.st3 == 0 && self->prizeRow == 0)
            close = true;
        if (close) {
            Sound(SOUND_CANCEL);
            FUN_001a41d0(self, 0);
            BackToMenu(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            Sound(SOUND_OK);
            FUN_001a4224(self);
            FUN_001af8e4(&self->pages);
        } else if (left) {
            self->prizeRow = FUN_001fed8c(old, -1, 0, self->prizes.count);
            if (old != self->prizeRow) {
                Sound(SOUND_MOVE);
                FUN_001a4954(self, -1);
            }
        } else if (right) {
            self->prizeRow = FUN_001fed8c(old, 1, 0, self->prizes.count);
            if (old != self->prizeRow) {
                Sound(SOUND_MOVE);
                FUN_001a4954(self, 1);
            }
        }
        break;
    }
    case KAK_COURTS: {
        int old = self->courtRow;
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        Repeat(&self->heldUp, PAD_UP);
        Repeat(&self->heldDown, PAD_DOWN);
        bool close = false;
        if (DAT_002cfc8c->byte8b.st2 == 0)
            close = true;
        else if (DAT_002cfc8c->byte89.st3 == 0 && self->courtRow == 0)
            close = true;
        if (close) {
            Sound(SOUND_CANCEL);
            FUN_001a42b8(self, 0);
            BackToMenu(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            Sound(SOUND_OK);
            FUN_001a44a4(self);
            FUN_001af9f4(&self->pages);
        } else if (DAT_002cfc8c->byte8b.st0 == 0) {
            int court = FUN_001a49f4(self, self->courtRow);
            if (court >= 0) {
                if (self->unk480 != -1) {
                    if (FUN_001b1f7c(DAT_0034179c, self->unk480))
                        FUN_001b1f84(DAT_0034179c, &self->unk480);
                    self->unk480 = -1;
                }
                self->unk480 = FUN_001b2bb8(DAT_0034179c, court + COURT_SOUND);
            }
        } else if (left) {
            self->courtRow = FUN_001fed8c(old, -1, 0, self->courts.count);
            if (old != self->courtRow) {
                Sound(SOUND_MOVE);
                FUN_001a4998(self, -1);
            }
        } else if (right) {
            self->courtRow = FUN_001fed8c(old, 1, 0, self->courts.count);
            if (old != self->courtRow) {
                Sound(SOUND_MOVE);
                FUN_001a4998(self, 1);
            }
        }
        break;
    }
    case KAK_ITEMS: {
        int oldCell = self->unk328;
        int oldRow = self->unk32c;
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        bool up = Repeat(&self->heldUp, PAD_UP);
        bool down = Repeat(&self->heldDown, PAD_DOWN);
        bool close = false;
        if (DAT_002cfc8c->byte8b.st2 == 0)
            close = true;
        else if (DAT_002cfc8c->byte89.st3 == 0 && self->unk328 == 0)
            close = true;
        if (close) {
            Sound(SOUND_CANCEL);
            FUN_001a4578(self, 0);
            BackToMenu(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            if (self->rows330[self->unk32c][self->unk328]) {
                Sound(SOUND_OK);
                self->rows330[self->unk32c][self->unk328] = 0;
                FUN_001afa00(&self->pages);
            } else if (FUN_001a4a0c(self) >= 2) {
                Sound(SOUND_ERROR);
            } else {
                Sound(SOUND_OK);
                self->rows330[self->unk32c][self->unk328] = 1;
                const ItemPair *chosen = FindPair(self->rows390[self->unk32c][self->unk328]);
                for (int i = 0; i < ITEM_ROWS; i++) {
                    for (int j = 0; j < ITEM_CELLS; j++) {
                        if (self->rows330[i][j]) {
                            const ItemPair *other = FindPair(self->rows390[i][j]);
                            if (chosen->group == other->group && chosen->item != other->item)
                                self->rows330[i][j] = 0;
                        }
                    }
                }
                FUN_001afa00(&self->pages);
            }
        } else if (left) {
            FUN_001a5a1c(&self->unk328, &self->unk32c, -1, self->rows390[self->unk32c].count,
                         Pressed(DAT_002cfc8c->byte89.st3), &self->rows390, 0);
            if (oldCell != self->unk328) {
                Sound(SOUND_MOVE);
                FUN_001afa00(&self->pages);
            }
        } else if (right) {
            FUN_001a5a1c(&self->unk328, &self->unk32c, 1, self->rows390[self->unk32c].count,
                         Pressed(DAT_002cfc8c->byte89.st1), &self->rows390, 0);
            if (oldCell != self->unk328) {
                Sound(SOUND_MOVE);
                FUN_001afa00(&self->pages);
            }
        } else if (up) {
            FUN_001a5808(&self->unk328, &self->unk32c, -1, self->rows390.count, Pressed(DAT_002cfc8c->byte89.st0),
                         &self->rows390, 0);
            if (oldRow != self->unk32c) {
                Sound(SOUND_MOVE);
                FUN_001afa00(&self->pages);
            }
        } else if (down) {
            FUN_001a5808(&self->unk328, &self->unk32c, 1, self->rows390.count, Pressed(DAT_002cfc8c->byte89.st2),
                         &self->rows390, 0);
            if (oldRow != self->unk32c) {
                Sound(SOUND_MOVE);
                FUN_001afa00(&self->pages);
            }
        }
        break;
    }
    case KAK_SHOTS: {
        int old = self->unk314;
        int oldShots[2] = {0};
        oldShots[0] = self->unk318[0];
        oldShots[1] = self->unk318[1];
        bool left = Repeat(&self->heldLeft, PAD_LEFT);
        bool right = Repeat(&self->heldRight, PAD_RIGHT);
        Repeat(&self->heldUp, PAD_UP);
        Repeat(&self->heldDown, PAD_DOWN);
        bool close = false;
        if (DAT_002cfc8c->byte8b.st2 == 0)
            close = true;
        else if (DAT_002cfc8c->byte89.st3 == 0 && self->unk314 == 0)
            close = true;
        if (close) {
            Sound(SOUND_CANCEL);
            FUN_001a4580(self, 0);
            BackToMenu(self);
        } else if (DAT_002cfc8c->byte88.st3 == 0) {
            Sound(SOUND_OK);
            CloseMenu(self);
        } else if (left) {
            if (self->unk314 > 0)
                self->unk314--;
            if (old != self->unk314) {
                Sound(SOUND_MOVE);
                FUN_001afa0c(&self->pages);
            }
        } else if (right) {
            if (self->unk314 < 1)
                self->unk314++;
            if (old != self->unk314) {
                Sound(SOUND_MOVE);
                FUN_001afa0c(&self->pages);
            }
        } else if (DAT_002cfc8c->byte89.st0 == 0) {
            if (self->unk318[self->unk314] < 2) {
                self->unk318[self->unk314]++;
                Sound(SOUND_MOVE);
                FUN_001afa0c(&self->pages);
            }
        } else if (DAT_002cfc8c->byte89.st2 == 0) {
            if (self->unk318[self->unk314] > 0) {
                self->unk318[self->unk314]--;
                Sound(SOUND_MOVE);
                FUN_001afa0c(&self->pages);
            }
        }
        break;
    }
    }
}
