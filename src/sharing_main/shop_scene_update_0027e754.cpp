/* HSTMATCH module=hstp_trans_main.prx start=0x0027e754 end=0x0027f7e4 symbol=FUN_0027e754 lang=c++ rodata=0x002daf6c data=0x003a6ef0 */
/* Reconstruction by an AI agent: port of shop_scene_update_0026d714.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the shop: reads the buttons, changes the page or the entry, runs the state's own step and shows the
   notices of new goods. */
#include "hst/pad_buttons.h"
#include "hst/pad_state.h"
#include "hst/shop_room.h"

/* Pad with the button word before the state bytes of hst/pad_state.h. */
struct ShopPad {
    char pad00[0x80];
    unsigned held;          /* 0x80 */
    char pad84[4];
    PadBits byte88;
    PadBits byte89;
    PadBits byte8a;
    PadBits byte8b;
    PadBits byte8c;
};

struct SequenceList;

/* Character model of the scene (hst/anim_host.h has its later part). */
struct ShopModel {
    char pad00[0xc0];
    unsigned char loop;     /* 0xc0 */
    float speed;            /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float speedBefore;      /* 0xd0 */
};

enum {
    BLOCK_REPEAT = 0x6300,
    BLOCK_TAB_LEFT = 0x62a0,
    BLOCK_TAB_RIGHT = 0x61a0,
    BLOCK_L = 0x62f0,
    BLOCK_R = 0x61f0,
    BLOCK_LEFT = 0x6370,
    BLOCK_RIGHT = 0x63d0,
    BLOCK_UP = 0x63e0,
    BLOCK_DOWN = 0x63b0
};

enum { SHOP_TABS = 4, LEAVE_FRAMES = 30, SOUND_DECIDE = 3, SOUND_BACK = 4, SOUND_REFUSE = 5, SOUND_PAGE = 6 };

extern "C" {
extern ShopPad *DAT_003751d4;
extern char DAT_003eaad8[];
extern void *DAT_003e1a08;
extern void *DAT_003ea914;
extern SaveData *DAT_003eb004;
extern SequenceList DAT_003f39a8;

unsigned char FUN_0020c850(unsigned *repeat, unsigned mask, unsigned blocked);
void FUN_0028ae34(ShopRoom *);
void FUN_0027e63c(ShopRoom *, int state);
void FUN_001bfc3c(void *, int);
void FUN_0028ad10(ShopRoom *);
void FUN_002809d8(ShopRoom *);
ShopStage *FUN_0008f170(void *);
void FUN_00108e6c(ShopStage *, float);
void FUN_0019cdc8(void *, int);
void FUN_0028a580(ShopRoom *, int);
int FUN_0028a41c(ShopRoom *);
int FUN_0028a58c(ShopRoom *);
void FUN_0028a4f0(ShopRoom *, int);
void FUN_0028ab40(ShopRoom *);
void FUN_0028ae18(ShopRoom *);
ShopPane *FUN_00109304(ShopStage *, const char *, int);
Sprite *FUN_00108124(ShopPane *, const char *);
void FUN_00288cd4(ShopRoom *);
ShopModel *FUN_0008f108(void *, int);
void FUN_000587ac(float, ShopModel *, int, int);
void FUN_00059ac0(ShopModel *, int, int);
void FUN_00059ba8(float, ShopModel *, int);
void FUN_00059d68(ShopModel *, int);
void FUN_00055c0c(ShopModel *, float);
int FUN_00280860(ShopRoom *, int);
void FUN_00105470(Sprite *, int);
void FUN_00105570(Sprite *, int);
void FUN_002819a8(ShopRoom *);
void FUN_0027f7ec(ShopRoom *);
void FUN_00284380(ShopRoom *);
int FUN_00048e38(int);
bool FUN_0019cf34(void *);
void FUN_001c2130(void *, float);
void FUN_0024476c(SequenceList *);
void FUN_0027fe3c(ShopRoom *);
unsigned char FUN_002320bc(void *);
void FUN_0027fa44(ShopRoom *);
int FUN_00280524(SaveData *);
void FUN_00059e58(ShopModel *);
void FUN_0005fec8(ShopModel *);
void FUN_0027e754(ShopRoom *);
}

static inline Sprite *GetSprite(ShopStage *pane, const char *group, const char *name)
{
    return FUN_00108124(FUN_00109304(pane, group, 0), name);
}

static inline ShopModel *Lady(void) { return FUN_0008f108(DAT_003e1a08, 0); }

static inline void SetLoop(ShopModel *model, unsigned char loop)
{
    FUN_00059ac0(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(ShopModel *model, float speed)
{
    FUN_00059ba8(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(ShopModel *model)
{
    FUN_00059d68(model, -1);
    model->speedBefore = model->speed;
}

/* Mark of new goods on one tab. */
static inline void ShowNew(ShopRoom *self, int state, const char *name)
{
    if (FUN_00280860(self, state)) {
        FUN_00105470(GetSprite(&self->pane, "shadowboxbg", name), 0);
        FUN_00105570(GetSprite(&self->pane, "shadowboxbg", name), 5);
    } else {
        FUN_00105470(GetSprite(&self->pane, "shadowboxbg", name), 1);
    }
}

void FUN_0027e754(ShopRoom *self)
{
    bool moved = false;
    self->left = FUN_0020c850(&self->repeat[0], PAD_LEFT, BLOCK_REPEAT);
    self->right = FUN_0020c850(&self->repeat[1], PAD_RIGHT, BLOCK_REPEAT);
    self->up = FUN_0020c850(&self->repeat[2], 0x10, BLOCK_REPEAT);
    self->down = FUN_0020c850(&self->repeat[3], 0x40, BLOCK_REPEAT);
    self->tabLeft = FUN_0020c850(&self->repeat[4], 0x100, BLOCK_TAB_LEFT);
    self->tabRight = FUN_0020c850(&self->repeat[5], 0x200, BLOCK_TAB_RIGHT);
    self->decide = 0;
    self->cancel = 0;
    self->pressL = 0;
    self->pressR = 0;
    self->pressLeft = 0;
    self->pressRight = 0;
    self->pressUp = 0;
    self->pressDown = 0;
    if (!(DAT_003751d4->held & PAD_CROSS))
        self->decide = DAT_003751d4->byte8b.st1 == 0;
    if (!(DAT_003751d4->held & PAD_CIRCLE))
        self->cancel = DAT_003751d4->byte8b.st2 == 0;
    if (!(DAT_003751d4->held & BLOCK_L))
        self->pressL = DAT_003751d4->byte8a.st0 == 0;
    if (!(DAT_003751d4->held & BLOCK_R))
        self->pressR = DAT_003751d4->byte8a.st1 == 0;
    if (!(DAT_003751d4->held & BLOCK_LEFT))
        self->pressLeft = DAT_003751d4->byte89.st3 == 0;
    if (!(DAT_003751d4->held & BLOCK_RIGHT))
        self->pressRight = DAT_003751d4->byte89.st1 == 0;
    if (!(DAT_003751d4->held & BLOCK_UP))
        self->pressUp = DAT_003751d4->byte89.st0 == 0;
    if (!(DAT_003751d4->held & BLOCK_DOWN))
        self->pressDown = DAT_003751d4->byte89.st2 == 0;
    FUN_0028ae34(self);

    if (self->pressR && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
        && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
        int next = self->state + 1;
        if (next >= SHOP_LEAVE) {
            FUN_0027e63c(self, SHOP_HEADS);
            FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
        } else {
            FUN_0027e63c(self, next);
            FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
        }
        self->byButton = 1;
        moved = true;
        FUN_0028ad10(self);
    } else if (self->pressL && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked
               && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
        int next = self->state - 1;
        if (next <= SHOP_START) {
            FUN_0027e63c(self, SHOP_RACKETS);
            FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
        } else {
            FUN_0027e63c(self, next);
            FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
        }
        self->byButton = 1;
        moved = true;
        FUN_0028ad10(self);
    }
    if (self->tabRight) {
        if (!moved && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
            && self->state != SHOP_RACKETS && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
            self->byButton = 1;
            int next = self->state + 1;
            if (next >= SHOP_LEAVE) {
                FUN_0027e63c(self, SHOP_HEADS);
            } else {
                FUN_0027e63c(self, next);
                FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
            }
        }
        moved = true;
        if (!self->locked && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE)
            FUN_0028ad10(self);
    }
    if (self->tabLeft) {
        if (!moved && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
            && self->state != SHOP_HEADS && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
            self->byButton = 1;
            int next = self->state - 1;
            if (next <= SHOP_START) {
                FUN_0027e63c(self, SHOP_RACKETS);
            } else {
                FUN_0027e63c(self, next);
                FUN_001bfc3c(DAT_003eaad8, SOUND_PAGE);
            }
        }
        if (!self->locked && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE)
            FUN_0028ad10(self);
    }

    if (DAT_003751d4->byte8c.st1 == 1) {
        self->timedOut = 0;
        self->angle -= 5.0f;
    } else if (DAT_003751d4->byte8c.st3 == 1) {
        self->timedOut = 0;
        self->angle += 5.0f;
    }
    if (DAT_003751d4->byte88.st0 == 0)
        self->timedOut = 1;

    if (self->cancel && self->state != SHOP_START && self->state != SHOP_LEAVE && self->state != SHOP_PRESENT
        && !self->locked && self->state != SHOP_MESSAGE && self->ready) {
        if (self->hand->pos <= SHOP_TABS - 1) {
            FUN_001bfc3c(DAT_003eaad8, SOUND_BACK);
            FUN_002809d8(self);
            if (self->bought) {
                ShopStage *front = FUN_0008f170(DAT_003e1a08);
                if (front != 0)
                    FUN_00108e6c(front, 100000.0f);
                FUN_0019cdc8(DAT_003ea914, 3);
            }
            FUN_0027e63c(self, SHOP_LEAVE);
        } else {
            if (self->state == SHOP_RACKETS) {
                FUN_0028a580(self, 3);
                FUN_0028ad10(self);
            } else if (self->state == SHOP_HEADS) {
                FUN_0028a580(self, 0);
                FUN_0028ad10(self);
            } else if (self->state == SHOP_BODIES) {
                FUN_0028a580(self, 1);
                FUN_0028ad10(self);
            } else if (self->state == SHOP_ACCESSORIES) {
                FUN_0028a580(self, 2);
                FUN_0028ad10(self);
            }
            FUN_001bfc3c(DAT_003eaad8, SOUND_BACK);
        }
    }

    if (self->hand != 0 && (self->decide || self->pressDown) && self->state != SHOP_LEAVE
        && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
        int pos = self->hand->pos;
        ShopList *list;
        if (self->state == SHOP_RACKETS)
            list = &self->rackets;
        else if (self->state == SHOP_HEADS)
            list = &self->heads;
        else if (self->state == SHOP_BODIES)
            list = &self->bodies;
        else if (self->state == SHOP_ACCESSORIES)
            list = &self->accessories;
        if (pos >= 0 && pos < SHOP_TABS && list->count != 0) {
            if (FUN_0028a41c(self) < SHOP_TABS)
                FUN_0028a4f0(self, FUN_0028a58c(self));
            else
                FUN_0028a4f0(self, FUN_0028a41c(self));
            FUN_0028ad10(self);
            FUN_001bfc3c(DAT_003eaad8, SOUND_DECIDE);
            FUN_0028ab40(self);
            FUN_0028ae18(self);
        } else if (pos >= 0 && pos < SHOP_TABS && list->count == 0) {
            FUN_001bfc3c(DAT_003eaad8, SOUND_REFUSE);
            FUN_0028ab40(self);
        }
    }

    FUN_00109304(&self->pane, "ltop", 0);
    switch (self->state) {
    case SHOP_START:
        self->changed = 0;
        FUN_00288cd4(self);
        FUN_000587ac(0.0f, Lady(), 0, 0);
        SetLoop(Lady(), 1);
        SetSpeed(Lady(), 1.0f);
        KeepSpeed(Lady());
        FUN_00055c0c(Lady(), 1.0f);
        ShowNew(self, SHOP_HEADS, "s_new00");
        ShowNew(self, SHOP_BODIES, "s_new10");
        ShowNew(self, SHOP_ACCESSORIES, "s_new20");
        ShowNew(self, SHOP_RACKETS, "s_new30");
        FUN_0027e63c(self, SHOP_HEADS);
        break;
    case SHOP_RACKETS:
        FUN_002819a8(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0027f7ec(self);
        self->ready = 1;
        break;
    case SHOP_BODIES:
        FUN_00284380(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0027f7ec(self);
        self->ready = 1;
        break;
    case SHOP_HEADS:
        FUN_00284380(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0027f7ec(self);
        self->ready = 1;
        break;
    case SHOP_ACCESSORIES:
        FUN_00284380(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0027f7ec(self);
        self->ready = 1;
        break;
    case SHOP_LEAVE:
        if (FUN_00048e38(0) && FUN_0019cf34(DAT_003ea914)) {
            ShopStage *front = FUN_0008f170(DAT_003e1a08);
            if (front != 0)
                FUN_00108e6c(front, 2100.0f);
            if (self->leaveFrames == 0)
                FUN_001c2130(DAT_003eaad8, 0.5f);
            if (self->leaveFrames > LEAVE_FRAMES)
                FUN_0024476c(&DAT_003f39a8);
            self->leaveFrames++;
        }
        break;
    case SHOP_PRESENT: {
        FUN_0027fe3c(self);
        self->changed = 0;
        self->help->Update();
        unsigned char done = FUN_002320bc(self->itemWindow);
        FUN_00105470(GetSprite(self->help, "keyassigu", "key020"), !done);
        FUN_00105470(GetSprite(self->help, "keyassigu", "assign020"), !done);
        break;
    }
    case SHOP_MESSAGE:
        self->changed = 0;
        FUN_0027fa44(self);
        break;
    }

    if (self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE && FUN_00280524(DAT_003eb004)) {
        FUN_00105470(GetSprite(&self->pane, "oshirase", "banner0"), 0);
        FUN_00105570(GetSprite(&self->pane, "oshirase", "banner0"), -1);
        self->noticeShown = 1;
    } else {
        FUN_00105470(GetSprite(&self->pane, "oshirase", "banner0"), 1);
    }
    ShopStage *front = FUN_0008f170(DAT_003e1a08);
    if (FUN_00280524(DAT_003eb004) && self->noticeShown) {
        FUN_0028ad10(self);
        FUN_00105470(GetSprite(&self->pane, "keyassigu", "assign020_0"), 1);
        FUN_00105470(GetSprite(&self->pane, "keyassigu", "assign020_1"), 1);
        FUN_00105470(GetSprite(&self->pane, "keyassigu", "key020"), 1);
    }
    self->pane.Update();
    front->Update();
    ShopModel *lady = Lady();
    FUN_00059e58(lady);
    FUN_0005fec8(lady);
    self->digits->Update();
}
