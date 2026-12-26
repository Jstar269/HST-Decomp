/* HSTMATCH module=hstp_trans_main.prx start=0x002819a8 end=0x00284380 symbol=FUN_002819a8 lang=c++ data=0x003a7060 */
/* Reconstruction by an AI agent: port of shop_rackets_update_002708ac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the shop's racket page: scrolls the list, moves the cursor, shows the chosen racket with its gauges and
   price, and asks whether it is to be bought. Matching idiom: the row loops read an article through operator[] up to
   its sort and through data after it (one form for both reuses the offset, which retail computes twice). */
#define HST_SHARING_MAIN
#include "hst/shop_page.h"

#pragma inline_depth(8)

/* Hides the arrows, the boxes and the gauges of a racket. */
static inline void HideGauges(ShopRoom *self)
{
    HideSprite(FindSprite(self->gauge, "s_arrow0"), 1);
    HideSprite(FindSprite(self->gauge, "s_arrow1"), 1);
    HideSprite(FindSprite(self->gauge, "s_arrow2"), 1);
    HideSprite(FindSprite(self->gauge, "s_arrow3"), 1);
    HideSprite(FindSprite(self->gauge, "s_boxstext0"), 1);
    HideSprite(FindSprite(self->gauge, "s_boxstext1"), 1);
    HideSprite(FindSprite(self->gauge, "s_boxs0"), 1);
    HideSprite(FindSprite(self->gauge, "s_boxs1"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao00"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao01"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao02"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao03"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao04"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao05"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao06"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao07"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao08"), 1);
    HideSprite(FindSprite(self->gauge, "s_gaugeao09"), 1);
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
        Help(help, HELP_RACKETS, 0);
}

/* Puts the racket in front of the camera, turned by the current angle. */
static inline void PlaceModel(ShopRoom *self)
{
    Matrix44 move = UNIT_MATRIX;
    Matrix44 place;
    SetPlace(move, -self->modelCenter.x, -self->modelCenter.y, -self->modelCenter.z);
    RotateY(&place, &UNIT_MATRIX, -0.4224046f);
    RotateX(&place, &place, 1.5707964f);
    MatrixMultiply(&place, &place, &move);
    move = UNIT_MATRIX;
    RotateY(&move, &UNIT_MATRIX, DEGREE * (180.0f + self->angle));
    MatrixMultiply(&place, &move, &place);
    place.r3.x -= 0.75f;
    place.r3.z -= 0.9f;
    place.r3.y += 0.1f;
    ModelSetPlace(self->model, &place);
}

extern "C" void FUN_002819a8(ShopRoom *self)
{
    ShopCart &cart = self->cart;
    for (int i = 0; i < 4; i++) {
        char name[64];
        sprintf(name, "s_namebox%d0", i);
        RankSprite(GetSprite(self, SHADOWBOXBG, name), 4);
    }
    RankSprite(GetSprite(self, SHADOWBOXBG, "s_namebox30"), 5);

    if (self->scrolling == SCROLL_DOWN) {
        if (self->scrollFrame == 0) {
            ResetLeftPane(self);
            self->gaugeShown = 0;
            for (int i = 0; i < ENTRY_MARKS; i++) {
                char name[32];
                unsigned item = i + GetScroll(self) * ROW_ITEMS;
                if (item < self->rackets.count) {
                    if (!self->rackets[item].sold) {
                        if (self->rackets[item].isNew) {
                            sprintf(name, "s_new%d", i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                        if (self->rackets[item].hasPoints) {
                            sprintf(name, "s_toku%d", i);
                            Sprite *mark = FindSprite(self->leftPane, name);
                            int frame = self->rackets[item].id % 10;
                            SetFrame(FindSprite(self->leftPane, name), frame);
                            HideSprite(mark, 0);
                        }
                    }
                    if (self->rackets[item].kind == ARTICLE_RACKET)
                        sprintf(name, "s_racket1%d", i);
                    HideSprite(FindSprite(self->leftPane, name), 0);
                    int frame = self->rackets.data[item].id / 10;
                    SetFrame(FindSprite(self->leftPane, name), frame);
                    RankSprite(FindSprite(self->leftPane, name), 5);
                    if (self->rackets.data[item].sold)
                        HideSprite(self->marks[MARK_SOLD][i].select, 0);
                    else if (self->rackets.data[item].price > self->points && !self->rackets.data[item].inCart)
                        HideSprite(self->marks[MARK_DEAR][i].select, 0);
                } else {
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                }
                HideSprite(self->marks[MARK_BOX][i].select, 0);
                ColorSprite(self->marks[MARK_BOX][i].select, COLOR_BOX);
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
                if (item < self->rackets.count) {
                    if (!self->rackets[item].sold) {
                        if (self->rackets[item].isNew) {
                            sprintf(name, "s_new%d", i);
                            HideSprite(FindSprite(self->leftPane, name), 0);
                        }
                        if (self->rackets[item].hasPoints) {
                            sprintf(name, "s_toku%d", i);
                            Sprite *mark = FindSprite(self->leftPane, name);
                            int frame = self->rackets[item].id % 10;
                            SetFrame(FindSprite(self->leftPane, name), frame);
                            HideSprite(mark, 0);
                        }
                    }
                    if (self->rackets[item].kind == ARTICLE_RACKET)
                        sprintf(name, "s_racket1%d", i);
                    HideSprite(FindSprite(self->leftPane, name), 0);
                    int frame = self->rackets.data[item].id / 10;
                    SetFrame(FindSprite(self->leftPane, name), frame);
                    RankSprite(FindSprite(self->leftPane, name), 5);
                    if (self->rackets.data[item].sold)
                        HideSprite(self->marks[MARK_SOLD][i].select, 0);
                    else if (self->rackets.data[item].price > self->points && !self->rackets.data[item].inCart)
                        HideSprite(self->marks[MARK_DEAR][i].select, 0);
                } else {
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                }
                HideSprite(self->marks[MARK_BOX][i].select, 0);
                ColorSprite(self->marks[MARK_BOX][i].select, COLOR_BOX);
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
        HideSprite(FindSprite(top, "s_head0"), 1);
        HideSprite(FindSprite(top, "s_body0"), 1);
        HideSprite(FindSprite(top, "s_acc0"), 1);
        HideSprite(FindSprite(top, "s_other0"), 0);
        self->boxBack->SetColor(COLOR_NORMAL);
        self->shownCount = 0;
        if (self->cursorFrames > 0)
            SetScroll(self, GetOldScroll(self));
        if (self->rackets.count == 0) {
            SetRows(self->scroll, 1, SHOWN_ROWS);
        } else {
            SetRows(self->scroll, (self->rackets.count - 1) / ROW_ITEMS + 1, SHOWN_ROWS);
        }
        self->scroll->scrollPos = (float)GetScroll(self);
        self->racket->SetHidden(0);
        ColorSprite(GetSprite(self, "bg", "s_pointbg0"), COLOR_NORMAL);
        for (int i = 0; i < SHOWN_ITEMS; i++) {
            char name[32];
            unsigned item = i + GetScroll(self) * ROW_ITEMS;
            if (item < self->rackets.count) {
                if (!self->rackets[item].sold) {
                    if (self->rackets[item].isNew) {
                        sprintf(name, "s_new%d", i);
                        HideSprite(FindSprite(self->leftPane, name), 0);
                    }
                    if (self->rackets[item].hasPoints) {
                        sprintf(name, "s_toku%d", i);
                        Sprite *mark = FindSprite(self->leftPane, name);
                        int frame = self->rackets[item].id % 10;
                        SetFrame(FindSprite(self->leftPane, name), frame);
                        HideSprite(mark, 0);
                    }
                    self->rackets[item].seen = 1;
                }
                sprintf(name, "s_racket1%d", i);
                HideSprite(FindSprite(self->leftPane, name), 0);
                int frame = self->rackets.data[item].id / 10;
                SetFrame(FindSprite(self->leftPane, name), frame);
                RankSprite(FindSprite(self->leftPane, name), 5);
                if (self->rackets.data[item].sold)
                    HideSprite(self->marks[MARK_SOLD][i].select, 0);
                else if (self->rackets.data[item].price > self->points && !self->rackets.data[item].inCart)
                    HideSprite(self->marks[MARK_DEAR][i].select, 0);
                self->shownCount++;
            } else {
                HideSprite(self->marks[MARK_DEAR][i].select, 0);
            }
            HideSprite(self->marks[MARK_BOX][i].select, 0);
            ColorSprite(self->marks[MARK_BOX][i].select, COLOR_BOX);
        }
        if (self->rackets.count == 0) {
            SetCursorCount(self->hand, 0, 3);
            if (self->byButton) {
                PlaceHand(self, 3);
                ShowKeys(self);
                self->byButton = 0;
            }
        } else {
            unsigned char onTabs = IsOnTabs(self);
            SetCursorCount(self->hand, 0, self->shownCount + 3);
            if (self->byButton) {
                if (onTabs) {
                    PlaceHand(self, 3);
                    ShowKeys(self);
                } else {
                    MoveCursor(self, GetCursor(self));
                }
                self->byButton = 0;
            } else if (self->scrolled) {
                MoveCursor(self, GetOldCursor(self));
            }
        }
        self->gauge->SetHidden(0);
    }

    if (self->pressUp) {
        int pos = self->hand->pos;
        if (pos >= FIRST_ITEM && pos < FIRST_ITEM + ROW_ITEMS && GetScroll(self) == 0 && !self->locked) {
            PlaceHand(self, 3);
            ClearPad(self);
            self->shownItem = -1;
            ShowKeys(self);
            PlaySound(SOUNDS, SOUND_BACK);
        }
    }
    if (self->right && !self->locked) {
        int pos = self->hand->pos;
        if (pos < FIRST_ITEM && self->cursorFrames <= 0) {
            if (self->pressRight) {
                ChangeState(self, SHOP_HEADS);
                LeavePage(self);
                self->byButton = 1;
                PlaySound(SOUNDS, SOUND_PAGE);
                return;
            }
        } else if (pos == FIRST_ITEM + SHOWN_ITEMS - 1) {
            SetOldCursor(self, SHOWN_ITEMS);
            if (pos / ROW_ITEMS == (self->shownCount + 3) / ROW_ITEMS) {
                unsigned last = (self->rackets.count - 1) / ROW_ITEMS;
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
            ChangeState(self, SHOP_ACCESSORIES);
            self->byButton = 1;
            LeavePage(self);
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
            unsigned last = (self->rackets.count - 1) / ROW_ITEMS;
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
        HideGauges(self);
        SetText(FindSprite(self->rightPane, "s_itemname0")->pane, NO_NAME, 0);
        ShowBuyKey(self, 0);
        ShowPrice(self, 0, 0);
        ShowDigits(self->digits, 0);
        ShowPageHelp(self);
        return;
    }
    ShowBuyKey(self, 1);
    if (self->rackets.count == 0) {
        self->hand->SetHidden(1);
        ShowPrice(self, 0, 0);
        ShowDigits(self->digits, 0);
        self->gauge->SetColor(COLOR_GREY);
        HideGauges(self);
        ShopPane *text = FindSprite(self->rightPane, "s_itemname0")->pane;
        SetText(text, NO_NAME, 0);
        text->SetColor(COLOR_BLACK);
        ShowPageHelp(self);
        if (PAD->byte8b.st3 == 0)
            PlaySound(SOUNDS, SOUND_REFUSE);
    } else {
        ShowPrice(self, self->rackets[GetScroll(self) * ROW_ITEMS + item].price, 1);
        ShowDigits(self->digits, 0);
        self->gaugeShown = 1;
        ShowGauges(self, &self->rackets[GetScroll(self) * ROW_ITEMS + item]);
        SelectMark(self, item);
        if (item != self->shownItem || self->scrolled) {
            self->modelChanged = 1;
            ShopStage *help = HelpLine(SCENE);
            Help(help, HELP_RACKETS, 0);
            if (AllBought(SAVE))
                Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
            PlaceLady(-0.12f, -0.82f, 4.1f);
            StartWait(self);
            if (self->rackets[GetScroll(self) * ROW_ITEMS + item].sold) {
                self->itemRacket->SetHidden(0);
                Help(HelpLine(SCENE), HELP_SOLD, 0);
            } else {
                if (self->rackets[GetScroll(self) * ROW_ITEMS + item].price > self->points)
                    Help(HelpLine(SCENE), HELP_TOO_DEAR, 0);
                self->itemRacket->SetHidden(1);
            }
            if (self->rackets[GetScroll(self) * ROW_ITEMS + item].inCart)
                ShowBuyKey(self, 0);
            else
                ShowBuyKey(self, 1);
        }
        if (self->model && TaskDone(0)) {
            Bounds bounds;
            ModelBounds(self->model, &bounds);
            self->modelCenter = bounds.center;
            self->modelCenter.w = 1.0f;
            Rig *rig = self->model->rig;
            int node = rig->skeleton ? FindNode(rig->skeleton, "Bip01RHand9racket00_game") : -1;
            if (node >= 0)
                RigSetNode(rig, -1, node, 0, 0);
        }
        if (self->timedOut) {
            if (self->model)
                PlaceModel(self);
            self->angle += 1.6f;
        } else if (self->model) {
            PlaceModel(self);
        }
        ShopPane *text = FindSprite(self->rightPane, "s_itemname0")->pane;
        SetText(text, GetText(TEXT_RACKETS, 0, self->rackets[GetScroll(self) * ROW_ITEMS + item].id), 1);
        text->SetColor(COLOR_BLACK);
        self->shownItem = item;

        if (self->decide && !self->rackets[GetScroll(self) * ROW_ITEMS + item].sold && !self->locked) {
            if (self->rackets[GetScroll(self) * ROW_ITEMS + item].price <= self->points - self->cartPrice
                || self->rackets[GetScroll(self) * ROW_ITEMS + item].inCart == 1) {
                char question[512];
                int index = GetScroll(self) * ROW_ITEMS + item;
                const char *format = GetText(TEXT_SHOP, TEXT_BUY, 3);
                sprintf(question, format, GetText(TEXT_RACKETS, 0, self->rackets[index].id));
                OpenDialog(DIALOG, 1, question, 0, 0);
                MoveDialog(DIALOG, 118.0f, 150.0f);
                SizeDialog(DIALOG, 0.9f, 0.9f);
                SetCursorPos(DIALOG->cursors.data[0], 0, 0);
                self->hand->SetHidden(1);
                self->locked = 1;
                HideMarks(self);
                cart.clear();
                PushBack(cart, &self->rackets[GetScroll(self) * ROW_ITEMS + item], Tag());
                self->rackets[GetScroll(self) * ROW_ITEMS + item].inCart = 1;
                self->cartPrice = self->rackets[GetScroll(self) * ROW_ITEMS + item].price;
                self->nextCursor = item + FIRST_ITEM;
                SetOldScroll(self, GetScroll(self));
                PlaySound(SOUNDS, SOUND_DECIDE);
                for (int i = 0; i < SHOWN_ITEMS; i++) {
                    unsigned other = i + GetScroll(self) * ROW_ITEMS;
                    if (other < self->rackets.count) {
                        if (self->rackets[other].price > self->points && !self->rackets[other].inCart)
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
        } else if (self->decide && self->rackets[GetOldScroll(self) * ROW_ITEMS + item].sold == 1) {
            PlaySound(SOUNDS, SOUND_REFUSE);
            ShopStage *help = HelpLine(SCENE);
            Help(help, HELP_SOLD, 0);
            if (AllBought(SAVE))
                Help(help, HELP_RACKETS, HELP_ALL_BOUGHT);
        }
        if (self->modelChanged && TaskDone(0) && !self->modelLoaded) {
            TaskStart(LoadModelTask, self);
            self->modelChanged = 0;
        } else if (self->modelLoaded) {
            self->modelChanged = 0;
            if (self->modelWait > 0)
                self->modelLoaded = 0;
            self->modelWait++;
        }
    }
    if (NOTICE_WAITS)
        ChangeState(self, SHOP_PRESENT);
    self->scrolled = 0;
}
