/* HSTMATCH module=hstp_trans_main.prx start=0x001cee20 end=0x001cf558 symbol=FUN_001cee20 lang=c++ */
/* Reconstruction by an AI agent: port of save_state_init_001c0c0c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* First use of the save state (the object of record_table.h): points its parts into the save, checks that every item
   table of the game fits in the save, counts the items that exist in each table and prints the counts and sizes. */
#include "hst/shop_items.h"

#define ShopItemSetInit FUN_002a5040
#define ShopItemSetLoad FUN_002a5278
#define ShopItemSetDestroy FUN_002a50ec
#define ShopItemCount FUN_002a5188
#define ShopItemGet FUN_002a51a0
#define PartCount FUN_000dca08
#define PartGet FUN_000dca74
#define CourtCount FUN_00290228
#define CourtGet FUN_00290230
#define StringFormat FUN_000143b0
#define ErrorPrint FUN_001104b0
#define DebugPrint FUN_001c9440
#define SaveStateClear FUN_001cf6dc
#define SAVE DAT_003ea8e8
#define PARTS DAT_003e1e48
#define COURTS DAT_003f3b1c
#define TEXT_HEAD_LIMIT DAT_00391cd4
#define TEXT_BODY_LIMIT DAT_00391cec
#define TEXT_ETC_LIMIT DAT_00391d04
#define TEXT_RACKET_LIMIT DAT_00391d1c
#define TEXT_CAMERA_LIMIT DAT_00391d34
#define TEXT_MUSIC_LIMIT DAT_00391d54
#define TEXT_VOICE_LIMIT DAT_00391d70
#define TEXT_JUDGE_LIMIT DAT_00391d8c
#define TEXT_WALLPAPER_LIMIT DAT_00391da8
#define TEXT_FACE_COUNT DAT_00391dc4
#define TEXT_HEAD_COUNT DAT_00391dd8
#define TEXT_BODY_COUNT DAT_00391dec
#define TEXT_ETC_COUNT DAT_00391e00
#define TEXT_RACKET_COUNT DAT_00391e14
#define TEXT_COURT_COUNT DAT_00391e2c
#define TEXT_CAMERA_COUNT DAT_00391e40
#define TEXT_MUSIC_COUNT DAT_00391e5c
#define TEXT_VOICE_COUNT DAT_00391e74
#define TEXT_JUDGE_COUNT DAT_00391e8c
#define TEXT_WALLPAPER_COUNT DAT_00391ea4
#define TEXT_USER_SIZE DAT_00391ebc
#define TEXT_SAVE_SIZE DAT_00391ed8

enum {
    PART_FACE = 0, PART_HEAD = 1, PART_BODY = 2, PART_ETC = 3, PART_RACKET = 5,
    FACE_COUNT = 15, PART_MAX = 640, CAMERA_MAX = 3, MUSIC_MAX = 2, VOICE_MAX = 15, JUDGE_MAX = 1, WALLPAPER_MAX = 3,
    TICKET_COUNT = 8, SAVE_USER_SIZE = 0xe9e0, SAVE_SIZE = 0x979c0
};

/* The part of the save that belongs to one user. */
struct SaveUser {
    int unk000;
    char faces[840];        /* 0x004 */
    short heads[PART_MAX];  /* 0x34c */
    char bodies[PART_MAX];  /* 0x84c */
    char etc[PART_MAX];     /* 0xacc */
    char rackets[PART_MAX]; /* 0xd4c */
    char courts[21];        /* 0xfcc */
    char items[1];          /* 0xfe1 */
};

struct Save {
    char pad00[0x80];
    SaveUser user;          /* 0x80 */
};

struct Part {
    char pad00[0x60];
    signed char kind;       /* 0x60: negative when it does not exist */
};

struct Court {
    int unk00;
    short kind;             /* 0x04 */
};

struct PartTable;
struct CourtTable;

struct SaveState {
    SaveUser *user;         /* 0x00 */
    char *faces;            /* 0x04 */
    short *heads;           /* 0x08 */
    char *bodies;           /* 0x0c */
    char *etc;              /* 0x10 */
    char *rackets;          /* 0x14 */
    char *courts;           /* 0x18 */
    char *items;            /* 0x1c */
    char pad0020[0xb1 - 0x20];
    signed char unkb1, unkb2; /* 0xb1 */
    char pad00b3[0x8416 - 0xb3];
    short faceCount;        /* 0x8416 */
    short headCount;        /* 0x8418 */
    short bodyCount;        /* 0x841a */
    short etcCount;         /* 0x841c */
    short racketCount;      /* 0x841e */
    short courtCount;       /* 0x8420 */
    short ticketCount;      /* 0x8422 */
    short cameraCount;      /* 0x8424 */
    short musicCount;       /* 0x8426 */
    short voiceCount;       /* 0x8428 */
    short judgeCount;       /* 0x842a */
    short wallpaperCount;   /* 0x842c */
    char pad842e[0x8434 - 0x842e];
    bool unk8434;           /* 0x8434 */
    char pad8435[0x843c - 0x8435];
    bool ready;             /* 0x843c */
};

extern "C" {
void ShopItemSetInit(ShopItemSet *);
void ShopItemSetLoad(ShopItemSet *);
void ShopItemSetDestroy(ShopItemSet *, int);
int ShopItemCount(ShopItemSet *, int category);
ShopRec *ShopItemGet(ShopItemSet *, int category, int index);
int PartCount(PartTable *, int group);
Part *PartGet(PartTable *, int group, int index);
int CourtCount(CourtTable *);
Court *CourtGet(CourtTable *, int index);
int StringFormat(char *, const char *format, ...);
void ErrorPrint(const char *, int);
void DebugPrint(const char *format, ...);
void SaveStateClear(SaveState *, int);
extern Save *SAVE;
extern PartTable *PARTS;
extern CourtTable *COURTS;
extern const char TEXT_HEAD_LIMIT[], TEXT_BODY_LIMIT[], TEXT_ETC_LIMIT[], TEXT_RACKET_LIMIT[], TEXT_CAMERA_LIMIT[],
    TEXT_MUSIC_LIMIT[], TEXT_VOICE_LIMIT[], TEXT_JUDGE_LIMIT[], TEXT_WALLPAPER_LIMIT[], TEXT_FACE_COUNT[],
    TEXT_HEAD_COUNT[], TEXT_BODY_COUNT[], TEXT_ETC_COUNT[], TEXT_RACKET_COUNT[], TEXT_COURT_COUNT[],
    TEXT_CAMERA_COUNT[], TEXT_MUSIC_COUNT[], TEXT_VOICE_COUNT[], TEXT_JUDGE_COUNT[], TEXT_WALLPAPER_COUNT[],
    TEXT_USER_SIZE[], TEXT_SAVE_SIZE[];
}

struct ItemTables : ShopItemSet {
    ItemTables() { ShopItemSetInit(this); }
    ~ItemTables() { ShopItemSetDestroy(this, -1); }
};

extern "C" void FUN_001cee20(SaveState *self)
{
    if (!self->ready) {
        self->user = &SAVE->user;
        self->faces = self->user->faces;
        self->heads = self->user->heads;
        self->bodies = self->user->bodies;
        self->etc = self->user->etc;
        self->rackets = self->user->rackets;
        self->courts = self->user->courts;
        self->items = self->user->items;
        char text[256];
        ItemTables tables;
        ShopItemSetLoad(&tables);
        int headNum = PartCount(PARTS, PART_HEAD);
        int bodyNum = PartCount(PARTS, PART_BODY);
        int etcNum = PartCount(PARTS, PART_ETC);
        int racketNum = PartCount(PARTS, PART_RACKET);
        int courtNum = CourtCount(COURTS);
        int cameraNum = ShopItemCount(&tables, SHOP_ITEM_CAM);
        int musicNum = ShopItemCount(&tables, SHOP_ITEM_CD);
        int voiceNum = ShopItemCount(&tables, SHOP_ITEM_VOICE);
        int judgeNum = ShopItemCount(&tables, SHOP_ITEM_JUDGE_VOICE);
        int wallpaperNum = ShopItemCount(&tables, SHOP_ITEM_WALLPAPER);
        if (headNum > PART_MAX) {
            StringFormat(text, TEXT_HEAD_LIMIT, headNum, PART_MAX);
            ErrorPrint(text, 0);
        }
        if (bodyNum > PART_MAX) {
            StringFormat(text, TEXT_BODY_LIMIT, bodyNum, PART_MAX);
            ErrorPrint(text, 0);
        }
        if (etcNum > PART_MAX) {
            StringFormat(text, TEXT_ETC_LIMIT, etcNum, PART_MAX);
            ErrorPrint(text, 0);
        }
        if (racketNum > PART_MAX) {
            StringFormat(text, TEXT_RACKET_LIMIT, racketNum, PART_MAX);
            ErrorPrint(text, 0);
        }
        if (cameraNum > CAMERA_MAX) {
            StringFormat(text, TEXT_CAMERA_LIMIT, cameraNum, CAMERA_MAX);
            ErrorPrint(text, 0);
        }
        if (musicNum > MUSIC_MAX) {
            StringFormat(text, TEXT_MUSIC_LIMIT, musicNum, MUSIC_MAX);
            ErrorPrint(text, 0);
        }
        if (voiceNum > VOICE_MAX) {
            StringFormat(text, TEXT_VOICE_LIMIT, voiceNum, VOICE_MAX);
            ErrorPrint(text, 0);
        }
        if (judgeNum > JUDGE_MAX) {
            StringFormat(text, TEXT_JUDGE_LIMIT, judgeNum, JUDGE_MAX);
            ErrorPrint(text, 0);
        }
        if (wallpaperNum > WALLPAPER_MAX) {
            StringFormat(text, TEXT_WALLPAPER_LIMIT, wallpaperNum, WALLPAPER_MAX);
            ErrorPrint(text, 0);
        }
        int faceExist = 0, headExist = 0, bodyExist = 0, etcExist = 0, racketExist = 0, courtExist = 0, cameraExist = 0;
        for (int i = 0; i < FACE_COUNT; i++) {
            Part *part = PartGet(PARTS, PART_FACE, i);
            if (part != 0 && part->kind >= 0)
                faceExist++;
        }
        for (int i = 0; i < headNum; i++) {
            Part *part = PartGet(PARTS, PART_HEAD, i);
            if (part != 0 && part->kind >= 0)
                headExist++;
        }
        for (int i = 0; i < bodyNum; i++) {
            Part *part = PartGet(PARTS, PART_BODY, i);
            if (part != 0 && part->kind >= 0)
                bodyExist++;
        }
        for (int i = 0; i < etcNum; i++) {
            Part *part = PartGet(PARTS, PART_ETC, i);
            if (part != 0 && part->kind >= 0)
                etcExist++;
        }
        for (int i = 0; i < racketNum; i++) {
            Part *part = PartGet(PARTS, PART_RACKET, i);
            if (part != 0 && part->kind >= 0)
                racketExist++;
        }
        for (int i = 0; i < courtNum; i++) {
            Court *court = CourtGet(COURTS, i);
            if (court != 0 && court->kind >= 0)
                courtExist++;
        }
        for (int i = 0; i < cameraNum; i++) {
            ShopRec *item = ShopItemGet(&tables, SHOP_ITEM_CAM, i);
            if (item != 0 && item->col[0] >= 0)
                cameraExist++;
        }
        self->faceCount = faceExist;
        self->headCount = headExist;
        self->bodyCount = bodyExist;
        self->etcCount = etcExist;
        self->racketCount = racketExist;
        self->courtCount = courtExist;
        self->ticketCount = TICKET_COUNT;
        self->cameraCount = cameraExist;
        self->musicCount = musicNum;
        self->voiceCount = voiceNum;
        self->judgeCount = judgeNum;
        self->wallpaperCount = wallpaperNum;
        self->unk8434 = false;
        DebugPrint(TEXT_FACE_COUNT, faceExist);
        DebugPrint(TEXT_HEAD_COUNT, headExist);
        DebugPrint(TEXT_BODY_COUNT, bodyExist);
        DebugPrint(TEXT_ETC_COUNT, etcExist);
        DebugPrint(TEXT_RACKET_COUNT, racketExist);
        DebugPrint(TEXT_COURT_COUNT, courtExist);
        DebugPrint(TEXT_CAMERA_COUNT, cameraExist);
        DebugPrint(TEXT_MUSIC_COUNT, musicNum);
        DebugPrint(TEXT_VOICE_COUNT, voiceNum);
        DebugPrint(TEXT_JUDGE_COUNT, judgeNum);
        DebugPrint(TEXT_WALLPAPER_COUNT, wallpaperNum);
        DebugPrint(TEXT_USER_SIZE, SAVE_USER_SIZE);
        DebugPrint(TEXT_SAVE_SIZE, SAVE_SIZE);
        self->unkb1 = -1;
        self->unkb2 = -1;
        self->ready = true;
        SaveStateClear(self, 0);
    }
}
