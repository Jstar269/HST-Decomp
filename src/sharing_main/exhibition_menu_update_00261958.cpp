/* HSTMATCH module=hstp_trans_main.prx start=0x00261958 end=0x00262568 symbol=FUN_00261958 lang=c++ */
/* Reconstruction by an AI agent: port of exhibition_menu_update_00251604.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/exhibition_menu.h"
#include "hst/pad_state.h"

typedef unsigned char u8;

enum { PAD_UP_BIT = 0x10, PAD_RIGHT_BIT = 0x20, PAD_DOWN_BIT = 0x40, PAD_LEFT_BIT = 0x80, PAD_SHOULDERS = 0x300 };
enum { SOUND_MOVE = 1 };

struct SoundPlayer;

extern "C" {
extern int DAT_003a4908;                /* level */
extern bool DAT_003a490c;               /* one picture stands for both players */
extern bool DAT_003a490d;               /* the character is drawn by lot */
extern bool DAT_003a490e;               /* so is the rival */
extern int DAT_003f3ab0, DAT_003f3ab4;  /* pictures of the character and the rival */
extern ItemDef DAT_003a4fd4[];
extern PadState *DAT_003751d4;
extern SoundPlayer DAT_003eaad8;
extern const int DAT_003a56d4;          /* lowest level */
extern const int DAT_003a56d8;
void FUN_00105470(Picture *, bool hidden);
void FUN_00108a2c(ExhibitionMenu *);
void FUN_00111b58(Model *, int cell, int);
int FUN_001bfc3c(SoundPlayer *, int);
u8 FUN_0020c850(int *repeat, int button, int blocked);
int FUN_00260a6c(ExhibitionMenu *, int index, int step, int);
void FUN_00260adc(ExhibitionMenu *, int delta);
void FUN_00261040(ExhibitionMenu *, int index);
void FUN_002612bc(ExhibitionMenu *, int value, int enabled);
void FUN_00261480(ExhibitionMenu *, int state, int forward, int silent);
void FUN_00261770(ExhibitionMenu *);
void FUN_00262568(ExhibitionMenu *, int now);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* There is a sound when the frame of the cursor is another one. */
static inline void SoundIfMoved(ExhibitionMenu *self, int before)
{
    if (before != self->cursor->cell)
        FUN_001bfc3c(&DAT_003eaad8, SOUND_MOVE);
}

static inline void SetSingle(ExhibitionMenu *self, bool single)
{
    self->single = single;
    DAT_003a490c = single;
    int before = self->cursor->cell;
    FUN_00111b58(self->cursor, !self->single, 0);
    SoundIfMoved(self, before);
}

static inline void SetLevel(ExhibitionMenu *self, int level)
{
    self->level = level;
    DAT_003a4908 = level;
    int before = self->cursor->cell;
    FUN_00111b58(self->cursor, (self->unk30c ? 3 : 2) + 2 - self->level, 0);
    SoundIfMoved(self, before);
}

static inline int LevelCount(ExhibitionMenu *self)
{
    return self->unk30c ? 4 : 3;
}

static inline void Show(Picture *picture, bool shown)
{
    FUN_00105470(picture, !shown);
}

/* One frame of the menu: moves the choice with the pad, goes to the next or the previous page, and shows what belongs to it. */
extern "C" void FUN_00261958(ExhibitionMenu *self)
{
    int before = self->Current();
    u8 up = FUN_0020c850(&self->repeat[0], PAD_UP_BIT, PAD_SHOULDERS);
    u8 down = FUN_0020c850(&self->repeat[1], PAD_DOWN_BIT, PAD_SHOULDERS);
    u8 left = FUN_0020c850(&self->repeat[2], PAD_LEFT_BIT, PAD_SHOULDERS);
    u8 right = FUN_0020c850(&self->repeat[3], PAD_RIGHT_BIT, PAD_SHOULDERS);
    if (left) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00260a6c(self, before, -1, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00260a6c(self, before, -1, 0);
            break;
        case EXHIBITION_KIND:
            if (!self->single)
                SetSingle(self, true);
            break;
        }
    } else if (right) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00260a6c(self, before, 1, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00260a6c(self, before, 1, 0);
            break;
        case EXHIBITION_KIND:
            if (self->single)
                SetSingle(self, false);
            break;
        }
    } else if (up) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00260a6c(self, before, -8, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00260a6c(self, before, -8, 0);
            break;
        case EXHIBITION_LEVEL:
            SetLevel(self, Clamp(self->level + 1, DAT_003a56d4, LevelCount(self) - 1));
            break;
        }
    } else if (down) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00260a6c(self, before, 8, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00260a6c(self, before, 8, 0);
            break;
        case EXHIBITION_LEVEL:
            SetLevel(self, Clamp(self->level - 1, DAT_003a56d8, LevelCount(self) - 1));
            break;
        }
    } else if (DAT_003751d4->byte8b.st1 == 0) {
        switch (self->State()) {
        case EXHIBITION_KIND:
            FUN_00261480(self, EXHIBITION_LEVEL, 1, 0);
            FUN_00105470(self->item[ITEM_MARK_LEFT], 0);
            SetCell(self->item[ITEM_MARK_LEFT], DAT_003a4fd4[ITEM_MARK_LEFT].cell + !self->single);
            FUN_00105470(self->item[ITEM_NUMBER], 0);
            break;
        case EXHIBITION_LEVEL:
            FUN_00261480(self, EXHIBITION_PICK, 1, 0);
            FUN_00105470(self->item[ITEM_MARK_RIGHT], 0);
            SetCell(self->item[ITEM_MARK_RIGHT], DAT_003a4fd4[ITEM_MARK_RIGHT].cell + 3 - self->level);
            break;
        case EXHIBITION_PICK:
            if (DAT_003a490c) {
                FUN_00261480(self, EXHIBITION_START, 1, 0);
            } else if (DAT_003a490d) {
                DAT_003a490e = 1;
                FUN_00261480(self, EXHIBITION_START, 1, 0);
            } else {
                self->pickedRow = self->row;
                FUN_00261480(self, EXHIBITION_PICK_RIVAL, 1, 0);
                FUN_00260adc(self, self->rival - self->picked + (DAT_003a490e ? -1 : 0));
                FUN_00111b58(self->cursor, self->row + 6, 0);
                before = self->rival;
            }
            break;
        case EXHIBITION_PICK_RIVAL:
            if (!self->OnPickedRow())
                FUN_00261480(self, EXHIBITION_START_RIVAL, 1, 0);
            break;
        }
    } else if (DAT_003751d4->byte8b.st2 == 0) {
        switch (self->State()) {
        case EXHIBITION_KIND:
            FUN_00261480(self, EXHIBITION_LEFT, 0, 0);
            break;
        case EXHIBITION_LEVEL:
            FUN_00261480(self, EXHIBITION_KIND, 0, 0);
            FUN_00105470(self->item[ITEM_MARK_LEFT], 1);
            FUN_00105470(self->item[ITEM_NUMBER], 1);
            FUN_002612bc(self, -1, 0);
            break;
        case EXHIBITION_PICK:
            FUN_00261480(self, EXHIBITION_LEVEL, 0, 0);
            FUN_00105470(self->item[ITEM_MARK_RIGHT], 1);
            break;
        case EXHIBITION_PICK_RIVAL:
            FUN_00261480(self, EXHIBITION_PICK, 0, 0);
            FUN_00260adc(self, self->picked - self->rival);
            before = self->picked;
            break;
        }
    }
    if (before != self->Current()) {
        FUN_001bfc3c(&DAT_003eaad8, SOUND_MOVE);
        FUN_00261040(self, self->Current());
        FUN_00260adc(self, self->Current() - before);
        if (self->level == 3)
            FUN_00261770(self);
        else
            FUN_002612bc(self, -1, 0);
    }
    FUN_00262568(self, 0);
    if (DAT_003a490d) {
        self->layer[LAYER_SINGLE]->Hide(1);
        self->layer[LAYER_PAIR]->Hide(1);
        self->layer[LAYER_ANY]->Hide(0);
        self->layer[LAYER_FACE_SINGLE]->Hide(1);
        self->layer[LAYER_FACE_PAIR]->Hide(1);
        self->layer[LAYER_FACE_ANY]->Hide(0);
    } else {
        self->layer[LAYER_SINGLE]->Hide(!DAT_003a490c);
        self->layer[LAYER_PAIR]->Hide(DAT_003a490c);
        self->layer[LAYER_ANY]->Hide(1);
        self->layer[LAYER_FACE_SINGLE]->Hide(!DAT_003a490c);
        self->layer[LAYER_FACE_PAIR]->Hide(DAT_003a490c);
        self->layer[LAYER_FACE_ANY]->Hide(1);
        SetCell(self->item[ITEM_PICKED_NAME], DAT_003a4fd4[ITEM_PICKED_NAME].cell + DAT_003f3ab0);
        for (int i = 0; i < 2; i++) {
            if (DAT_003a490c) {
                FUN_00105470(self->item[ITEM_NAME + i * 3], 1);
                FUN_00105470(self->item[ITEM_NAME + 1 + i * 3], 1);
            } else {
                Show(self->item[ITEM_NAME + i * 3], i == 0 || (self->PicksRival() && !DAT_003a490e));
                Show(self->item[ITEM_NAME + 1 + i * 3], i == 0 || (self->PicksRival() && !DAT_003a490e));
            }
            SetCell(self->item[ITEM_NAME + i * 3], DAT_003a4fd4[ITEM_NAME + i * 3].cell + (i == 1 ? DAT_003f3ab4 : DAT_003f3ab0));
        }
        if (DAT_003a490c) {
            FUN_00105470(self->item[ITEM_ASK], 1);
            FUN_00105470(self->item[ITEM_ASK_RIVAL], 1);
        } else {
            Show(self->item[ITEM_ASK], DAT_003a490e && self->PicksRival());
            Show(self->item[ITEM_ASK_RIVAL], !DAT_003a490e && self->PicksRival());
        }
    }
    self->cursor->Hide(0);
    for (int i = 0; i < 2; i++) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->unk31c++;
            break;
        case EXHIBITION_LEVEL:
            self->unk320++;
            break;
        }
    }
    if (self->face)
        self->face->Update();
    FUN_00108a2c(self);
}
