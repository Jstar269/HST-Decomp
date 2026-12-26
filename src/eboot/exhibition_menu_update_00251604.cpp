/* HSTMATCH module=EBOOT.BIN start=0x00251604 end=0x00252214 symbol=FUN_00251604 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/exhibition_menu.h"
#include "hst/pad_state.h"

typedef unsigned char u8;

enum { PAD_UP_BIT = 0x10, PAD_RIGHT_BIT = 0x20, PAD_DOWN_BIT = 0x40, PAD_LEFT_BIT = 0x80, PAD_SHOULDERS = 0x300 };
enum { SOUND_MOVE = 1 };

struct SoundPlayer;

extern "C" {
extern int DAT_002fbef4;                /* level */
extern bool DAT_002fbef8;               /* one picture stands for both players */
extern bool DAT_002fbef9;               /* the character is drawn by lot */
extern bool DAT_002fbefa;               /* so is the rival */
extern int DAT_0034a780, DAT_0034a784;  /* pictures of the character and the rival */
extern ItemDef DAT_002fc4e0[];
extern PadState *DAT_002cfc8c;
extern SoundPlayer DAT_0034179c;
extern const int DAT_002fcbe0;          /* lowest level */
extern const int DAT_002fcbe4;
void FUN_000ffb3c(Picture *, bool hidden);
void FUN_00103128(ExhibitionMenu *);
void FUN_0010b980(Model *, int cell, int);
int FUN_001b1c44(SoundPlayer *, int);
u8 FUN_001fe080(int *repeat, int button, int blocked);
int FUN_00250718(ExhibitionMenu *, int index, int step, int);
void FUN_00250788(ExhibitionMenu *, int delta);
void FUN_00250cec(ExhibitionMenu *, int index);
void FUN_00250f68(ExhibitionMenu *, int value, int enabled);
void FUN_0025112c(ExhibitionMenu *, int state, int forward, int silent);
void FUN_0025141c(ExhibitionMenu *);
void FUN_00252214(ExhibitionMenu *, int now);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* There is a sound when the frame of the cursor is another one. */
static inline void SoundIfMoved(ExhibitionMenu *self, int before)
{
    if (before != self->cursor->cell)
        FUN_001b1c44(&DAT_0034179c, SOUND_MOVE);
}

static inline void SetSingle(ExhibitionMenu *self, bool single)
{
    self->single = single;
    DAT_002fbef8 = single;
    int before = self->cursor->cell;
    FUN_0010b980(self->cursor, !self->single, 0);
    SoundIfMoved(self, before);
}

static inline void SetLevel(ExhibitionMenu *self, int level)
{
    self->level = level;
    DAT_002fbef4 = level;
    int before = self->cursor->cell;
    FUN_0010b980(self->cursor, (self->unk30c ? 3 : 2) + 2 - self->level, 0);
    SoundIfMoved(self, before);
}

static inline int LevelCount(ExhibitionMenu *self)
{
    return self->unk30c ? 4 : 3;
}

static inline void Show(Picture *picture, bool shown)
{
    FUN_000ffb3c(picture, !shown);
}

/* One frame of the menu: moves the choice with the pad, goes to the next or the previous page, and shows what belongs to it. */
extern "C" void FUN_00251604(ExhibitionMenu *self)
{
    int before = self->Current();
    u8 up = FUN_001fe080(&self->repeat[0], PAD_UP_BIT, PAD_SHOULDERS);
    u8 down = FUN_001fe080(&self->repeat[1], PAD_DOWN_BIT, PAD_SHOULDERS);
    u8 left = FUN_001fe080(&self->repeat[2], PAD_LEFT_BIT, PAD_SHOULDERS);
    u8 right = FUN_001fe080(&self->repeat[3], PAD_RIGHT_BIT, PAD_SHOULDERS);
    if (left) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00250718(self, before, -1, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00250718(self, before, -1, 0);
            break;
        case EXHIBITION_KIND:
            if (!self->single)
                SetSingle(self, true);
            break;
        }
    } else if (right) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00250718(self, before, 1, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00250718(self, before, 1, 0);
            break;
        case EXHIBITION_KIND:
            if (self->single)
                SetSingle(self, false);
            break;
        }
    } else if (up) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00250718(self, before, -8, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00250718(self, before, -8, 0);
            break;
        case EXHIBITION_LEVEL:
            SetLevel(self, Clamp(self->level + 1, DAT_002fcbe0, LevelCount(self) - 1));
            break;
        }
    } else if (down) {
        switch (self->State()) {
        case EXHIBITION_PICK:
            self->picked = FUN_00250718(self, before, 8, 0);
            break;
        case EXHIBITION_PICK_RIVAL:
            self->rival = FUN_00250718(self, before, 8, 0);
            break;
        case EXHIBITION_LEVEL:
            SetLevel(self, Clamp(self->level - 1, DAT_002fcbe4, LevelCount(self) - 1));
            break;
        }
    } else if (DAT_002cfc8c->byte8b.st1 == 0) {
        switch (self->State()) {
        case EXHIBITION_KIND:
            FUN_0025112c(self, EXHIBITION_LEVEL, 1, 0);
            FUN_000ffb3c(self->item[ITEM_MARK_LEFT], 0);
            SetCell(self->item[ITEM_MARK_LEFT], DAT_002fc4e0[ITEM_MARK_LEFT].cell + !self->single);
            FUN_000ffb3c(self->item[ITEM_NUMBER], 0);
            break;
        case EXHIBITION_LEVEL:
            FUN_0025112c(self, EXHIBITION_PICK, 1, 0);
            FUN_000ffb3c(self->item[ITEM_MARK_RIGHT], 0);
            SetCell(self->item[ITEM_MARK_RIGHT], DAT_002fc4e0[ITEM_MARK_RIGHT].cell + 3 - self->level);
            break;
        case EXHIBITION_PICK:
            if (DAT_002fbef8) {
                FUN_0025112c(self, EXHIBITION_START, 1, 0);
            } else if (DAT_002fbef9) {
                DAT_002fbefa = 1;
                FUN_0025112c(self, EXHIBITION_START, 1, 0);
            } else {
                self->pickedRow = self->row;
                FUN_0025112c(self, EXHIBITION_PICK_RIVAL, 1, 0);
                FUN_00250788(self, self->rival - self->picked + (DAT_002fbefa ? -1 : 0));
                FUN_0010b980(self->cursor, self->row + 6, 0);
                before = self->rival;
            }
            break;
        case EXHIBITION_PICK_RIVAL:
            if (!self->OnPickedRow())
                FUN_0025112c(self, EXHIBITION_START_RIVAL, 1, 0);
            break;
        }
    } else if (DAT_002cfc8c->byte8b.st2 == 0) {
        switch (self->State()) {
        case EXHIBITION_KIND:
            FUN_0025112c(self, EXHIBITION_LEFT, 0, 0);
            break;
        case EXHIBITION_LEVEL:
            FUN_0025112c(self, EXHIBITION_KIND, 0, 0);
            FUN_000ffb3c(self->item[ITEM_MARK_LEFT], 1);
            FUN_000ffb3c(self->item[ITEM_NUMBER], 1);
            FUN_00250f68(self, -1, 0);
            break;
        case EXHIBITION_PICK:
            FUN_0025112c(self, EXHIBITION_LEVEL, 0, 0);
            FUN_000ffb3c(self->item[ITEM_MARK_RIGHT], 1);
            break;
        case EXHIBITION_PICK_RIVAL:
            FUN_0025112c(self, EXHIBITION_PICK, 0, 0);
            FUN_00250788(self, self->picked - self->rival);
            before = self->picked;
            break;
        }
    }
    if (before != self->Current()) {
        FUN_001b1c44(&DAT_0034179c, SOUND_MOVE);
        FUN_00250cec(self, self->Current());
        FUN_00250788(self, self->Current() - before);
        if (self->level == 3)
            FUN_0025141c(self);
        else
            FUN_00250f68(self, -1, 0);
    }
    FUN_00252214(self, 0);
    if (DAT_002fbef9) {
        self->layer[LAYER_SINGLE]->Hide(1);
        self->layer[LAYER_PAIR]->Hide(1);
        self->layer[LAYER_ANY]->Hide(0);
        self->layer[LAYER_FACE_SINGLE]->Hide(1);
        self->layer[LAYER_FACE_PAIR]->Hide(1);
        self->layer[LAYER_FACE_ANY]->Hide(0);
    } else {
        self->layer[LAYER_SINGLE]->Hide(!DAT_002fbef8);
        self->layer[LAYER_PAIR]->Hide(DAT_002fbef8);
        self->layer[LAYER_ANY]->Hide(1);
        self->layer[LAYER_FACE_SINGLE]->Hide(!DAT_002fbef8);
        self->layer[LAYER_FACE_PAIR]->Hide(DAT_002fbef8);
        self->layer[LAYER_FACE_ANY]->Hide(1);
        SetCell(self->item[ITEM_PICKED_NAME], DAT_002fc4e0[ITEM_PICKED_NAME].cell + DAT_0034a780);
        for (int i = 0; i < 2; i++) {
            if (DAT_002fbef8) {
                FUN_000ffb3c(self->item[ITEM_NAME + i * 3], 1);
                FUN_000ffb3c(self->item[ITEM_NAME + 1 + i * 3], 1);
            } else {
                Show(self->item[ITEM_NAME + i * 3], i == 0 || (self->PicksRival() && !DAT_002fbefa));
                Show(self->item[ITEM_NAME + 1 + i * 3], i == 0 || (self->PicksRival() && !DAT_002fbefa));
            }
            SetCell(self->item[ITEM_NAME + i * 3], DAT_002fc4e0[ITEM_NAME + i * 3].cell + (i == 1 ? DAT_0034a784 : DAT_0034a780));
        }
        if (DAT_002fbef8) {
            FUN_000ffb3c(self->item[ITEM_ASK], 1);
            FUN_000ffb3c(self->item[ITEM_ASK_RIVAL], 1);
        } else {
            Show(self->item[ITEM_ASK], DAT_002fbefa && self->PicksRival());
            Show(self->item[ITEM_ASK_RIVAL], !DAT_002fbefa && self->PicksRival());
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
    FUN_00103128(self);
}
