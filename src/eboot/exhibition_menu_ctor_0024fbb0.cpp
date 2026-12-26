/* HSTMATCH module=EBOOT.BIN start=0x0024fbb0 end=0x00250314 symbol=__ct__14ExhibitionMenuFv lang=c++ data=0x002fcb10 */
/* Reconstruction by an AI agent from the disassembly (fields from the other functions of the class, 0x2505a0 to 0x25141c); exact match verified; names and types await human review. */
typedef unsigned char u8;

#include "hst/exhibition_menu.h"

#define HIDDEN_ORDER (-3842)
#define ITEM_ORDER (-4096)

struct SaveData {
    char pad00000[0x86cd0];
    int seen;              /* 0x86cd0 */
};

struct Party;

extern "C" {
extern int DAT_002fbef4;                /* level */
extern bool DAT_002fbef8;               /* one picture stands for both players */
extern bool DAT_002fbef9;               /* the character is drawn by lot */
extern bool DAT_002fbefa;               /* so is the rival */
extern int DAT_0034a780, DAT_0034a784;  /* pictures of the character and the rival */
extern ItemDef DAT_002fc4e0[];
extern const char *DAT_002fc154[];      /* names of the layers */
extern const char DAT_002fcb30[];       /* "data/menu/exhibition/exhiviton.lay" */
extern const char DAT_002fcb54[];
extern Party *DAT_003386c8;
extern SaveData *DAT_003415a8;
int FUN_00014934(const char *, const char *); /* strcmp */
Face *FUN_0008d994(Party *);
void FUN_000ffb3c(Picture *, int hidden);
void FUN_000ffc3c(Picture *, int order);
Picture *FUN_001026b8(Layer *, const char *);
void FUN_00103540(void *, float);
void FUN_001037c8(Face *, int);
Layer *FUN_001039d8(ExhibitionMenu *, const char *, int);
void FUN_00104118(ExhibitionMenu *, const char *, int);
void FUN_00110a78(Face *, int, int);
int FUN_001fea10(int, int, int);
int FUN_0024f724(int, ItemVec *, int);
int FUN_002505a0(ExhibitionMenu *, int, bool);
void FUN_0025060c(ExhibitionMenu *);
void FUN_002508ac(ExhibitionMenu *);
void FUN_002508b4(ExhibitionMenu *);
void FUN_00250cec(ExhibitionMenu *, int);
void FUN_00250f48(ExhibitionMenu *, int);
void FUN_00250f58(ExhibitionMenu *, bool);
void FUN_00250f68(ExhibitionMenu *, int, int);
void FUN_0025112c(ExhibitionMenu *, int, int, int);
void FUN_00251414(ExhibitionMenu *, int);
void FUN_00252214(ExhibitionMenu *, int);
}

static inline void TakePlace(ExhibitionMenu *self, int at, int item)
{
    self->place[at].x = (float)self->item[item]->x0;
    self->place[at].y = (float)self->item[item]->y0;
}

/* Constructor of the menu of an exhibition match: loads the layout, looks up its layers and pictures and sets the list of
   characters to the last choice. */
ExhibitionMenu::ExhibitionMenu() : state(0), unk30c(0), pickedRow(0)
{
    FUN_00104118(this, DAT_002fcb30, 0);
    FUN_00103540(this, 2000.0f);
    if (DAT_003415a8->seen == 0) {
        DAT_0034a780 = 0;
        DAT_0034a784 = 0;
        DAT_002fbef4 = 1;
        DAT_002fbef8 = 1;
        DAT_003415a8->seen = 1;
    }
    Group *group = 0;
    for (int i = 0; i < LAYER_COUNT; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002fc154[i], 0))->SetOrder(HIDDEN_ORDER);
        place[i].x = 0.0f;
        place[i].y = 0.0f;
        place[i].alpha = 1.0f;
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (FUN_00014934(DAT_002fc4e0[i].name, DAT_002fcb54) == 0) {
            for (int n = 1;; n++) {
                if (FUN_00014934(DAT_002fc4e0[i - n].name, DAT_002fcb54) == 0)
                    continue;
                int from = i - n;
                ItemDef *def = &DAT_002fc4e0[from];
                if (n == 1) {
                    group = item[from]->group;
                    item[from] = group->picture[0];
                    FUN_000ffc3c(item[from], ITEM_ORDER);
                    def->cell = item[from]->cell[0];
                }
                item[i] = group->picture[n];
                FUN_000ffc3c(item[i], ITEM_ORDER);
                DAT_002fc4e0[i].cell = item[i]->cell[0];
                break;
            }
        } else {
            Picture *picture = FUN_001026b8(layer[DAT_002fc4e0[i].layer], DAT_002fc4e0[i].name);
            item[i] = picture;
            if (picture) {
                FUN_000ffc3c(picture, ITEM_ORDER);
                DAT_002fc4e0[i].cell = item[i]->cell[0];
            }
        }
    }
    TakePlace(this, 4, 13);
    TakePlace(this, 5, 15);
    TakePlace(this, 6, 17);
    TakePlace(this, 7, 20);
    TakePlace(this, 8, 23);
    TakePlace(this, 9, 26);
    Picture *back[3] = {item[ITEM_BACK], item[ITEM_BACK + 1], item[ITEM_BACK + 2]};
    for (int i = 0; i < 3; i++) {
        back[i]->x1 = back[i]->x0 + 256;
        back[i]->y1 = back[i]->y0 + 256;
    }
    cursor = item[ITEM_CURSOR]->model;
    cursor->Rewind();
    cursor->SetOrder(-2);
    cursor->SetDepth(3000.0f);
    unk310 = 0;
    unk314 = 0;
    FUN_00250f68(this, -1, 0);
    face = 0;
    if (DAT_003386c8) {
        face = FUN_0008d994(DAT_003386c8);
        FUN_00103540(face, 2300.0f);
        if (face)
            FUN_00110a78(face, FUN_001fea10(18, 5, 0), 0);
    }
    if (face) {
        FUN_00103540(face, 100000.0f);
        FUN_001037c8(face, -1);
    }
    FUN_000ffb3c(item[ITEM_COVER], 1);
    FUN_000ffb3c(item[ITEM_BACK], 1);
    repeat[0] = 0;
    repeat[1] = 0;
    repeat[2] = 0;
    repeat[3] = 0;
    moreAbove = 0;
    moreBelow = 0;
    unk32c = 0;
    unk330 = 0;
    unk334 = 0;
    unk33c = 0;
    unk344 = 0;
    faceX = 0;
    int cell[MARK_ROWS][2] = { {15, -1}, {10, 14}, {5, 9}, {0, 4} };
    SetCell(item[ITEM_TITLE], DAT_002fc4e0[ITEM_TITLE].cell + cell[0][0]);
    for (int i = 1; i < MARK_ROWS; i++) {
        for (int k = 0; k < 2; k++) {
            if (cell[i][k] >= 0)
                SetCell(item[ITEM_FACE + i * 3 + k], DAT_002fc4e0[ITEM_FACE + i * 3 + k].cell + cell[i][k]);
        }
    }
    count = FUN_0024f724(0, &items, 1);
    FUN_00251414(this, 0);
    if (DAT_002fbef9)
        FUN_00250cec(this, 0);
    else
        FUN_00250cec(this, FUN_002505a0(this, DAT_0034a780, 0));
    rival = FUN_002505a0(this, DAT_0034a784, DAT_002fbefa);
    FUN_00250f48(this, DAT_002fbef4);
    FUN_00250f58(this, DAT_002fbef8);
    if (picked >= count) {
        FUN_00250cec(this, 0);
        FUN_00250f48(this, 0);
        FUN_00250f58(this, 0);
    }
    FUN_00252214(this, 1);
    unk31c = 0;
    unk320 = 0;
    unk378 = 0;
    unk37c = 0;
    unk380 = 0;
    FUN_002508ac(this);
    FUN_0025060c(this);
    FUN_002508b4(this);
    FUN_000ffb3c(item[ITEM_MARK_LEFT], 1);
    FUN_000ffb3c(item[ITEM_NUMBER], 1);
    FUN_000ffb3c(item[ITEM_MARK_RIGHT], 1);
    FUN_0025112c(this, 1, 1, 1);
}
