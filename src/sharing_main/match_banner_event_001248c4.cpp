/* HSTMATCH module=hstp_trans_main.prx start=0x001248c4 end=0x00125090 symbol=FUN_001248c4 lang=c++ rodata=0x002d163c */
/* Reconstruction by an AI agent: port of match_banner_event_001196f0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Match banners: reaction of the banner screen to one match event (create, start of a rally, point, game, end). */
#include "hst/banner_screen.h"

struct Tag {};
struct Banner { virtual ~Banner(); };

struct MatchPlayer {
    char pad00[0x144];
    int side;                   /* 0x144 */
};

struct MatchScene {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
    char pad40[0x70 - 0x40];
    MatchPlayer *players[4];    /* 0x70 */
};

struct MatchRule {
    char pad00[0x50];
    int current;                /* 0x50 index of the player whose turn it is */
    char pad54[0x5d - 0x54];
    unsigned char unk5d;        /* 0x5d */
    unsigned char unk5e;        /* 0x5e */
    unsigned char unk5f;        /* 0x5f */
    char pad60[0x84 - 0x60];
    unsigned char unk84;        /* 0x84 */
    char pad85[0x8c - 0x85];
    int unk8c;                  /* 0x8c */
    char pad90[0xa0 - 0x90];
    int side0;                  /* 0xa0 */
    int side1;                  /* 0xa4 */
    char pada8[0xb0 - 0xa8];
    unsigned char unkb0;        /* 0xb0 */
};

extern "C" {
extern MatchScene *DAT_003e19f0;
extern MatchRule *DAT_003e1e84;
extern void *DAT_003e95c4;
void FUN_00124214(BannerScreen *self);
void FUN_0012524c(BannerScreen *self, int index);
void FUN_00125480(BannerScreen *self, int kind, int delay, float height);
void FUN_001256d8(BannerScreen *self, int mode, int arg, float val);
void FUN_00125680(BannerScreen *self);
void FUN_001256bc(BannerScreen *self);
void FUN_00125750(BannerScreen *self);
void FUN_00125090(BannerScreen *self);
void *FUN_0012663c(BannerScreen *self);
void FUN_00123b54(BannerScreen *self);
void FUN_0001f054(BannerScreen *self);
void *FUN_00125c58(void *self, short flag);
void *FUN_00126798(void *self, short flag);
void FUN_0013c6c4(void *self);
void FUN_00127ac4(void *self);
void FUN_00123ecc(void *self, const void *other);
void FUN_00123ec4(void *self, void *other);
void FUN_001234d8(void *self, short flag);
void FUN_00127e74(void *self);
void FUN_00123c38(void *self, const void *other);
void FUN_00123c30(void *self, void *other);
void FUN_00123480(void *self, short flag);
int FUN_000e30f8(MatchRule *rule);
bool FUN_000e3144(MatchRule *rule);
void FUN_000e22ec(MatchRule *rule, int *score, unsigned char *deuce, int *winner);
int FUN_000e2484(MatchRule *rule, int side);
int FUN_000e23f4(MatchRule *rule, int side);
int FUN_000e2424(MatchRule *rule, int side);
int FUN_000e2454(MatchRule *rule, int side);
int FUN_000dfc24(MatchRule *rule);
}

enum { BANNER_NONE = 27, SCENE_MODE_7 = 7 };

inline void ClearEvents(void *events)
{
    char empty[0x18];
    FUN_00127ac4(events);
    FUN_00123ecc(empty, events);
    FUN_00123ec4(empty, events);
    FUN_001234d8(empty, -1);
}

inline void ClearItems(void *items)
{
    char empty[0x18];
    FUN_00127e74(items);
    FUN_00123c38(empty, items);
    FUN_00123c30(empty, items);
    FUN_00123480(empty, -1);
}

extern "C" int FUN_001248c4(BannerScreen *self, int event)
{
    if (DAT_003e1e84 == 0)
        return 0;
    switch (event) {
    case 0:
        FUN_00124214(self);
        break;
    case 7:
        FUN_0012524c(self, 9);
        break;
    case 8:
        ClearEvents(self->events);
        ClearItems(self->items);
        FUN_0001f054(self);
        FUN_00125680(self);
        FUN_001256bc(self);
        self->unk2c8 = 0;
        self->unk2c9 = 0;
        self->unk2ca = 0;
        self->unk2dc = 0;
        if (FUN_000e30f8(DAT_003e1e84) && !self->unkf1) {
            FUN_0012524c(self, 26);
            self->unkf1 = 1;
        } else {
            if (!FUN_000e30f8(DAT_003e1e84))
                self->unkf1 = 0;
            if (self->unkf0) {
                self->unkf0 = 0;
                FUN_0012524c(self, 1);
                FUN_0013c6c4(DAT_003e95c4);
                break;
            }
        }
        if (DAT_003e1e84->unk8c == 0) {
            for (int i = 0; i < 2; i++) {
                if (self->action[i] != BANNER_NONE)
                    FUN_0012524c(self, self->action[i]);
            }
        }
        break;
    case 12: {
        FUN_00123b54(self);
        unsigned char deuce;
        int score[2];
        int winner;
        int side = DAT_003e19f0->players[DAT_003e1e84->current]->side;
        FUN_000e22ec(DAT_003e1e84, score, &deuce, &winner);
        if (DAT_003e1e84->side0 == side || DAT_003e1e84->side0 == (side ^ 1)) {
            if (!FUN_000e3144(DAT_003e1e84)) {
                if (DAT_003e1e84->side0 == side)
                    FUN_0012524c(self, DAT_003e1e84->side1 == side ? 19 : 7);
                else
                    FUN_0012524c(self, DAT_003e1e84->side1 == (side ^ 1) ? 18 : 6);
            } else {
                FUN_0012524c(self, 8);
            }
            if (self->unk2ca)
                FUN_00125480(self, 6, 200, 45.0f);
            else if (self->unk2c9)
                FUN_00125480(self, 5, 100, 45.0f);
            else if (self->unk2c8)
                FUN_00125480(self, 4, 50, 45.0f);
            FUN_0012663c(self);
            self->claimedSide = -1;
            self->priority = 0;
        }
        break;
    }
    case 13:
        FUN_00123b54(self);
        if (!self->unk2dc) {
            FUN_00125750(self);
            self->unk2dc = 1;
        }
        if (self->unkf0) {
            if (DAT_003e1e84->side1 == 0 || DAT_003e1e84->side1 == 1)
                self->unkf0 = 0;
        }
        break;
    case 20:
        if (DAT_003e19f0->mode != SCENE_MODE_7) {
            FUN_00125090(self);
        } else {
            for (int i = 0; i < 2; i++) {
                if (self->unk310[i])
                    FUN_001256d8(self, i, 0, 0.0f);
            }
        }
        self->unkf2 = 0;
        if (FUN_000e2484(DAT_003e1e84, -1) && !DAT_003e1e84->unk5d && !FUN_000dfc24(DAT_003e1e84)) {
            FUN_0012524c(self, 13);
            self->unkf2 = 1;
        }
        if (FUN_000e23f4(DAT_003e1e84, -1)) {
            FUN_0012524c(self, 16);
            if (self->unkf2)
                FUN_00125480(self, 0, 30, 180.0f);
            FUN_00125480(self, 1, 50, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (FUN_000e2424(DAT_003e1e84, -1)) {
            FUN_0012524c(self, 15);
            if (self->unkf2)
                FUN_00125480(self, 0, 30, 180.0f);
            FUN_00125480(self, 2, 50, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (FUN_000e2454(DAT_003e1e84, -1)) {
            FUN_0012524c(self, 20);
            if (self->unkf2)
                FUN_00125480(self, 0, 30, 180.0f);
            FUN_00125480(self, 3, 30, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (DAT_003e1e84->unk5d) {
            FUN_0012524c(self, 10);
        } else if (DAT_003e1e84->unk84) {
            FUN_0012524c(self, 14);
        } else if (DAT_003e1e84->unk5e) {
            FUN_0012524c(self, 3);
            break;
        } else if (DAT_003e1e84->unk5f) {
            FUN_0012524c(self, 4);
            FUN_00125480(self, 7, -30, 155.0f);
        } else if (FUN_000dfc24(DAT_003e1e84)) {
            FUN_0012524c(self, 12);
        }
        if (self->unkf2)
            FUN_00125480(self, 0, 30, 155.0f);
        FUN_0012663c(self);
        break;
    case 11:
        if (DAT_003e1e84->unkb0)
            self->unkf0 = 1;
        break;
    case 14:
        FUN_00123b54(self);
        break;
    case 24:
        self->unkf0 = 0;
        FUN_00124214(self);
        FUN_00123b54(self);
        self->action[0] = BANNER_NONE;
        self->action[1] = BANNER_NONE;
        self->claimedSide = -1;
        self->priority = 0;
        for (int i = 0; i < 4; i++) {
            self->unkf4[i] = 0;
            for (int j = 0; j < 2; j++) {
                for (int k = 0; k < ICON_COLS; k++)
                    self->unk104[i][j][k] = 0;
            }
        }
        break;
    case 18:
        FUN_00123b54(self);
        for (int i = 0; i < BANNER_COUNT; i++) {
            if (self->banners[i]) {
                delete self->banners[i];
                self->banners[i] = 0;
            }
        }
        if (self->unk3c) {
            FUN_00125c58(self->unk3c, 1);
            self->unk3c = 0;
        }
        if (self->unk40) {
            FUN_00126798(self->unk40, 1);
            self->unk40 = 0;
        }
        break;
    case 23:
        self->unkf0 = 0;
        break;
    /* events without a banner */
    case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10:
    case 15: case 16: case 17: case 19: case 21: case 22:
        break;
    }
    return 0;
}
