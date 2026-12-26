/* HSTMATCH module=hstp_trans_main.prx start=0x0025ff04 end=0x00260668 symbol=__ct__14ExhibitionMenuFv lang=c++ data=0x003a5604 */
/* Reconstruction by an AI agent: port of exhibition_menu_ctor_0024fbb0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

#define MENU_PAGE B_0010873c
#include "hst/exhibition_menu.h"

#define HIDDEN_ORDER (-3842)
#define ITEM_ORDER (-4096)

struct SaveData {
    char pad00000[0x86cd0];
    int seen;              /* 0x86cd0 */
};

struct Party;

extern "C" {
extern int DAT_003a4908;                /* level */
extern bool DAT_003a490c;               /* one picture stands for both players */
extern bool DAT_003a490d;               /* the character is drawn by lot */
extern bool DAT_003a490e;               /* so is the rival */
extern int DAT_003f3ab0, DAT_003f3ab4;  /* pictures of the character and the rival */
extern ItemDef DAT_003a4fd4[];
extern const char *DAT_003a4c48[];      /* names of the layers */
extern const char DAT_003a5624[];       /* "data/menu/exhibition/exhiviton.lay" */
extern const char DAT_003a5648[];
extern Party *DAT_003e1a08;
extern SaveData *DAT_003ea8e8;
int FUN_00014934(const char *, const char *); /* strcmp */
Face *FUN_0008f170(Party *);
void FUN_00105470(Picture *, int hidden);
void FUN_00105570(Picture *, int order);
Picture *FUN_00108124(Layer *, const char *);
void FUN_00108e6c(void *, float);
void FUN_001090f4(Face *, int);
Layer *FUN_00109304(ExhibitionMenu *, const char *, int);
void FUN_00109a44(ExhibitionMenu *, const char *, int);
void FUN_0011988c(Face *, int, int);
int FUN_0020d1e0(int, int, int);
int FUN_0025fa78(int, ItemVec *, int);
int FUN_002608f4(ExhibitionMenu *, int, bool);
void FUN_00260960(ExhibitionMenu *);
void FUN_00260c00(ExhibitionMenu *);
void FUN_00260c08(ExhibitionMenu *);
void FUN_00261040(ExhibitionMenu *, int);
void FUN_0026129c(ExhibitionMenu *, int);
void FUN_002612ac(ExhibitionMenu *, bool);
void FUN_002612bc(ExhibitionMenu *, int, int);
void FUN_00261480(ExhibitionMenu *, int, int, int);
void FUN_00261768(ExhibitionMenu *, int);
void FUN_00262568(ExhibitionMenu *, int);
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
    FUN_00109a44(this, DAT_003a5624, 0);
    FUN_00108e6c(this, 2000.0f);
    if (DAT_003ea8e8->seen == 0) {
        DAT_003f3ab0 = 0;
        DAT_003f3ab4 = 0;
        DAT_003a4908 = 1;
        DAT_003a490c = 1;
        DAT_003ea8e8->seen = 1;
    }
    Group *group = 0;
    for (int i = 0; i < LAYER_COUNT; i++) {
        (layer[i] = FUN_00109304(this, DAT_003a4c48[i], 0))->SetOrder(HIDDEN_ORDER);
        place[i].x = 0.0f;
        place[i].y = 0.0f;
        place[i].alpha = 1.0f;
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        if (FUN_00014934(DAT_003a4fd4[i].name, DAT_003a5648) == 0) {
            for (int n = 1;; n++) {
                if (FUN_00014934(DAT_003a4fd4[i - n].name, DAT_003a5648) == 0)
                    continue;
                int from = i - n;
                ItemDef *def = &DAT_003a4fd4[from];
                if (n == 1) {
                    group = item[from]->group;
                    item[from] = group->picture[0];
                    FUN_00105570(item[from], ITEM_ORDER);
                    def->cell = item[from]->cell[0];
                }
                item[i] = group->picture[n];
                FUN_00105570(item[i], ITEM_ORDER);
                DAT_003a4fd4[i].cell = item[i]->cell[0];
                break;
            }
        } else {
            Picture *picture = FUN_00108124(layer[DAT_003a4fd4[i].layer], DAT_003a4fd4[i].name);
            item[i] = picture;
            if (picture) {
                FUN_00105570(picture, ITEM_ORDER);
                DAT_003a4fd4[i].cell = item[i]->cell[0];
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
    FUN_002612bc(this, -1, 0);
    face = 0;
    if (DAT_003e1a08) {
        face = FUN_0008f170(DAT_003e1a08);
        FUN_00108e6c(face, 2300.0f);
        if (face)
            FUN_0011988c(face, FUN_0020d1e0(18, 5, 0), 0);
    }
    if (face) {
        FUN_00108e6c(face, 100000.0f);
        FUN_001090f4(face, -1);
    }
    FUN_00105470(item[ITEM_COVER], 1);
    FUN_00105470(item[ITEM_BACK], 1);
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
    SetCell(item[ITEM_TITLE], DAT_003a4fd4[ITEM_TITLE].cell + cell[0][0]);
    for (int i = 1; i < MARK_ROWS; i++) {
        for (int k = 0; k < 2; k++) {
            if (cell[i][k] >= 0)
                SetCell(item[ITEM_FACE + i * 3 + k], DAT_003a4fd4[ITEM_FACE + i * 3 + k].cell + cell[i][k]);
        }
    }
    count = FUN_0025fa78(0, &items, 1);
    FUN_00261768(this, 0);
    if (DAT_003a490d)
        FUN_00261040(this, 0);
    else
        FUN_00261040(this, FUN_002608f4(this, DAT_003f3ab0, 0));
    rival = FUN_002608f4(this, DAT_003f3ab4, DAT_003a490e);
    FUN_0026129c(this, DAT_003a4908);
    FUN_002612ac(this, DAT_003a490c);
    if (picked >= count) {
        FUN_00261040(this, 0);
        FUN_0026129c(this, 0);
        FUN_002612ac(this, 0);
    }
    FUN_00262568(this, 1);
    unk31c = 0;
    unk320 = 0;
    unk378 = 0;
    unk37c = 0;
    unk380 = 0;
    FUN_00260c00(this);
    FUN_00260960(this);
    FUN_00260c08(this);
    FUN_00105470(item[ITEM_MARK_LEFT], 1);
    FUN_00105470(item[ITEM_NUMBER], 1);
    FUN_00105470(item[ITEM_MARK_RIGHT], 1);
    FUN_00261480(this, 1, 1, 1);
}
