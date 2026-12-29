/* HSTMATCH module=hstp_trans_main.prx start=0x0017da40 end=0x0017f75c symbol=FUN_0017da40 lang=c++ rodata=0x002d2388 */
/* Reconstruction by an AI agent: port of character_menu_update_00171714.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): FindPos takes the menu and the list; exact match verified; MATCH-PENDING matching idiom: FindPos (hst/character_menu_parts.h) reads the size of a row through self->shown and the row through `list`, which is the same list, so that the list is loaded twice; names and types await human review. */
/* One frame of the character select menu: takes over the next state, then runs it. A state waits for a fade, a page that
   turns, a question or the other player, and chooses what follows. */
#define HST_SHARING_MAIN
/* Asserts of the debug build; the texts are the ones it carries. */
extern "C" {
void FUN_00177f38(const char *format, ...);
extern const char DAT_00387a88[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00387ac4[]; /* "chr_manager.cpp" */
extern const char DAT_00387c04[]; /* "m_pGearIdxList" */
extern const char DAT_002d0090[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002d0050[]; /* "sprite.h" */
extern const char DAT_002d005c[]; /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
}
#define FORMAT_MANAGER_FILE DAT_00387a88
#define FORMAT_SPRITE_FILE DAT_002d0090
#define MANAGER_FILE DAT_00387ac4
#define SPRITE_FILE DAT_002d0050
#define SLOTS_TEXT DAT_00387c04
#define SPRITE_INDEX_TEXT DAT_002d005c
#define ASSERT(cond, text, file, line)                                         \
    if (!(cond)) {                                                             \
        FUN_00177f38(FORMAT_##file, text, file, line);                         \
        for (;;)                                                               \
            ;                                                                  \
    }
#include "hst/character_menu_parts.h"

#pragma inline_depth(8)

static inline void FadeInScreen(Renderer *renderer, int frames)
{
    FadeIn(65535.0f, -1.0f, renderer, FadeColor(), FadeColor(), frames, 0, 0);
}

/* Fades the picture in, and the film behind the menu with it. */
static inline void FadeInMenu()
{
    FadeInScreen(RENDERER, 20);
    if (MOVIE && MovieIsPlaying(MOVIE))
        MovieFadeIn(65535.0f, MOVIE);
}

extern "C" void FUN_0017da40(CharacterMenu *self)
{
    if (self->nextState) {
        self->state = self->nextState;
        self->nextState = 0;
        self->repeat[0] = 0;
        self->repeat[1] = 0;
        self->repeat[4] = 0;
        self->repeat[5] = 0;
    }
    switch (self->state) {
    case STATE_OPEN:
        self->wait = 0;
        self->nextState = STATE_1;
        switch (SCENE) {
        case SCENE_55:
        case SCENE_56:
            self->kind = 1;
            break;
        }
        break;
    case STATE_1:
        MenuClear(self);
        FadeInMenu();
        self->nextState = STATE_FADE_IN;
        OpenList(self, 1);
        ShowList(self);
        ViewHidePage(self->view, 0);
        self->phase = 1;
        CardUpdate(self->card, self->cardData);
        ShowItem(self);
        if (MusicIsOwn())
            PlayMusic(SOUNDS, 10);
        if (!self->teamPlay && self->fixedPair)
            ViewHideCursor(self->view, 1);
        break;
    case STATE_WAIT_NET:
        if (ROOM_MENU != 0 && NET_GAME != 0) {
            Partner *partner = PartnerState();
            if (partner->valid) {
                if (++self->wait > 30) {
                    self->wait = 0;
                    self->phase = 2;
                    self->nextState = STATE_SELECT;
                    switch (SCENE) {
                    case SCENE_55:
                    case SCENE_56:
                        switch (partner->kind) {
                        default:
                            self->kind = 1;
                            break;
                        case 0:
                            self->kind = 0;
                            break;
                        case 2:
                            self->kind = 2;
                            break;
                        }
                        break;
                    }
                    OpenList(self, 0);
                    int id = self->GetShown();
                    MenuList *list = self->shown;
                    MenuPos pos = FindPos(self, list, id);
                    if (pos.idx != POS_NONE && pos.grp != POS_NONE)
                        list->pos = pos;
                    ShowList(self);
                    ShowItem(self);
                    ViewHideCursor(self->view, 0);
                }
            }
        }
        break;
    case STATE_NOTICE:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            self->nextState = STATE_SELECT;
        }
        break;
    case STATE_7:
        if (++self->delay > 40)
            MenuEnter(self);
        break;
    case STATE_6:
        if (++self->delay > 30) {
            self->delay = 0;
            self->nextState = STATE_7;
        }
        break;
    case STATE_TURN_LIST:
        if (self->view->turned) {
            ShowList(self);
            ViewHidePage(self->view, 1);
            self->nextState = STATE_LIST_TURNED;
        }
        break;
    case STATE_LIST_TURNED:
        if (self->view->turned) {
            self->nextState = STATE_SELECT;
            if (self->GetShown() == CHARACTER_RANDOM)
                MenuShowRandom(self);
        }
        break;
    case STATE_TURN_ITEMS:
        if (self->view->turned) {
            CloseList(self, 1);
            ViewHidePage(self->view, 1);
            self->nextState = STATE_ITEMS_TURNED;
        }
        break;
    case STATE_ITEMS_TURNED:
        if (self->view->turned)
            self->nextState = STATE_ITEMS_READY;
        break;
    case STATE_OPEN_OUTFIT:
        PadPressed(&self->repeat[0], PAD_LEFT, PAD_SHOULDERS);
        PadPressed(&self->repeat[1], PAD_RIGHT, PAD_SHOULDERS);
        PadPressed(&self->repeat[2], PAD_UP, PAD_SHOULDERS);
        PadPressed(&self->repeat[3], PAD_DOWN, PAD_SHOULDERS);
        if (self->view->panel->ready)
            self->nextState = STATE_OUTFIT_READY;
        break;
    case STATE_LOAD_PREVIEW:
        if (self->preview->loadedParts >= 3) {
            self->nextState = STATE_PREVIEW_LOADED;
            int id = self->GetShown();
            int costume = self->GetCostume(self->GetShown());
            PreviewLoad(self->preview, id, costume);
        }
        break;
    case STATE_PREVIEW_LOADED:
        PreviewStart(self->preview);
        self->nextState = STATE_SAVING;
        if (!self->keepOutfit && self->changed) {
            if (self->keepAbility) {
                for (int i = 0; i < CHARACTERS; i++) {
                    MenuAbility *ability = self->GetAbility(i);
                    ability->unk02 = self->stamina[i];
                }
            }
            MenuStoreBonus(self);
            SaveRequest(SAVE_MENU, 3);
        }
        ViewHideKeys(self->view, 1);
        break;
    case STATE_ASK_DONE:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0) {
                MenuStoreOutfit(self, 0);
                FadeMenu(self);
                FadeMenuMusic();
            } else {
                self->nextState = STATE_OUTFIT;
                ViewHideKeys(self->view, 0);
            }
        }
        break;
    case STATE_ASK_STORE:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0) {
                self->nextState = STATE_LOAD_PREVIEW;
                MenuStoreOutfit(self, 1);
            } else {
                self->nextState = STATE_OUTFIT_READY;
                ViewHideKeys(self->view, 0);
            }
        }
        break;
    case STATE_ASK_RESET:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0) {
                self->nextState = STATE_OUTFIT_READY;
                MenuResetModes(self);
                UpdateBonus(self);
                ViewHideKeys(self->view, 0);
                ViewShowBonus(self->view, self->GetShown());
            } else {
                self->nextState = STATE_OUTFIT_READY;
                ViewHideKeys(self->view, 0);
            }
        }
        break;
    case STATE_SAVING: {
        bool done = false;
        if (self->keepOutfit) {
            done = true;
        } else if (SaveIsIdle(SAVE_MENU)) {
            if (self->keepAbility) {
                switch (self->saveResult) {
                case 1:
                    self->failedState = 0;
                    break;
                case 2:
                    self->failedState = 14;
                    break;
                case 3:
                    self->failedState = 29;
                    break;
                }
                for (int i = 0; i < CHARACTERS; i++)
                    self->GetAbility(i)->unk02 = 0;
            }
            done = true;
        }
        if (done) {
            FadeMenu(self);
            PreviewHide(self->preview, 1);
            FadeMenuMusic();
        }
        break;
    }
    case STATE_ROOM_WAIT:
        if (DialogCancelled(DIALOG)) {
            RoomCancel(ROOM_MENU->room);
            DialogHide(DIALOG, 1);
            self->nextState = STATE_SELECT;
            ViewHideCursor(self->view, 0);
            MenuShowRandom(self);
        } else if (ROOM_MENU->room->request == 1) {
            PlaySound(SOUNDS, 3);
            self->nextState = STATE_ROOM_ASK;
            DialogSelect(DIALOG, 1, GetText(TEXT_BANK_DIALOG, 5, 3), 2);
            CursorSelect(DIALOG->buttons[0], 0, 0);
            if (HostName())
                StringCopy(self->hostName, HostName());
        }
        break;
    case STATE_ROOM_ASK:
        if (HostIsGone()) {
            ShowHostGone(self);
        } else {
            AdhocRoom *room = ROOM_MENU->room;
            if (DialogDone(DIALOG)) {
                DialogHide(DIALOG, 1);
                if (DialogAnswer(DIALOG) == 0) {
                    if (!RoomAnswer(room, 1)) {
                        ShowHostGone(self);
                    } else {
                        self->leaving = 1;
                        GoOn(self);
                    }
                } else {
                    RoomAnswer(room, 0);
                    self->nextState = STATE_SELECT;
                    ViewHideCursor(self->view, 0);
                }
            }
        }
        break;
    case STATE_ROOM_LEFT:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            NetRestart();
            self->nextState = STATE_SELECT;
            ViewHideCursor(self->view, 0);
            MenuShowRandom(self);
        }
        break;
    case STATE_READY_WAIT:
        if (PartnerReady(2))
            GoOn(self);
        break;
    case STATE_ASK_LEAVE:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0) {
                self->nextState = STATE_LEAVE_WAIT;
                self->leaveFrames = 0;
                if (NET_GAME)
                    NetLeave(NET_GAME);
            } else {
                self->nextState = self->askedState;
                ViewHideCursor(self->view, 0);
            }
        }
        break;
    case STATE_LEAVE_WAIT:
        if (++self->leaveFrames > 60) {
            self->nextState = STATE_FADE_LEAVE;
            FadeMusic(1);
            PadEnable(1);
            DialogHide(DIALOG, 1);
            NextSceneStart(STATE_FADE_LEAVE);
        }
        break;
    case STATE_PARTNER_WAIT:
        if (PartnerIsReady(self)) {
            GoOn(self);
        } else if (++self->partnerFrames < 40) {
            self->nextState = STATE_PARTNER_CANCEL;
            self->partnerFrames = 0;
            DialogAsk(DIALOG, 3, GetText(TEXT_BANK_DIALOG, 16, 9), 0, 0);
        }
        break;
    case STATE_PARTNER_CANCEL:
        if (PartnerIsReady(self)) {
            GoOn(self);
        } else if (DialogCancelled(DIALOG)) {
            DialogHide(DIALOG, 1);
            self->nextState = STATE_CHOSEN;
            ViewHideCursor(self->view, 0);
            ViewSelect(self->view, self->GetShown(), 0);
            PreviewHide(self->preview, 1);
        }
        break;
    case STATE_ASK_QUIT:
        if (DialogDone(DIALOG)) {
            DialogHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0) {
                MenuLeaveRoom(self);
            } else {
                self->nextState = STATE_SELECT;
                ViewHideCursor(self->view, 0);
            }
        }
        break;
    case STATE_FADE_IN:
        if (FadeIsDone()) {
            if (self->fixedPair) {
                self->nextState = STATE_WAIT_NET;
                self->wait = 0;
            } else if (self->showNotice) {
                self->phase = 2;
                self->nextState = STATE_NOTICE;
                DialogShow(DIALOG, 0, GetText(TEXT_BANK_DIALOG, 4, 1), 0, 0);
            } else {
                self->phase = 2;
                self->nextState = STATE_SELECT;
            }
        }
        break;
    case STATE_FADE_DONE:
        if (FadeIsDone()) {
            self->nextState = STATE_END;
            self->phase = 1;
            self->result = 2;
            ResultStore(2);
        }
        break;
    case STATE_FADE_NEXT:
        if (HostIsGone()) {
            StopFade(RENDERER);
            ShowHostGone(self);
        } else if (FadeIsDone()) {
            self->nextState = STATE_END;
            self->phase = 1;
            self->result = 1;
            ResultStore(1);
        }
        break;
    case STATE_FADE_LEAVE:
        if (FadeIsDone()) {
            self->nextState = STATE_END;
            self->phase = 1;
            if (NET_GAME) {
                if (NET_GAME->isHost)
                    self->result = 3;
                else
                    self->result = 4;
            } else {
                self->result = 3;
            }
            ResultStore(self->result);
        }
        break;
    case STATE_ITEMS_OPEN:
        if (++self->frame == 1) {
            self->tab = 0;
            PadEnable(0);
            OutfitOpen(self);
            int columns = OutfitColumns(self, self->tab);
            int rows = OutfitRows(self, self->tab);
            ViewClear(self->view);
            ViewSetCharacter(self->view, self->GetShown());
            ViewOpenItems(self->view, self->tab, self->pages[self->tab].column, self->pages[self->tab].row,
                          self->pages[self->tab].top, self->pages[self->tab].rows, columns, rows, 0);
            CardOpen(self->card, self->cardData);
            ResetPreview(self);
        }
        if (FadeIsDone()) {
            self->nextState = STATE_OUTFIT;
            self->phase = 2;
            self->frame = 0;
            if (SCENE != SCENE_OUTFIT)
                PlayMusic(SOUNDS, 9);
        }
        break;
    case STATE_LIST_OPEN:
        if (++self->frame == 1) {
            switch (self->returnState) {
            case STATE_SELECT:
                ShowList(self);
                break;
            case STATE_ITEMS_READY:
                CloseList(self, 1);
                break;
            case STATE_CHOSEN:
                CloseList(self, 0);
                break;
            }
            CardUpdate(self->card, self->cardData);
            ResetPreview(self);
        }
        if (FadeIsDone()) {
            self->nextState = self->returnState;
            self->phase = 2;
            if (SCENE != SCENE_OUTFIT)
                PlayMusic(SOUNDS, 10);
        }
        break;
    }
}
