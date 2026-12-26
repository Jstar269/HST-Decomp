/* HSTMATCH module=EBOOT.BIN start=0x0026d714 end=0x0026e7a4 symbol=FUN_0026d714 lang=c++ rodata=0x002ca9ac data=0x002fe20c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern ShopPad *DAT_002cfc8c;
extern char DAT_0034179c[];
extern void *DAT_003386c8;
extern void *DAT_003415d4;
extern SaveData *DAT_00341ccc;
extern SequenceList DAT_0034a678;

unsigned char FUN_001fe080(unsigned *repeat, unsigned mask, unsigned blocked);
void FUN_00279b50(ShopRoom *);
void FUN_0026d5fc(ShopRoom *, int state);
void FUN_001b1c44(void *, int);
void FUN_00279a2c(ShopRoom *);
void FUN_0026f998(ShopRoom *);
ShopStage *FUN_0008d994(void *);
void FUN_00103540(ShopStage *, float);
void FUN_001905b8(void *, int);
void FUN_0027929c(ShopRoom *, int);
int FUN_00279138(ShopRoom *);
int FUN_002792a8(ShopRoom *);
void FUN_0027920c(ShopRoom *, int);
void FUN_0027985c(ShopRoom *);
void FUN_00279b34(ShopRoom *);
ShopPane *FUN_001039d8(ShopStage *, const char *, int);
Sprite *FUN_001026b8(ShopPane *, const char *);
void FUN_00277b24(ShopRoom *);
ShopModel *FUN_0008d970(void *, int);
void FUN_00057b58(float, ShopModel *, int, int);
void FUN_00058ddc(ShopModel *, int, int);
void FUN_00058ec4(float, ShopModel *, int);
void FUN_00059084(ShopModel *, int);
void FUN_000550ec(ShopModel *, float);
int FUN_0026f820(ShopRoom *, int);
void FUN_000ffb3c(Sprite *, int);
void FUN_000ffc3c(Sprite *, int);
void FUN_002708ac(ShopRoom *);
void FUN_0026e7ac(ShopRoom *);
void FUN_00273284(ShopRoom *);
int FUN_00049094(int);
bool FUN_00190724(void *);
void FUN_001b3ea4(void *, float);
void FUN_0023466c(SequenceList *);
void FUN_0026edfc(ShopRoom *);
unsigned char FUN_00222b48(void *);
void FUN_0026ea04(ShopRoom *);
int FUN_0026f4e4(SaveData *);
void FUN_00059174(ShopModel *);
void FUN_0005f0d8(ShopModel *);
void FUN_0026d714(ShopRoom *);
}

static inline Sprite *GetSprite(ShopStage *pane, const char *group, const char *name)
{
    return FUN_001026b8(FUN_001039d8(pane, group, 0), name);
}

static inline ShopModel *Lady(void) { return FUN_0008d970(DAT_003386c8, 0); }

static inline void SetLoop(ShopModel *model, unsigned char loop)
{
    FUN_00058ddc(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(ShopModel *model, float speed)
{
    FUN_00058ec4(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(ShopModel *model)
{
    FUN_00059084(model, -1);
    model->speedBefore = model->speed;
}

/* Mark of new goods on one tab. */
static inline void ShowNew(ShopRoom *self, int state, const char *name)
{
    if (FUN_0026f820(self, state)) {
        FUN_000ffb3c(GetSprite(&self->pane, "shadowboxbg", name), 0);
        FUN_000ffc3c(GetSprite(&self->pane, "shadowboxbg", name), 5);
    } else {
        FUN_000ffb3c(GetSprite(&self->pane, "shadowboxbg", name), 1);
    }
}

void FUN_0026d714(ShopRoom *self)
{
    bool moved = false;
    self->left = FUN_001fe080(&self->repeat[0], PAD_LEFT, BLOCK_REPEAT);
    self->right = FUN_001fe080(&self->repeat[1], PAD_RIGHT, BLOCK_REPEAT);
    self->up = FUN_001fe080(&self->repeat[2], 0x10, BLOCK_REPEAT);
    self->down = FUN_001fe080(&self->repeat[3], 0x40, BLOCK_REPEAT);
    self->tabLeft = FUN_001fe080(&self->repeat[4], 0x100, BLOCK_TAB_LEFT);
    self->tabRight = FUN_001fe080(&self->repeat[5], 0x200, BLOCK_TAB_RIGHT);
    self->decide = 0;
    self->cancel = 0;
    self->pressL = 0;
    self->pressR = 0;
    self->pressLeft = 0;
    self->pressRight = 0;
    self->pressUp = 0;
    self->pressDown = 0;
    if (!(DAT_002cfc8c->held & PAD_CROSS))
        self->decide = DAT_002cfc8c->byte8b.st1 == 0;
    if (!(DAT_002cfc8c->held & PAD_CIRCLE))
        self->cancel = DAT_002cfc8c->byte8b.st2 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_L))
        self->pressL = DAT_002cfc8c->byte8a.st0 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_R))
        self->pressR = DAT_002cfc8c->byte8a.st1 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_LEFT))
        self->pressLeft = DAT_002cfc8c->byte89.st3 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_RIGHT))
        self->pressRight = DAT_002cfc8c->byte89.st1 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_UP))
        self->pressUp = DAT_002cfc8c->byte89.st0 == 0;
    if (!(DAT_002cfc8c->held & BLOCK_DOWN))
        self->pressDown = DAT_002cfc8c->byte89.st2 == 0;
    FUN_00279b50(self);

    if (self->pressR && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
        && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
        int next = self->state + 1;
        if (next >= SHOP_LEAVE) {
            FUN_0026d5fc(self, SHOP_HEADS);
            FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
        } else {
            FUN_0026d5fc(self, next);
            FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
        }
        self->byButton = 1;
        moved = true;
        FUN_00279a2c(self);
    } else if (self->pressL && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked
               && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
        int next = self->state - 1;
        if (next <= SHOP_START) {
            FUN_0026d5fc(self, SHOP_RACKETS);
            FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
        } else {
            FUN_0026d5fc(self, next);
            FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
        }
        self->byButton = 1;
        moved = true;
        FUN_00279a2c(self);
    }
    if (self->tabRight) {
        if (!moved && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
            && self->state != SHOP_RACKETS && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
            self->byButton = 1;
            int next = self->state + 1;
            if (next >= SHOP_LEAVE) {
                FUN_0026d5fc(self, SHOP_HEADS);
            } else {
                FUN_0026d5fc(self, next);
                FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
            }
        }
        moved = true;
        if (!self->locked && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE)
            FUN_00279a2c(self);
    }
    if (self->tabLeft) {
        if (!moved && self->state != SHOP_LEAVE && self->scrolling == SCROLL_NONE && !self->locked && self->state != SHOP_START
            && self->state != SHOP_HEADS && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE) {
            self->byButton = 1;
            int next = self->state - 1;
            if (next <= SHOP_START) {
                FUN_0026d5fc(self, SHOP_RACKETS);
            } else {
                FUN_0026d5fc(self, next);
                FUN_001b1c44(DAT_0034179c, SOUND_PAGE);
            }
        }
        if (!self->locked && self->state != SHOP_START && self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE)
            FUN_00279a2c(self);
    }

    if (DAT_002cfc8c->byte8c.st1 == 1) {
        self->timedOut = 0;
        self->angle -= 5.0f;
    } else if (DAT_002cfc8c->byte8c.st3 == 1) {
        self->timedOut = 0;
        self->angle += 5.0f;
    }
    if (DAT_002cfc8c->byte88.st0 == 0)
        self->timedOut = 1;

    if (self->cancel && self->state != SHOP_START && self->state != SHOP_LEAVE && self->state != SHOP_PRESENT
        && !self->locked && self->state != SHOP_MESSAGE && self->ready) {
        if (self->hand->pos <= SHOP_TABS - 1) {
            FUN_001b1c44(DAT_0034179c, SOUND_BACK);
            FUN_0026f998(self);
            if (self->bought) {
                ShopStage *front = FUN_0008d994(DAT_003386c8);
                if (front != 0)
                    FUN_00103540(front, 100000.0f);
                FUN_001905b8(DAT_003415d4, 3);
            }
            FUN_0026d5fc(self, SHOP_LEAVE);
        } else {
            if (self->state == SHOP_RACKETS) {
                FUN_0027929c(self, 3);
                FUN_00279a2c(self);
            } else if (self->state == SHOP_HEADS) {
                FUN_0027929c(self, 0);
                FUN_00279a2c(self);
            } else if (self->state == SHOP_BODIES) {
                FUN_0027929c(self, 1);
                FUN_00279a2c(self);
            } else if (self->state == SHOP_ACCESSORIES) {
                FUN_0027929c(self, 2);
                FUN_00279a2c(self);
            }
            FUN_001b1c44(DAT_0034179c, SOUND_BACK);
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
            if (FUN_00279138(self) < SHOP_TABS)
                FUN_0027920c(self, FUN_002792a8(self));
            else
                FUN_0027920c(self, FUN_00279138(self));
            FUN_00279a2c(self);
            FUN_001b1c44(DAT_0034179c, SOUND_DECIDE);
            FUN_0027985c(self);
            FUN_00279b34(self);
        } else if (pos >= 0 && pos < SHOP_TABS && list->count == 0) {
            FUN_001b1c44(DAT_0034179c, SOUND_REFUSE);
            FUN_0027985c(self);
        }
    }

    FUN_001039d8(&self->pane, "ltop", 0);
    switch (self->state) {
    case SHOP_START:
        self->changed = 0;
        FUN_00277b24(self);
        FUN_00057b58(0.0f, Lady(), 0, 0);
        SetLoop(Lady(), 1);
        SetSpeed(Lady(), 1.0f);
        KeepSpeed(Lady());
        FUN_000550ec(Lady(), 1.0f);
        ShowNew(self, SHOP_HEADS, "s_new00");
        ShowNew(self, SHOP_BODIES, "s_new10");
        ShowNew(self, SHOP_ACCESSORIES, "s_new20");
        ShowNew(self, SHOP_RACKETS, "s_new30");
        FUN_0026d5fc(self, SHOP_HEADS);
        break;
    case SHOP_RACKETS:
        FUN_002708ac(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0026e7ac(self);
        self->ready = 1;
        break;
    case SHOP_BODIES:
        FUN_00273284(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0026e7ac(self);
        self->ready = 1;
        break;
    case SHOP_HEADS:
        FUN_00273284(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0026e7ac(self);
        self->ready = 1;
        break;
    case SHOP_ACCESSORIES:
        FUN_00273284(self);
        if (!self->byButton)
            self->changed = 0;
        FUN_0026e7ac(self);
        self->ready = 1;
        break;
    case SHOP_LEAVE:
        if (FUN_00049094(0) && FUN_00190724(DAT_003415d4)) {
            ShopStage *front = FUN_0008d994(DAT_003386c8);
            if (front != 0)
                FUN_00103540(front, 2100.0f);
            if (self->leaveFrames == 0)
                FUN_001b3ea4(DAT_0034179c, 0.5f);
            if (self->leaveFrames > LEAVE_FRAMES)
                FUN_0023466c(&DAT_0034a678);
            self->leaveFrames++;
        }
        break;
    case SHOP_PRESENT: {
        FUN_0026edfc(self);
        self->changed = 0;
        self->help->Update();
        unsigned char done = FUN_00222b48(self->itemWindow);
        FUN_000ffb3c(GetSprite(self->help, "keyassigu", "key020"), !done);
        FUN_000ffb3c(GetSprite(self->help, "keyassigu", "assign020"), !done);
        break;
    }
    case SHOP_MESSAGE:
        self->changed = 0;
        FUN_0026ea04(self);
        break;
    }

    if (self->state != SHOP_PRESENT && self->state != SHOP_MESSAGE && FUN_0026f4e4(DAT_00341ccc)) {
        FUN_000ffb3c(GetSprite(&self->pane, "oshirase", "banner0"), 0);
        FUN_000ffc3c(GetSprite(&self->pane, "oshirase", "banner0"), -1);
        self->noticeShown = 1;
    } else {
        FUN_000ffb3c(GetSprite(&self->pane, "oshirase", "banner0"), 1);
    }
    ShopStage *front = FUN_0008d994(DAT_003386c8);
    if (FUN_0026f4e4(DAT_00341ccc) && self->noticeShown) {
        FUN_00279a2c(self);
        FUN_000ffb3c(GetSprite(&self->pane, "keyassigu", "assign020_0"), 1);
        FUN_000ffb3c(GetSprite(&self->pane, "keyassigu", "assign020_1"), 1);
        FUN_000ffb3c(GetSprite(&self->pane, "keyassigu", "key020"), 1);
    }
    self->pane.Update();
    front->Update();
    ShopModel *lady = Lady();
    FUN_00059174(lady);
    FUN_0005f0d8(lady);
    self->digits->Update();
}
