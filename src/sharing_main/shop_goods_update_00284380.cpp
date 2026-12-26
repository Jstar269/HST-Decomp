/* HSTMATCH module=hstp_trans_main.prx start=0x00284380 end=0x00287d7c symbol=FUN_00284380 lang=c++ data=0x003a71c8 */
/* Reconstruction by an AI agent: port of shop_goods_update_00273284.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the shop's pages of heads, bodies and accessories: scrolls the list, moves the cursor, shows the chosen
   article on the character and turns it, and asks whether it is to be bought. */
#define HST_SHARING_MAIN
#include "hst/shop_page.h"

#pragma inline_depth(8)

#define GOODS DAT_003e1e48
#define GetGoods FUN_000dca74
#define HeadPicture FUN_00227bb4
#define BodyPicture FUN_00227d2c
#define AccessoryPicture FUN_00227f3c
#define HideItemPanes FUN_00288ac4
#define DigitsShown FUN_0022d1f8
#define LoadHeadTask FUN_00281530
#define LoadBodyTask FUN_002812cc
#define LoadAccessoryTask FUN_00281698
#define RotateZ FUN_0004d698
#define TEXT_NAMEBOX DAT_003a7060
#define TEXT_NEW DAT_003a707c
#define TEXT_POINTS DAT_003a7084
#define TEXT_HEAD DAT_003a709c
#define TEXT_BODY DAT_003a70a4
#define TEXT_ACCESSORY DAT_003a70ac
#define TEXT_OTHER DAT_003a70b4
#define TEXT_BG DAT_003a70c0
#define TEXT_POINTBG DAT_003a70c4
#define TEXT_ITEMNAME DAT_003a71a0

enum { TEXT_ACCESSORIES = 0, TEXT_BODIES = 1, TEXT_HEADS = 3 };
enum { HELP_HEADS = 3, HELP_BODIES = 4, HELP_ACCESSORIES = 5 };

extern "C" {
extern void *GOODS;
extern const char TEXT_NAMEBOX[];       /* "s_namebox%d0" */
extern const char TEXT_NEW[];           /* "s_new%d" */
extern const char TEXT_POINTS[];        /* "s_toku%d" */
extern const char TEXT_HEAD[];          /* "s_head0" */
extern const char TEXT_BODY[];          /* "s_body0" */
extern const char TEXT_ACCESSORY[];     /* "s_acc0" */
extern const char TEXT_OTHER[];         /* "s_other0" */
extern const char TEXT_BG[];            /* "bg" */
extern const char TEXT_POINTBG[];       /* "s_pointbg0" */
extern const char TEXT_ITEMNAME[];      /* "s_itemname0" */

GoodsRow *GetGoods(void *, int kind, int id);
void HeadPicture(int *sprite, int *frame, int id);
void BodyPicture(int *sprite, int *frame, int id);
void AccessoryPicture(int *sprite, int *frame, int id);
void HideItemPanes(ShopRoom *);
int DigitsShown(DigitPanel *);
void LoadHeadTask(ShopRoom *);
void LoadBodyTask(ShopRoom *);
void LoadAccessoryTask(ShopRoom *);
void RotateZ(Matrix44 *, const Matrix44 *, float);
}

/* Shows one sprite of a pane and hides the others. */
static inline void ShowOnly(ShopPane *pane, int shown)
{
    for (int i = 0; i < pane->spriteCount; i++)
        HideSprite(pane->GetSprite(i), i != shown);
}

/* Sets the frame of a picture that has only one. */
static inline void SetFrames(Sprite *picture, int frame)
{
    picture->frame = frame;
    picture->firstFrame = frame;
}

/* The page's colour of the box of an article. */
static inline void SetBoxColor(ShopRoom *self, int i)
{
    if (self->state == SHOP_HEADS)
        ColorSprite(self->marks[MARK_BOX][i].select, 0x803e687fu);
    else if (self->state == SHOP_BODIES)
        ColorSprite(self->marks[MARK_BOX][i].select, 0x807f5c3eu);
    else if (self->state == SHOP_ACCESSORIES)
        ColorSprite(self->marks[MARK_BOX][i].select, 0x80547853u);
}

/* The name over the list: the page's own is shown, the others are hidden. */
static inline void ShowPageName(ShopPane *top, int head, int body, int accessory)
{
    HideSprite(FindSprite(top, TEXT_HEAD), head);
    HideSprite(FindSprite(top, TEXT_BODY), body);
    HideSprite(FindSprite(top, TEXT_ACCESSORY), accessory);
    HideSprite(FindSprite(top, TEXT_OTHER), 1);
}

/* The page's colour behind the points. */
static inline void SetPointColor(ShopRoom *self)
{
    if (self->state == SHOP_HEADS)
        ColorSprite(GetSprite(self, TEXT_BG, TEXT_POINTBG), 0x8019527fu);
    if (self->state == SHOP_BODIES)
        ColorSprite(GetSprite(self, TEXT_BG, TEXT_POINTBG), 0x807f4311u);
    if (self->state == SHOP_ACCESSORIES)
        ColorSprite(GetSprite(self, TEXT_BG, TEXT_POINTBG), 0x802c6e2au);
}

/* Puts the hand on the tab of the page. */
static inline void PlaceHandOnTab(ShopRoom *self)
{
    if (self->state == SHOP_HEADS)
        PlaceHand(self, 0);
    else if (self->state == SHOP_BODIES)
        PlaceHand(self, 1);
    else if (self->state == SHOP_ACCESSORIES)
        PlaceHand(self, 2);
}

/* The help that goes with the page. */
static inline void ShowStateHelp(ShopRoom *self, ShopStage *help)
{
    if (self->state == SHOP_HEADS)
        Help(help, HELP_RACKETS, HELP_HEADS);
    else if (self->state == SHOP_BODIES)
        Help(help, HELP_RACKETS, HELP_BODIES);
    else if (self->state == SHOP_ACCESSORIES)
        Help(help, HELP_RACKETS, HELP_ACCESSORIES);
}

/* The help for a page without a chosen article. */
static inline void ShowPageHelp(ShopRoom *self)
{
    ShopStage *help = HelpLine(SCENE);
    if (AllBought(SAVE))
        Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
    else if (self->rackets.count == 0 && self->bodies.count == 0 && self->heads.count == 0
             && self->accessories.count == 0)
        Help(help, HELP_TOO_DEAR, HELP_NO_GOODS);
    else if (!self->unk8ce)
        ShowStateHelp(self, help);
}

extern "C" void FUN_00284380(ShopRoom *self)
{
    ShopCart &cart = self->cart;
    for (int i = 0; i < 4; i++) {
        char name[64];
        sprintf(name, TEXT_NAMEBOX, i);
        RankSprite(GetSprite(self, SHADOWBOXBG, name), 4);
    }
    ShopList *list = &self->accessories;
    if (self->state == SHOP_HEADS) {
        RankSprite(GetSprite(self, SHADOWBOXBG, "s_namebox00"), 5);
        list = &self->heads;
    } else if (self->state == SHOP_BODIES) {
        RankSprite(GetSprite(self, SHADOWBOXBG, "s_namebox10"), 5);
        list = &self->bodies;
    } else if (self->state == SHOP_ACCESSORIES) {
        RankSprite(GetSprite(self, SHADOWBOXBG, "s_namebox20"), 5);
    }

    if (self->scrolling == SCROLL_DOWN) {
        if (self->scrollFrame == 0) {
            ResetLeftPane(self);
            self->gaugeShown = 0;
            for (int i = 0; i < ENTRY_MARKS; i++) {
                char name[32];
                unsigned item = i + GetScroll(self) * ROW_ITEMS;
                if (item < list->count) {
                    if (!(*list)[item].sold) {
                        if ((*list)[item].isNew) {
                            sprintf(name, TEXT_NEW, i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                        if ((*list)[item].hasPoints) {
                            sprintf(name, TEXT_POINTS, i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                    }
                    if ((*list)[item].kind == ARTICLE_ACCESSORY)
                        sprintf(name, "s_accessories1%d", i);
                    else if ((*list)[item].kind == ARTICLE_BODY)
                        sprintf(name, "s_body1%d", i);
                    else if ((*list)[item].kind == ARTICLE_HEAD)
                        sprintf(name, "s_head1%d", i);
                    int sprite;
                    int frame;
                    ShopPane *picture = FindSprite(self->leftPane, name)->pane;
                    if (self->state == SHOP_HEADS)
                        HeadPicture(&sprite, &frame, self->heads[item].id);
                    else if (self->state == SHOP_BODIES)
                        BodyPicture(&sprite, &frame, self->bodies[item].id);
                    else if (self->state == SHOP_ACCESSORIES)
                        AccessoryPicture(&sprite, &frame, self->accessories[item].id);
                    SetFrames(SpriteAt(picture, sprite), frame);
                    ShowOnly(picture, sprite);
                    picture->SetPriority(5);
                    if ((*list)[item].sold)
                        HideSprite(self->marks[MARK_SOLD][i].select, 0);
                    else if ((*list)[item].price > self->points && !(*list)[item].inCart)
                        HideSprite(self->marks[MARK_DEAR][i].select, 0);
                } else {
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                }
                HideSprite(self->marks[MARK_BOX][i].select, 0);
                SetBoxColor(self, i);
            }
        }
        Matrix44 matrix = self->leftPane->matrix;
        matrix.r3.y -= ROW_HEIGHT / self->scrollFrames;
        CopyMatrix(self->leftPane, matrix);
        UpdateMatrix(self->leftPane);
        if (self->scrollFrame >= self->scrollFrames - 1) {
            if (self->scrolling != SCROLL_NONE) {
                self->scrolling = SCROLL_NONE;
                self->scrollFrame = 0;
            }
            self->scrolled = 1;
            AddScroll(self, 1);
        }
        self->scrollFrame++;
        return;
    }
    if (self->scrolling == SCROLL_UP) {
        if (self->scrollFrame == 0) {
            ResetLeftPane(self);
            self->gaugeShown = 0;
            for (int i = 0; i < ENTRY_MARKS; i++) {
                char name[32];
                unsigned item = i + (GetScroll(self) - 1) * ROW_ITEMS;
                if (item < list->count) {
                    if (!(*list)[item].sold) {
                        if ((*list)[item].isNew) {
                            sprintf(name, TEXT_NEW, i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                        if ((*list)[item].hasPoints) {
                            sprintf(name, TEXT_POINTS, i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                    }
                    if ((*list)[item].kind == ARTICLE_ACCESSORY)
                        sprintf(name, "s_accessories1%d", i);
                    else if ((*list)[item].kind == ARTICLE_BODY)
                        sprintf(name, "s_body1%d", i);
                    else if ((*list)[item].kind == ARTICLE_HEAD)
                        sprintf(name, "s_head1%d", i);
                    int sprite;
                    int frame;
                    ShopPane *picture = FindSprite(self->leftPane, name)->pane;
                    if (self->state == SHOP_HEADS)
                        HeadPicture(&sprite, &frame, self->heads[item].id);
                    else if (self->state == SHOP_BODIES)
                        BodyPicture(&sprite, &frame, self->bodies[item].id);
                    else if (self->state == SHOP_ACCESSORIES)
                        AccessoryPicture(&sprite, &frame, self->accessories[item].id);
                    SetFrames(SpriteAt(picture, sprite), frame);
                    ShowOnly(picture, sprite);
                    picture->SetPriority(5);
                    if ((*list)[item].sold)
                        HideSprite(self->marks[MARK_SOLD][i].select, 0);
                    else if ((*list)[item].price > self->points && !(*list)[item].inCart)
                        HideSprite(self->marks[MARK_DEAR][i].select, 0);
                } else {
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                }
                HideSprite(self->marks[MARK_BOX][i].select, 0);
                SetBoxColor(self, i);
            }
            Matrix44 matrix = self->leftMatrix;
            matrix.r3.y -= (float)ROW_HEIGHT;
            CopyMatrix(self->leftPane, matrix);
            UpdateMatrix(self->leftPane);
        }
        Matrix44 matrix = self->leftPane->matrix;
        matrix.r3.y += ROW_HEIGHT / self->scrollFrames;
        CopyMatrix(self->leftPane, matrix);
        UpdateMatrix(self->leftPane);
        if (self->scrollFrame >= self->scrollFrames - 1) {
            if (self->scrolling != SCROLL_NONE) {
                self->scrolling = SCROLL_NONE;
                self->scrollFrame = 0;
            }
            self->scrolled = 1;
            AddScroll(self, -1);
        }
        self->scrollFrame++;
        return;
    }

    if (self->changed || self->scrolled) {
        ShowPanes(self);
        ShopPane *top = FindPane(&self->pane, LTOP, 0);
        if (self->state == SHOP_HEADS)
            ShowPageName(top, 0, 1, 1);
        else if (self->state == SHOP_BODIES)
            ShowPageName(top, 1, 0, 1);
        else if (self->state == SHOP_ACCESSORIES)
            ShowPageName(top, 1, 1, 0);
        if (self->state == SHOP_HEADS)
            self->boxBack->SetColor(0x8002457fu);
        else if (self->state == SHOP_BODIES)
            self->boxBack->SetColor(0x807f4311u);
        else if (self->state == SHOP_ACCESSORIES)
            self->boxBack->SetColor(0x802c6e2au);
        self->shownCount = 0;
        if (self->cursorFrames > 0)
            SetScroll(self, GetOldScroll(self));
        if (list->count == 0) {
            SetRows(self->scroll, 1, SHOWN_ROWS);
        } else {
            SetRows(self->scroll, (list->count - 1) / ROW_ITEMS + 1, SHOWN_ROWS);
        }
        self->scroll->scrollPos = (float)GetScroll(self);
        for (int i = 0; i < SHOWN_ITEMS; i++) {
            char name[32];
            unsigned item = i + GetScroll(self) * ROW_ITEMS;
            if (item < list->count) {
                if (!(*list)[item].sold) {
                    if ((*list)[item].isNew) {
                        sprintf(name, TEXT_NEW, i);
                        HideSprite(FindSprite(self->leftPane, name), 0);
                    }
                    if ((*list)[item].hasPoints) {
                        sprintf(name, TEXT_POINTS, i);
                        HideSprite(FindSprite(self->leftPane, name), 0);
                    }
                    (*list)[item].seen = 1;
                }
                if (self->state == SHOP_HEADS)
                    sprintf(name, "s_head1%d", i);
                else if (self->state == SHOP_BODIES)
                    sprintf(name, "s_body1%d", i);
                else if (self->state == SHOP_ACCESSORIES)
                    sprintf(name, "s_accessories1%d", i);
                int sprite;
                int frame;
                ShopPane *picture = FindSprite(self->leftPane, name)->pane;
                if (self->state == SHOP_HEADS)
                    HeadPicture(&sprite, &frame, self->heads[item].id);
                else if (self->state == SHOP_BODIES)
                    BodyPicture(&sprite, &frame, self->bodies[item].id);
                else if (self->state == SHOP_ACCESSORIES)
                    AccessoryPicture(&sprite, &frame, self->accessories[item].id);
                SetFrames(SpriteAt(picture, sprite), frame);
                ShowOnly(picture, sprite);
                picture->SetPriority(5);
                if ((*list)[item].sold)
                    HideSprite(self->marks[MARK_SOLD][i].select, 0);
                else if ((*list)[item].price > self->points && !(*list)[item].inCart)
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                self->shownCount++;
            } else {
                HideSprite(self->marks[MARK_DEAR][i].select, 0);
            }
            HideSprite(self->marks[MARK_BOX][i].select, 0);
            SetBoxColor(self, i);
        }
        if (list->count == 0) {
            SetCursorCount(self->hand, 0, 3);
            if (self->byButton) {
                PlaceHandOnTab(self);
                ShowKeys(self);
                self->byButton = 0;
            }
        } else {
            unsigned char onTabs = IsOnTabs(self);
            SetCursorCount(self->hand, 0, self->shownCount + 3);
            if (self->byButton) {
                if (onTabs) {
                    PlaceHandOnTab(self);
                    ShowKeys(self);
                } else {
                    MoveCursor(self, GetCursor(self));
                }
                self->byButton = 0;
            } else if (self->scrolled) {
                MoveCursor(self, GetOldCursor(self));
            }
        }
    }

    if (self->pressUp) {
        int pos = self->hand->pos;
        if (pos >= FIRST_ITEM && pos < FIRST_ITEM + ROW_ITEMS && GetScroll(self) == 0 && !self->locked) {
            PlaceHandOnTab(self);
            ClearPad(self);
            self->shownItem = -1;
            ShowKeys(self);
            PlaySound(SOUNDS, SOUND_BACK);
        }
    }
    if (self->right && !self->locked) {
        int pos = self->hand->pos;
        if (pos < FIRST_ITEM && self->cursorFrames <= 0) {
            if (self->state == SHOP_HEADS)
                ChangeState(self, SHOP_BODIES);
            else if (self->state == SHOP_BODIES)
                ChangeState(self, SHOP_ACCESSORIES);
            else if (self->state == SHOP_ACCESSORIES)
                ChangeState(self, SHOP_RACKETS);
            LeavePage(self);
            self->byButton = 1;
            PlaySound(SOUNDS, SOUND_PAGE);
            return;
        }
        if (pos == FIRST_ITEM + SHOWN_ITEMS - 1) {
            SetOldCursor(self, SHOWN_ITEMS);
            if (pos / ROW_ITEMS == (self->shownCount + 3) / ROW_ITEMS) {
                unsigned last = (list->count - 1) / ROW_ITEMS;
                if (GetScroll(self) + SHOWN_ROWS - 1 < last)
                    StartScroll(self, SCROLL_DOWN, 3);
            }
        } else if (pos < self->shownCount + 3) {
            StepCursor(self, pos + 1);
        }
    }
    if (self->left && !self->locked) {
        int pos = self->hand->pos;
        if (pos < FIRST_ITEM && self->cursorFrames <= 0) {
            int state = self->GetState();
            if (self->pressLeft && state == SHOP_HEADS)
                ChangeState(self, SHOP_RACKETS);
            else if (self->state == SHOP_BODIES)
                ChangeState(self, SHOP_HEADS);
            else if (self->state == SHOP_ACCESSORIES)
                ChangeState(self, SHOP_BODIES);
            self->byButton = 1;
            LeavePage(self);
            if (state != self->state)
                PlaySound(SOUNDS, SOUND_PAGE);
            return;
        }
        if (pos == FIRST_ITEM) {
            SetOldCursor(self, FIRST_ITEM + ROW_ITEMS - 1);
            pos = self->hand->pos;
            if (pos >= FIRST_ITEM && pos < FIRST_ITEM + ROW_ITEMS && GetScroll(self) > 0)
                StartScroll(self, SCROLL_UP, 2);
        } else {
            StepCursor(self, pos - 1);
        }
    }
    if (self->up && !self->locked) {
        SetOldCursor(self, self->hand->pos);
        int pos = self->hand->pos;
        if (pos >= FIRST_ITEM && pos < FIRST_ITEM + ROW_ITEMS) {
            if (GetScroll(self) > 0)
                StartScroll(self, SCROLL_UP, 2);
        } else if (pos >= FIRST_ITEM) {
            MoveCursor(self, pos - ROW_ITEMS);
            PlaySound(SOUNDS, SOUND_MOVE);
        }
    } else if (self->down && self->shownCount != 0 && !self->locked) {
        int pos = self->hand->pos;
        SetOldCursor(self, pos);
        if (pos / ROW_ITEMS == (self->shownCount + 3) / ROW_ITEMS) {
            unsigned last = (list->count - 1) / ROW_ITEMS;
            if (GetScroll(self) + SHOWN_ROWS - 1 < last)
                StartScroll(self, SCROLL_DOWN, 3);
        } else {
            MoveCursor(self, pos + ROW_ITEMS);
            if (pos >= 0 && pos < FIRST_ITEM) {
                ShowKeys(self);
                PlaySound(SOUNDS, SOUND_DECIDE);
            } else {
                PlaySound(SOUNDS, SOUND_MOVE);
            }
        }
    }
    if (self->cursorFrames > 0) {
        MoveCursor(self, self->nextCursor);
        self->cursorFrames--;
    }

    int item = self->hand->pos - FIRST_ITEM;
    if (item < 0) {
        for (int i = 0; i < SHOWN_ITEMS; i++) {
            HideSprite(self->marks[MARK_SELECT][i].select, 1);
            HideSprite(self->marks[MARK_SELECT][i].lighting, 1);
        }
        SetText(FindSprite(self->rightPane, TEXT_ITEMNAME)->pane, NO_NAME, 0);
        SetPointColor(self);
        ShowBuyKey(self, 0);
        ShowPrice(self, 0, 0);
        ShowDigits(self->digits, 0);
        ShowPageHelp(self);
        return;
    }
    ShowBuyKey(self, 1);
    if (list->count == 0) {
        self->hand->SetHidden(1);
        ShowPrice(self, 0, 0);
        ShopPane *text = FindSprite(self->rightPane, TEXT_ITEMNAME)->pane;
        SetText(text, NO_NAME, 0);
        text->SetColor(COLOR_BLACK);
        ShowPageHelp(self);
        if (PAD->byte8b.st3 == 0)
            PlaySound(SOUNDS, SOUND_REFUSE);
    } else {
        ShowPrice(self, (*list)[GetScroll(self) * ROW_ITEMS + item].price, 1);
        self->gaugeShown = 1;
        SelectMark(self, item);
        if (item != self->shownItem || self->scrolled) {
            self->modelChanged = 1;
            PlaceLady(-0.205f, -0.82f, 4.1f);
            StartWait(self);
            ShopStage *help = HelpLine(SCENE);
            ShowStateHelp(self, help);
            if (AllBought(SAVE))
                Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
            HideItemPanes(self);
            if ((*list)[GetScroll(self) * ROW_ITEMS + item].sold) {
                Help(HelpLine(SCENE), HELP_SOLD, 0);
                self->itemParts->SetHidden(0);
                SetPointColor(self);
                if (DigitsShown(self->digits))
                    ShowDigits(self->digits, 0);
            } else {
                if ((*list)[GetScroll(self) * ROW_ITEMS + item].price > self->points)
                    Help(HelpLine(SCENE), HELP_TOO_DEAR, 0);
                self->itemParts->SetHidden(1);
                GoodsRow *goods;
                if (self->state == SHOP_HEADS)
                    goods = GetGoods(GOODS, ARTICLE_HEAD, (*list)[GetScroll(self) * ROW_ITEMS + item].id);
                else if (self->state == SHOP_BODIES)
                    goods = GetGoods(GOODS, ARTICLE_BODY, (*list)[GetScroll(self) * ROW_ITEMS + item].id);
                else if (self->state == SHOP_ACCESSORIES)
                    goods = GetGoods(GOODS, ARTICLE_ACCESSORY, (*list)[GetScroll(self) * ROW_ITEMS + item].id);
                if (goods)
                    ShowDigits(self->digits, goods->digits);
                else
                    ShowDigits(self->digits, 0);
                SetPointColor(self);
            }
        }
        if (self->model && TaskDone(0)) {
            Bounds bounds;
            ModelBounds(self->model, &bounds);
            self->modelCenter = bounds.center;
            if (self->state == SHOP_HEADS) {
                Rig *rig = self->model->rig;
                int node = rig->skeleton ? FindNode(rig->skeleton, "Bip01Head9for_hat") : -1;
                if (node >= 0)
                    RigSetNode(rig, -1, node, 1, 0);
                node = rig->skeleton ? FindNode(rig->skeleton, "Bip01Head9for_org") : -1;
                if (node >= 0)
                    RigSetNode(rig, -1, node, 0, 0);
            }
        }

        Matrix44 turn;
        Matrix44 place;
        Matrix44 scale;
        if (self->state == SHOP_HEADS) {
            place = UNIT_MATRIX;
            SetPlace(place, -self->modelCenter.x, -self->modelCenter.y, -self->modelCenter.z);
            turn = UNIT_MATRIX;
            scale = UNIT_MATRIX;
            scale.r0.x = 0.6 / self->modelCenter.w;
            scale.r1.y = 0.6 / self->modelCenter.w;
            scale.r2.z = 0.6 / self->modelCenter.w;
            MatrixMultiply(&place, &scale, &place);
            RotateY(&turn, &UNIT_MATRIX, DEGREE * self->angle);
            MatrixMultiply(&place, &turn, &place);
            place.r3.x -= 1.15f;
            place.r3.y -= 0.1f;
            turn = place;
            if (self->model) {
                ModelSetPlace(self->model, &turn);
                ModelSetPlace(self->hairModel, &turn);
            }
            if (self->timedOut)
                self->angle += 1.6f;
            GoodsRow *goods = GetGoods(GOODS, ARTICLE_HEAD, self->heads[GetScroll(self) * ROW_ITEMS + item].id);
            if (goods) {
                if (!(goods->hair & 1))
                    self->hideHair = 1;
                else
                    self->hideHair = 0;
            }
        } else if (self->state == SHOP_BODIES) {
            if (self->model) {
                place = UNIT_MATRIX;
                SetPlace(place, -self->modelCenter.x, -self->modelCenter.y, -self->modelCenter.z);
                turn = UNIT_MATRIX;
                scale = UNIT_MATRIX;
                if (self->modelCenter.w > 0.8f) {
                    scale.r0.x = 0.64 / self->modelCenter.w;
                    scale.r1.y = 0.64 / self->modelCenter.w;
                    scale.r2.z = 0.64 / self->modelCenter.w;
                }
                MatrixMultiply(&place, &scale, &place);
                RotateY(&turn, &UNIT_MATRIX, DEGREE * self->angle);
                MatrixMultiply(&place, &turn, &place);
                place.r3.x -= 1.15f;
                place.r3.y -= 0.1f;
                ModelSetPlace(self->model, &place);
            }
            if (self->timedOut)
                self->angle += 1.6f;
        } else if (self->state == SHOP_ACCESSORIES) {
            if (self->model) {
                place = UNIT_MATRIX;
                SetPlace(place, -self->modelCenter.x, -self->modelCenter.y, -self->modelCenter.z);
                turn = UNIT_MATRIX;
                scale = UNIT_MATRIX;
                scale.r0.x = 0.5 / self->modelCenter.w;
                scale.r1.y = 0.5 / self->modelCenter.w;
                scale.r2.z = 0.5 / self->modelCenter.w;
                MatrixMultiply(&place, &scale, &place);
                const GoodsRow *goods = GetGoods(GOODS, ARTICLE_ACCESSORY,
                                                 self->accessories[GetScroll(self) * ROW_ITEMS + item].id);
                Matrix44 turnX;
                Matrix44 turnY;
                Matrix44 turnZ;
                Matrix44 turnAll;
                turnX = turnY = turnZ = turnAll = UNIT_MATRIX;
                if (goods) {
                    RotateX(&turnX, &UNIT_MATRIX, DEGREE * goods->turnX);
                    RotateY(&turnY, &UNIT_MATRIX, DEGREE * goods->turnY);
                    RotateZ(&turnZ, &UNIT_MATRIX, DEGREE * goods->turnZ);
                }
                RotateY(&turn, &UNIT_MATRIX, DEGREE * self->angle);
                MatrixMultiply(&turnAll, &turnX, &UNIT_MATRIX);
                MatrixMultiply(&turnAll, &turnAll, &turnY);
                MatrixMultiply(&turnAll, &turnAll, &turnZ);
                MatrixMultiply(&turn, &turn, &turnAll);
                MatrixMultiply(&place, &turn, &place);
                place.r3.x -= 1.12f;
                place.r3.y -= 0.1f;
                ModelSetPlace(self->model, &place);
            }
            if (self->timedOut)
                self->angle += 1.6f;
        }

        ShopPane *text = FindSprite(self->rightPane, TEXT_ITEMNAME)->pane;
        if (self->state == SHOP_HEADS)
            SetText(text, GetText(TEXT_HEADS, 0, self->heads[GetScroll(self) * ROW_ITEMS + item].id), 1);
        else if (self->state == SHOP_BODIES)
            SetText(text, GetText(TEXT_BODIES, 0, self->bodies[GetScroll(self) * ROW_ITEMS + item].id), 1);
        else if (self->state == SHOP_ACCESSORIES)
            SetText(text, GetText(TEXT_ACCESSORIES, 0, self->accessories[GetScroll(self) * ROW_ITEMS + item].id), 1);
        text->SetColor(COLOR_BLACK);
        self->shownItem = item;

        if (self->decide && !(*list)[GetScroll(self) * ROW_ITEMS + item].sold && !self->locked) {
            if ((*list)[GetScroll(self) * ROW_ITEMS + item].price <= self->points - self->cartPrice
                || (*list)[GetScroll(self) * ROW_ITEMS + item].inCart == 1) {
                char question[512];
                if (self->state == SHOP_HEADS) {
                    sprintf(question, GetText(TEXT_SHOP, TEXT_BUY, 3),
                            GetText(TEXT_HEADS, 0, self->heads[GetScroll(self) * ROW_ITEMS + item].id));
                } else if (self->state == SHOP_BODIES) {
                    sprintf(question, GetText(TEXT_SHOP, TEXT_BUY, 3),
                            GetText(TEXT_BODIES, 0, self->bodies[GetScroll(self) * ROW_ITEMS + item].id));
                } else if (self->state == SHOP_ACCESSORIES) {
                    sprintf(question, GetText(TEXT_SHOP, TEXT_BUY, 3),
                            GetText(TEXT_ACCESSORIES, 0, self->accessories[GetScroll(self) * ROW_ITEMS + item].id));
                }
                OpenDialog(DIALOG, 1, question, 0, 0);
                MoveDialog(DIALOG, 118.0f, 150.0f);
                SizeDialog(DIALOG, 0.9f, 0.9f);
                SetCursorPos(DIALOG->cursors.data[0], 0, 0);
                self->hand->SetHidden(1);
                self->locked = 1;
                HideMarks(self);
                cart.clear();
                PushBack(cart, &(*list)[GetScroll(self) * ROW_ITEMS + item], Tag());
                (*list)[GetScroll(self) * ROW_ITEMS + item].inCart = 1;
                self->cartPrice = (*list)[GetScroll(self) * ROW_ITEMS + item].price;
                self->nextCursor = item + FIRST_ITEM;
                PlaySound(SOUNDS, SOUND_DECIDE);
                SetOldScroll(self, GetScroll(self));
                for (int i = 0; i < SHOWN_ITEMS; i++) {
                    unsigned other = i + GetScroll(self) * ROW_ITEMS;
                    if (other < list->count) {
                        if ((*list)[other].price > self->points && !(*list)[other].inCart)
                            HideSprite(self->marks[MARK_DEAR][i].select, 0);
                        else
                            HideSprite(self->marks[MARK_DEAR][i].select, 1);
                    }
                }
            } else {
                PlaySound(SOUNDS, SOUND_REFUSE);
                ShopStage *help = HelpLine(SCENE);
                Help(help, HELP_TOO_DEAR, 0);
                if (AllBought(SAVE))
                    Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
            }
        } else if (self->decide && (*list)[GetScroll(self) * ROW_ITEMS + item].sold == 1) {
            PlaySound(SOUNDS, SOUND_REFUSE);
            ShopStage *help = HelpLine(SCENE);
            Help(help, HELP_SOLD, 0);
            if (AllBought(SAVE))
                Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
        }
        if (self->modelChanged && TaskDone(0) && !self->modelLoaded) {
            if (self->state == SHOP_HEADS)
                TaskStart(LoadHeadTask, self);
            if (self->state == SHOP_BODIES)
                TaskStart(LoadBodyTask, self);
            else if (self->state == SHOP_ACCESSORIES)
                TaskStart(LoadAccessoryTask, self);
            self->modelChanged = 0;
        } else if (self->modelLoaded) {
            self->modelChanged = 0;
            if (self->modelWait > 0)
                self->modelLoaded = 0;
            self->modelWait++;
        }
    }
    if (self->messageWaits)
        ChangeState(self, SHOP_MESSAGE);
    self->scrolled = 0;
}
