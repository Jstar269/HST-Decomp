/* HSTMATCH module=EBOOT.BIN start=0x001196f0 end=0x00119ebc symbol=FUN_001196f0 lang=c++ rodata=0x002c125c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern MatchScene *DAT_003386b0;
extern MatchRule *DAT_00338b44;
extern void *DAT_00340284;
void FUN_00119040(BannerScreen *self);
void FUN_0011a078(BannerScreen *self, int index);
void FUN_0011a2ac(BannerScreen *self, int kind, int delay, float height);
void FUN_0011a504(BannerScreen *self, int mode, int arg, float val);
void FUN_0011a4ac(BannerScreen *self);
void FUN_0011a4e8(BannerScreen *self);
void FUN_0011a57c(BannerScreen *self);
void FUN_00119ebc(BannerScreen *self);
void *FUN_0011b468(BannerScreen *self);
void FUN_00118980(BannerScreen *self);
void FUN_0001f294(BannerScreen *self);
void *FUN_0011aa84(void *self, short flag);
void *FUN_0011b5c4(void *self, short flag);
void FUN_0013110c(void *self);
void FUN_0011c8f0(void *self);
void FUN_00118cf8(void *self, const void *other);
void FUN_00118cf0(void *self, void *other);
void FUN_00118304(void *self, short flag);
void FUN_0011cca0(void *self);
void FUN_00118a64(void *self, const void *other);
void FUN_00118a5c(void *self, void *other);
void FUN_001182ac(void *self, short flag);
int FUN_000def0c(MatchRule *rule);
bool FUN_000def58(MatchRule *rule);
void FUN_000de100(MatchRule *rule, int *score, unsigned char *deuce, int *winner);
int FUN_000de298(MatchRule *rule, int side);
int FUN_000de208(MatchRule *rule, int side);
int FUN_000de238(MatchRule *rule, int side);
int FUN_000de268(MatchRule *rule, int side);
int FUN_000dbc04(MatchRule *rule);
}

enum { BANNER_NONE = 27, SCENE_MODE_7 = 7 };

inline void ClearEvents(void *events)
{
    char empty[0x18];
    FUN_0011c8f0(events);
    FUN_00118cf8(empty, events);
    FUN_00118cf0(empty, events);
    FUN_00118304(empty, -1);
}

inline void ClearItems(void *items)
{
    char empty[0x18];
    FUN_0011cca0(items);
    FUN_00118a64(empty, items);
    FUN_00118a5c(empty, items);
    FUN_001182ac(empty, -1);
}

extern "C" int FUN_001196f0(BannerScreen *self, int event)
{
    if (DAT_00338b44 == 0)
        return 0;
    switch (event) {
    case 0:
        FUN_00119040(self);
        break;
    case 7:
        FUN_0011a078(self, 9);
        break;
    case 8:
        ClearEvents(self->events);
        ClearItems(self->items);
        FUN_0001f294(self);
        FUN_0011a4ac(self);
        FUN_0011a4e8(self);
        self->unk2c8 = 0;
        self->unk2c9 = 0;
        self->unk2ca = 0;
        self->unk2dc = 0;
        if (FUN_000def0c(DAT_00338b44) && !self->unkf1) {
            FUN_0011a078(self, 26);
            self->unkf1 = 1;
        } else {
            if (!FUN_000def0c(DAT_00338b44))
                self->unkf1 = 0;
            if (self->unkf0) {
                self->unkf0 = 0;
                FUN_0011a078(self, 1);
                FUN_0013110c(DAT_00340284);
                break;
            }
        }
        if (DAT_00338b44->unk8c == 0) {
            for (int i = 0; i < 2; i++) {
                if (self->action[i] != BANNER_NONE)
                    FUN_0011a078(self, self->action[i]);
            }
        }
        break;
    case 12: {
        FUN_00118980(self);
        unsigned char deuce;
        int score[2];
        int winner;
        int side = DAT_003386b0->players[DAT_00338b44->current]->side;
        FUN_000de100(DAT_00338b44, score, &deuce, &winner);
        if (DAT_00338b44->side0 == side || DAT_00338b44->side0 == (side ^ 1)) {
            if (!FUN_000def58(DAT_00338b44)) {
                if (DAT_00338b44->side0 == side)
                    FUN_0011a078(self, DAT_00338b44->side1 == side ? 19 : 7);
                else
                    FUN_0011a078(self, DAT_00338b44->side1 == (side ^ 1) ? 18 : 6);
            } else {
                FUN_0011a078(self, 8);
            }
            if (self->unk2ca)
                FUN_0011a2ac(self, 6, 200, 45.0f);
            else if (self->unk2c9)
                FUN_0011a2ac(self, 5, 100, 45.0f);
            else if (self->unk2c8)
                FUN_0011a2ac(self, 4, 50, 45.0f);
            FUN_0011b468(self);
            self->claimedSide = -1;
            self->priority = 0;
        }
        break;
    }
    case 13:
        FUN_00118980(self);
        if (!self->unk2dc) {
            FUN_0011a57c(self);
            self->unk2dc = 1;
        }
        if (self->unkf0) {
            if (DAT_00338b44->side1 == 0 || DAT_00338b44->side1 == 1)
                self->unkf0 = 0;
        }
        break;
    case 20:
        if (DAT_003386b0->mode != SCENE_MODE_7) {
            FUN_00119ebc(self);
        } else {
            for (int i = 0; i < 2; i++) {
                if (self->unk310[i])
                    FUN_0011a504(self, i, 0, 0.0f);
            }
        }
        self->unkf2 = 0;
        if (FUN_000de298(DAT_00338b44, -1) && !DAT_00338b44->unk5d && !FUN_000dbc04(DAT_00338b44)) {
            FUN_0011a078(self, 13);
            self->unkf2 = 1;
        }
        if (FUN_000de208(DAT_00338b44, -1)) {
            FUN_0011a078(self, 16);
            if (self->unkf2)
                FUN_0011a2ac(self, 0, 30, 180.0f);
            FUN_0011a2ac(self, 1, 50, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (FUN_000de238(DAT_00338b44, -1)) {
            FUN_0011a078(self, 15);
            if (self->unkf2)
                FUN_0011a2ac(self, 0, 30, 180.0f);
            FUN_0011a2ac(self, 2, 50, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (FUN_000de268(DAT_00338b44, -1)) {
            FUN_0011a078(self, 20);
            if (self->unkf2)
                FUN_0011a2ac(self, 0, 30, 180.0f);
            FUN_0011a2ac(self, 3, 30, self->unkf2 ? 180.0f : 155.0f);
            self->unkf2 = 0;
        } else if (DAT_00338b44->unk5d) {
            FUN_0011a078(self, 10);
        } else if (DAT_00338b44->unk84) {
            FUN_0011a078(self, 14);
        } else if (DAT_00338b44->unk5e) {
            FUN_0011a078(self, 3);
            break;
        } else if (DAT_00338b44->unk5f) {
            FUN_0011a078(self, 4);
            FUN_0011a2ac(self, 7, -30, 155.0f);
        } else if (FUN_000dbc04(DAT_00338b44)) {
            FUN_0011a078(self, 12);
        }
        if (self->unkf2)
            FUN_0011a2ac(self, 0, 30, 155.0f);
        FUN_0011b468(self);
        break;
    case 11:
        if (DAT_00338b44->unkb0)
            self->unkf0 = 1;
        break;
    case 14:
        FUN_00118980(self);
        break;
    case 24:
        self->unkf0 = 0;
        FUN_00119040(self);
        FUN_00118980(self);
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
        FUN_00118980(self);
        for (int i = 0; i < BANNER_COUNT; i++) {
            if (self->banners[i]) {
                delete self->banners[i];
                self->banners[i] = 0;
            }
        }
        if (self->unk3c) {
            FUN_0011aa84(self->unk3c, 1);
            self->unk3c = 0;
        }
        if (self->unk40) {
            FUN_0011b5c4(self->unk40, 1);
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
