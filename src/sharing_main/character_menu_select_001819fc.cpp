/* HSTMATCH module=hstp_trans_main.prx start=0x001819fc end=0x00185728 symbol=FUN_001819fc lang=c++ data=0x00387c4c */
/* Reconstruction by an AI agent: port of character_menu_select_001755b8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* The buttons of the character select menu: the list of characters, the items of the chosen one, the start of the match
   and the pages of the outfit. Each button leads to the next state, which 0x00171714 carries out. */
#define HST_SHARING_MAIN
/* Asserts of the debug build; the texts are the ones it carries. */
extern "C" {
void FUN_00177f38(const char *format, ...);
extern const char DAT_00387a88[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00387ac4[]; /* "chr_manager.cpp" */
extern const char DAT_00387c04[]; /* "m_pGearIdxList" */
extern const char DAT_00387c3c[]; /* "pNpc1" */
extern const char DAT_00387c44[]; /* "pNpc2" */
extern const char DAT_002d0090[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002d0050[]; /* "sprite.h" */
extern const char DAT_002d005c[]; /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
}
#define FORMAT_MANAGER_FILE DAT_00387a88
#define FORMAT_SPRITE_FILE DAT_002d0090
#define MANAGER_FILE DAT_00387ac4
#define SPRITE_FILE DAT_002d0050
#define SLOTS_TEXT DAT_00387c04
#define OWN_TEXT DAT_00387c3c
#define PEER_TEXT DAT_00387c44
#define SPRITE_INDEX_TEXT DAT_002d005c
#define ASSERT(cond, text, file, line)                                         \
    if (!(cond)) {                                                             \
        FUN_00177f38(FORMAT_##file, text, file, line);                         \
        for (;;)                                                               \
            ;                                                                  \
    }
#include "hst/character_menu_parts.h"
#include "hst/pad_state.h"

#pragma inline_depth(8)

#define PAD DAT_003751d4
#define ROOM_PEER_READY DAT_003eb077
#define PROFILES DAT_003eb048
#define PadRepeat FUN_0001e6b0
#define DebugPrint FUN_00177f38
#define MenuTurnModel FUN_0017c9bc
#define StepInRow FUN_0017ca98
#define StepRow FUN_0017caec
#define StepSlot FUN_0017cba8
#define StepCostume FUN_0017cc80
#define MenuCopyProfile FUN_0017cef0
#define ListSelect FUN_0017fd40
#define SlotsMove FUN_001802a0
#define OutfitTurnTab FUN_00180484
#define OutfitToggle FUN_001806a4
#define OutfitRandom FUN_00180a78
#define OutfitClash FUN_00181384
#define OutfitItem FUN_00185b70
#define OutfitIsSame FUN_001c9a40
#define ViewShowCard FUN_0018f598
#define ViewShowDigits FUN_0018f1bc
#define ViewCloseItems FUN_0018eca0
#define ViewShowItems FUN_001929e8
#define ViewScroll FUN_001934c8
#define ViewTurnSlots FUN_001935f0
#define ViewLayout FUN_00193860
#define PreviewClear FUN_001898e4
#define PreviewSet FUN_001898ec
#define PreviewCostume FUN_00189b64
#define PreviewParts FUN_00189c84
#define PreviewMark FUN_0018a004
#define PreviewIsReady FUN_00188a38
#define MarksGet FUN_00177d4c
#define ProfileRow FUN_00177d88
#define ProfilesGet FUN_0019fb6c
#define ProfileName FUN_0020d294
#define RoomPlayerSet FUN_001c949c
#define RoomSetPeer FUN_00292368
#define RoomPeerReady FUN_0023bc78
#define TableValue FUN_00066a84

/* What the player marked the characters with: one or two. */
struct CharacterMarks {
    char pad0000[0x1025];
    unsigned char mark[CHARACTERS]; /* 0x1025 */
    int Get(int id) const
    {
        if (id >= 0 && id < CHARACTERS)
            return mark[id];
        return 1;
    }
    void Set(int id, int value)
    {
        if (id >= 0 && id < CHARACTERS)
            mark[id] = value;
    }
};

/* The numbers of a profile for one kind of match. */
enum { STAT_FIRST, STAT_AFFINITY, STAT_SHOES, STAT_COUNT };

/* A player as the profile keeps it. */
struct Profile {
    short character;                /* 0x00 */
    short costume;                  /* 0x02 */
    short unk04;
    short unk06;
    short unk08;
    short racket;                   /* 0x0a */
    char pad0c[2];
    unsigned char nameKind;         /* 0x0e */
    char pad0f[0x20 - 0xf];
    unsigned short nameId;          /* 0x20 */
    char pad22[0x68 - 0x22];
    char param[0x78 - 0x68];        /* 0x68 */
    short unk78;
    char pad7a[2];
    unsigned char hand;             /* 0x7c */
    unsigned char stat[3 * STAT_COUNT]; /* 0x7d by the kind of the match */
};

/* The parts of an outfit, each one or POS_NONE. */
struct OutfitParts {
    int unk00;
    int racket;                     /* 0x04 */
    int shoes;                      /* 0x08 */
    int wear;                       /* 0x0c */
    int extra;                      /* 0x10 */
    int unk14;
    OutfitParts(int a, int b, int c, int d, int e, int f) : unk00(a), racket(b), shoes(c), wear(d), extra(e), unk14(f) {}
};

extern "C" {
extern PadState *PAD;
extern unsigned char ROOM_PEER_READY;
extern struct ProfileList PROFILES;
extern const char DAT_00387c4c[];
int PadRepeat(PadState *, unsigned *repeat, unsigned mask, int interval, unsigned delay);
void DebugPrint(const char *, ...);
void MenuTurnModel(CharacterMenu *, int);
int StepInRow(CharacterMenu *, MenuList *, int from, int step, int wrap);
int StepRow(CharacterMenu *, MenuList *, int from, int step, int wrap);
int StepSlot(CharacterMenu *, int from, int step, int);
int StepCostume(CharacterMenu *, int from, int step, int wrap);
void MenuCopyProfile(CharacterMenu *, int);
void ListSelect(CharacterMenu *, MenuList *, int id);
void SlotsMove(CharacterMenu *, int step, int id, int inList, int inItems);
int OutfitTurnTab(CharacterMenu *, int step, int wrap, int keep, int tab);
void OutfitToggle(CharacterMenu *, int);
void OutfitRandom(CharacterMenu *, int);
unsigned char OutfitClash(CharacterMenu *, unsigned char *, unsigned char *, unsigned char *, int tab, int item);
int OutfitItem(CharacterMenu *, int column, int row);
int OutfitIsSame(unsigned short *, unsigned short *);
void ViewShowCard(MenuView *, int id);
void ViewShowDigits(MenuView *, int id);
void ViewCloseItems(MenuView *, int tab, int column, int row, int top, int rows, int columns, int item, int);
void ViewShowItems(MenuView *, int tab, int column, int row, int top, int, int item, int index);
void ViewScroll(MenuView *, int tab, int top, int step, int frames);
void ViewTurnSlots(MenuView *, int from, int to);
void ViewLayout(MenuView *);
void PreviewClear(MenuPreview *);
void PreviewSet(MenuPreview *, int costume, int id, int);
void PreviewCostume(MenuPreview *, int costume);
void PreviewParts(MenuPreview *, const OutfitParts *, int, int);
void PreviewMark(MenuPreview *, int id);
int PreviewIsReady(MenuPreview *);
CharacterMarks *MarksGet();
int ProfileRow(int character, const char *param);
void ProfilesGet(Profile **own, Profile **peer, ProfileList *);
const char *ProfileName(int kind, unsigned id);
void RoomPlayerSet(RoomPlayer *, const char *name, int character, int costume, int, int, int, int racket, int, int, int,
                   int shoes, int, int row, int, const char *param, int hand, int, int, int affinity, int, int, int, int,
                   Profile *);
void RoomSetPeer(AdhocRoom *, int);
int RoomPeerReady();
int TableValue(char *table, const char *name, int column);
}

enum { SCENE_38 = 38, SCENE_39 = 39, SCENE_40 = 40, SCENE_46 = 46, SCENE_57 = 57, SCENE_58 = 58, SCENE_63 = 63,
       SCENE_64 = 64 };
enum { SOUND_MOVE = 1, SOUND_DECIDE = 3, SOUND_CANCEL = 4, SOUND_REFUSE = 5, SOUND_MARK = 6 };
enum { TAB_RACKET, TAB_SHOES, TAB_WEAR, TAB_EXTRA, TAB_START, COLUMNS = 4, SHOWN_ROWS = 2 };
enum { TEXT_BANK_PARTS = 19, GROUP_PART_NAMES = 3 };

static inline MenuItem *CurrentItem(MenuList *list) { return list->groups[list->pos.grp][list->pos.idx]; }

/* Whether the character at the cursor can be chosen. */
static inline bool CanChoose(CharacterMenu *self)
{
    if (self->GetShown() != CHARACTER_RANDOM && self->GetShown() != CHARACTER_EMPTY && CurrentItem(self->shown)->IsFree())
        return true;
    return false;
}

static inline int GetMark(int id) { return MarksGet()->Get(id); }
static inline void SetMark(int id, int value) { MarksGet()->Set(id, value); }

/* Changes the mark of the character at the cursor. */
static inline bool ToggleMark(CharacterMenu *self)
{
    if (CanChoose(self)) {
        if (GetMark(self->GetShown()) == 1)
            SetMark(self->GetShown(), 2);
        else
            SetMark(self->GetShown(), 1);
        PreviewMark(self->preview, self->GetShown());
        ViewShowCard(self->view, self->GetShown());
        return true;
    }
    return false;
}

/* Asks whether to leave the menu. */
static inline bool AskLeave(CharacterMenu *self, unsigned char allowed)
{
    if (allowed) {
        self->askedState = self->state;
        self->nextState = STATE_ASK_LEAVE;
        DialogAsk(DIALOG, 1, GetText(TEXT_BANK_DIALOG, 16, 2), 0, 0);
        ViewHideCursor(self->view, 1);
        return true;
    }
    return false;
}

/* Fades out towards the outfit of the character at the cursor. */
static inline bool OpenItems(CharacterMenu *self)
{
    if (CanChoose(self)) {
        FadeScreen(MENU_SETTINGS);
        self->frame = 0;
        FadeMenuMusic();
        self->returnState = self->state;
        self->nextState = STATE_ITEMS_OPEN;
        return true;
    }
    return false;
}

/* Leaves the menu for the scene before it. */
static inline void Leave(CharacterMenu *self)
{
    self->nextState = STATE_FADE_DONE;
    FadeMusic(1);
    PadEnable(1);
    DialogHide(DIALOG, 1);
    NextSceneStart(STATE_FADE_DONE);
}

/* Moves to another item slot of the character. */
static inline bool TurnSlot(CharacterMenu *self, int from, int step, int inList, int inItems)
{
    if (CanChoose(self)) {
        int page = self->slotPage;
        self->slot = StepSlot(self, from, step, 0);
        int next = self->slot;
        if (from != next) {
            self->SetSlot(self->GetShown(), self->Slots()[next]->id);
            SlotsMove(self, self->slot - from, self->GetShown(), inList, inItems);
            if (page != self->SlotPage())
                ViewTurnSlots(self->view, page, self->slotPage);
            return true;
        }
    }
    return false;
}

static inline bool OutfitHasChanged(CharacterMenu *self)
{
    if (self->outfitSaved && !OutfitIsSame(self->savedOutfit, self->outfit))
        return true;
    return false;
}

/* The cursor of the list has moved. */
static inline void ShowMove(CharacterMenu *self, MenuList *list)
{
    PlaySound(SOUNDS, SOUND_MOVE);
    self->SetShown(CurrentItem(list)->id);
    ListSelect(self, list, self->GetShown());
}

/* Another costume is on the character. */
static inline void ShowCostume(CharacterMenu *self)
{
    PlaySound(SOUNDS, SOUND_MOVE);
    PreviewCostume(self->preview, self->GetCostume(self->GetShown()));
    ViewSelect(self->view, self->GetShown(), 1);
    ViewShowDigits(self->view, self->GetShown());
}

/* Sends a profile to the room. */
static inline void SendPlayer(CharacterMenu *self, AdhocRoom *room, Profile *profile, int no)
{
    DebugPrint("Hand=%d\n", profile->hand);
    DebugPrint("Racket=%d\n", profile->racket);
    DebugPrint("Aityaku=%d\n", profile->stat[self->kind * STAT_COUNT + STAT_AFFINITY]);
    DebugPrint("Geta=%d\n", profile->stat[self->kind * STAT_COUNT + STAT_SHOES]);
    DebugPrint("Param=%s\n", profile->param);
    int stat = self->kind * STAT_COUNT;
    RoomPlayerSet(&room->players[no], ProfileName(profile->nameKind, profile->nameId), profile->character, profile->costume, profile->unk04, profile->unk06,
                  profile->unk08, profile->racket, 0, 0, 0, profile->stat[stat + STAT_SHOES], profile->stat[stat + STAT_FIRST],
                  ProfileRow(profile->character, profile->param), profile->unk78, profile->param,
                  profile->hand, 0, 0, profile->stat[stat + STAT_AFFINITY], 1, 0, 0, self->hands[no], profile);
    room->players[0].state = no + 2;
}

/* The question whether the part of the outfit that does not go with the new one may be taken off. */
static inline void AskClash(CharacterMenu *self, int kept, int removed)
{
    StringFormat(self->message, GetText(TEXT_BANK_DIALOG, 1, 1), GetText(TEXT_BANK_PARTS, GROUP_PART_NAMES, kept),
                 GetText(TEXT_BANK_PARTS, GROUP_PART_NAMES, removed));
}
static inline void ShowClash(CharacterMenu *self)
{
    DialogAsk(DIALOG, 1, self->message, 0, 0);
    CursorSelect(DIALOG->buttons[0], 0, 0);
}

/* Puts the parts that are not POS_NONE on the model. */
static inline void PreviewChange(CharacterMenu *self, int a, int racket, int shoes, int wear, int extra, int f)
{
    OutfitParts parts(a, racket, shoes, wear, extra, f);
    PreviewParts(self->preview, &parts, 0, 0);
}

static inline void CloseItems(CharacterMenu *self, int item, int index, int last)
{
    ViewCloseItems(self->view, self->tab, self->pages[self->tab].column, self->pages[self->tab].row,
                   self->pages[self->tab].top, self->pages[self->tab].rows, item, index, last);
}

static inline void ScrollTab(CharacterMenu *self, MenuPage *page, int step, const unsigned &repeat)
{
    self->nextState = STATE_OPEN_OUTFIT;
    unsigned held = repeat;
    if (TableValue(self->table, "ScrollDankaiTime", 1) < held) {
        int tab = self->tab;
        int frames = TableValue(self->table, "ScrollTimeFast", 1);
        ViewScroll(self->view, tab, page->top - step, step, frames);
    } else {
        int tab = self->tab;
        int frames = TableValue(self->table, "ScrollTime", 1);
        ViewScroll(self->view, tab, page->top - step, step, frames);
    }
}

extern "C" void FUN_001819fc(CharacterMenu *self)
{
    self->GetAbility(self->GetShown());
    switch (self->state) {
    case STATE_SELECT: {
        int idx = self->shown->pos.idx;
        int grp = self->shown->pos.grp;
        int slot = self->slot;
        MenuList *list = self->shown;
        unsigned char left = PadPressed(&self->repeat[0], PAD_LEFT, PAD_SHOULDERS);
        unsigned char right = PadPressed(&self->repeat[1], PAD_RIGHT, PAD_SHOULDERS);
        unsigned char up = PadPressed(&self->repeat[2], PAD_UP, PAD_SHOULDERS);
        unsigned char down = PadPressed(&self->repeat[3], PAD_DOWN, PAD_SHOULDERS);
        unsigned char before = PadPressed(&self->repeat[4], 0x100, 0x200);
        unsigned char after = PadPressed(&self->repeat[5], 0x200, 0x100);
        MenuTurnModel(self, 0);
        if (PAD->byte8b.st2 == 0) {
            if (self->TeamIsOpen()) {
                PlaySound(SOUNDS, SOUND_CANCEL);
                RestoreDialog(self);
                self->nextState = STATE_TURN_ITEMS;
                self->entered = 0;
                self->shown = &self->list;
                self->SetShown = self->SetCharacter;
                self->GetShown = self->GetCharacter;
                self->shownCursor = self->cursor;
                ListSetCursor(self, self->GetShown());
                ListScroll(self, self->GetShown());
                ViewLayout(self->view);
                int id = self->GetShown();
                MenuItem *item = CurrentItem(self->shown);
                if (id == CHARACTER_RANDOM) {
                    self->preview->shown = 0;
                    PreviewClear(self->preview);
                } else if (id != CHARACTER_EMPTY) {
                    if (!item->IsFree()) {
                        self->preview->shown = 0;
                        PreviewClear(self->preview);
                    } else {
                        PreviewSet(self->preview, self->GetCostume(id), id, 1);
                    }
                }
            } else {
                switch (SCENE) {
                case SCENE_39:
                case SCENE_46:
                case SCENE_63:
                case SCENE_64:
                case SCENE_55:
                case SCENE_56:
                case SCENE_57:
                case SCENE_58:
                    if (self->canGoBack) {
                        if (AskLeave(self, self->canGoBack))
                            PlaySound(SOUNDS, SOUND_CANCEL);
                    } else {
                        PlaySound(SOUNDS, SOUND_CANCEL);
                        Leave(self);
                    }
                    break;
                default:
                    if (self->asksQuit) {
                        PlaySound(SOUNDS, SOUND_CANCEL);
                        self->nextState = STATE_ASK_QUIT;
                        DialogAsk(DIALOG, 1, GetText(TEXT_BANK_DIALOG, 18, 2), 0, 0);
                        ViewHideCursor(self->view, 1);
                    } else {
                        PlaySound(SOUNDS, SOUND_CANCEL);
                        Leave(self);
                    }
                    break;
                }
            }
        } else if (PAD->byte8b.st3 == 0) {
            if (ToggleMark(self))
                PlaySound(SOUNDS, SOUND_MARK);
            else
                PlaySound(SOUNDS, SOUND_REFUSE);
        } else if (DialogDone(DIALOG) && self->GetShown() == CHARACTER_RANDOM) {
            if (self->partnersReady > 0) {
                ViewHideCursor(self->view, 1);
                self->nextState = STATE_ROOM_WAIT;
                AdhocRoom *room = ROOM_MENU->room;
                switch (SCENE) {
                case SCENE_38:
                case SCENE_40:
                    RoomSetPeer(room, 1);
                    ROOM_PEER_READY = RoomPeerReady();
                    break;
                default:
                    RoomSetPeer(room, 0);
                    break;
                }
                MenuCopyProfile(self, 1);
                Profile *own = 0;
                Profile *peer = 0;
                ProfilesGet(&own, &peer, &PROFILES);
                ASSERT(own, OWN_TEXT, MANAGER_FILE, 6625);
                ASSERT(peer, PEER_TEXT, MANAGER_FILE, 6626);
                SendPlayer(self, room, own, 0);
                SendPlayer(self, room, peer, 1);
                DialogAsk(DIALOG, 3, GetText(TEXT_BANK_DIALOG, 5, 2), 0, 0);
            }
        } else if (PAD->byte8b.st1 == 0) {
            if (self->GetShown() == CHARACTER_RANDOM) {
                if (self->partnersReady <= 0)
                    PlaySound(SOUNDS, SOUND_REFUSE);
            } else if (CurrentItem(self->shown)->IsFree()) {
                PlaySound(SOUNDS, SOUND_DECIDE);
                self->nextState = STATE_ITEMS_READY;
                CloseList(self, 1);
            } else {
                PlaySound(SOUNDS, SOUND_REFUSE);
            }
        } else if (PAD->byte8b.st0 == 0) {
            if (OpenItems(self))
                PlaySound(SOUNDS, SOUND_DECIDE);
        } else if (PAD->byte88.st0 == 0) {
            if (AskLeave(self, self->canLeave))
                PlaySound(SOUNDS, SOUND_DECIDE);
        } else if (left) {
            list->pos.idx = StepInRow(self, list, idx, -1, PAD->byte89.st3 == 0);
            if (idx != list->pos.idx)
                ShowMove(self, list);
        } else if (right) {
            list->pos.idx = StepInRow(self, list, idx, 1, PAD->byte89.st1 == 0);
            if (idx != list->pos.idx)
                ShowMove(self, list);
        } else if (up) {
            list->pos.grp = StepRow(self, list, grp, -1, PAD->byte89.st0 == 0);
            if (grp != list->pos.grp)
                ShowMove(self, list);
        } else if (down) {
            list->pos.grp = StepRow(self, list, grp, 1, PAD->byte89.st2 == 0);
            if (grp != list->pos.grp)
                ShowMove(self, list);
        } else if (before) {
            if (TurnSlot(self, slot, -1, 1, 0))
                PlaySound(SOUNDS, SOUND_MOVE);
        } else if (after) {
            if (TurnSlot(self, slot, 1, 1, 0))
                PlaySound(SOUNDS, SOUND_MOVE);
        }
        break;
    }

    case STATE_ITEMS_READY: {
        MenuTurnModel(self, 0);
        int slot = self->slot;
        int costume = self->GetCostume(self->GetShown());
        unsigned char left = PadPressed(&self->repeat[0], PAD_LEFT, PAD_RIGHT);
        unsigned char right = PadPressed(&self->repeat[1], PAD_RIGHT, PAD_LEFT);
        unsigned char before = PadPressed(&self->repeat[4], 0x100, 0x200);
        unsigned char after = PadPressed(&self->repeat[5], 0x200, 0x100);
        if (PAD->byte8b.st2 == 0) {
            PlaySound(SOUNDS, SOUND_CANCEL);
            self->nextState = STATE_SELECT;
            ShowList(self);
        } else if (PAD->byte8b.st3 == 0) {
            if (ToggleMark(self))
                PlaySound(SOUNDS, SOUND_MARK);
            else
                PlaySound(SOUNDS, SOUND_REFUSE);
        } else if (PAD->byte88.st0 == 0) {
            if (AskLeave(self, self->canLeave))
                PlaySound(SOUNDS, SOUND_DECIDE);
        } else if (PAD->byte8b.st0 == 0) {
            if (OpenItems(self))
                PlaySound(SOUNDS, SOUND_DECIDE);
        } else if (PAD->byte8b.st1 == 0) {
            if (self->quickItems) {
                if (PAD->byte8b.st1 == 0 && OpenItems(self))
                    PlaySound(SOUNDS, SOUND_DECIDE);
            } else {
                PlaySound(SOUNDS, SOUND_DECIDE);
                self->nextState = STATE_CHOSEN;
                ViewSelect(self->view, self->GetShown(), 0);
            }
        } else if (left) {
            if (PAD->byte89.st3 == 0)
                self->SetCostume(self->GetShown(), StepCostume(self, costume, -1, 1));
            else
                self->SetCostume(self->GetShown(), StepCostume(self, costume, -1, 0));
            if (costume != self->GetCostume(self->GetShown()))
                ShowCostume(self);
        } else if (right) {
            if (PAD->byte89.st1 == 0)
                self->SetCostume(self->GetShown(), StepCostume(self, costume, 1, 1));
            else
                self->SetCostume(self->GetShown(), StepCostume(self, costume, 1, 0));
            if (costume != self->GetCostume(self->GetShown()))
                ShowCostume(self);
        } else if (before) {
            if (TurnSlot(self, slot, -1, 0, 1))
                PlaySound(SOUNDS, SOUND_MOVE);
        } else if (after) {
            if (TurnSlot(self, slot, 1, 0, 1))
                PlaySound(SOUNDS, SOUND_MOVE);
        }
        break;
    }

    case STATE_CHOSEN: {
        int slot = self->slot;
        unsigned char before = PadPressed(&self->repeat[4], 0x100, 0x200);
        unsigned char after = PadPressed(&self->repeat[5], 0x200, 0x100);
        MenuTurnModel(self, 0);
        if (PAD->byte8b.st2 == 0) {
            PlaySound(SOUNDS, SOUND_CANCEL);
            self->nextState = STATE_ITEMS_READY;
            CloseList(self, 1);
        } else if (PAD->byte88.st0 == 0) {
            if (AskLeave(self, self->canLeave))
                PlaySound(SOUNDS, SOUND_DECIDE);
        } else if (PAD->byte8b.st3 == 0) {
            if (ToggleMark(self))
                PlaySound(SOUNDS, SOUND_MARK);
            else
                PlaySound(SOUNDS, SOUND_REFUSE);
        } else if (PAD->byte8b.st1 == 0) {
            if (self->quickItems) {
                if (OpenItems(self))
                    PlaySound(SOUNDS, SOUND_DECIDE);
            } else if (PreviewIsReady(self->preview)) {
                PlaySound(SOUNDS, SOUND_DECIDE);
                self->nextState = STATE_6;
                self->delay = 0;
                PreviewHide(self->preview, 2);
                ViewHideCursor(self->view, 1);
            }
        } else if (before) {
            if (TurnSlot(self, slot, -1, 0, 0))
                PlaySound(SOUNDS, SOUND_MOVE);
        } else if (after) {
            if (TurnSlot(self, slot, 1, 0, 0))
                PlaySound(SOUNDS, SOUND_MOVE);
        }
        break;
    }

    case STATE_OUTFIT: {
        MenuTurnModel(self, 0);
        unsigned char left = PadPressed(&self->repeat[0], PAD_LEFT, PAD_SHOULDERS | PAD_RIGHT);
        unsigned char right = PadPressed(&self->repeat[1], PAD_RIGHT, PAD_SHOULDERS | PAD_LEFT);
        PadRepeat(PAD, &self->repeat[2], PAD_UP, 2, 9);
        PadRepeat(PAD, &self->repeat[3], PAD_DOWN, 2, 9);
        unsigned char before = PadPressed(&self->repeat[4], 0x100, 0x200);
        unsigned char after = PadPressed(&self->repeat[5], 0x200, 0x100);
        if (PAD->byte8b.st2 == 0) {
            PlaySound(SOUNDS, SOUND_CANCEL);
            if (OutfitHasChanged(self)) {
                self->nextState = STATE_ASK_DONE;
                DialogAsk(DIALOG, 1, GetText(TEXT_BANK_DIALOG, 1, 0), 0, 0);
                ViewHideKeys(self->view, 1);
            } else {
                MenuStoreOutfit(self, 0);
                FadeScreen(MENU_SETTINGS);
                FadeMenuMusic();
                self->frame = 0;
                self->nextState = STATE_LIST_OPEN;
            }
        } else if (PAD->byte88.st3 == 0) {
            int last = 0;
            if (self->tab != TAB_START)
                last = 1;
            OutfitTurnTab(self, 0, 0, 1, TAB_START);
            int item = OutfitItem(self, self->pages[self->tab].column, self->pages[self->tab].row);
            int index = OutfitRows(self, self->tab);
            PlaySound(SOUNDS, SOUND_DECIDE);
            self->nextState = STATE_OUTFIT_READY;
            CloseItems(self, item, index, last);
        } else if (PAD->byte8b.st1 == 0 || PAD->byte89.st2 == 0) {
            int item = OutfitItem(self, self->pages[self->tab].column, self->pages[self->tab].row);
            int index = OutfitRows(self, self->tab);
            PlaySound(SOUNDS, SOUND_DECIDE);
            self->nextState = STATE_OUTFIT_READY;
            CloseItems(self, item, index, 0);
        } else if (PAD->byte8b.st3 == 0) {
            PlaySound(SOUNDS, SOUND_DECIDE);
            OutfitRandom(self, 0);
        } else if (PAD->byte8b.st0 == 0) {
            OutfitToggle(self, 1);
        } else if (before) {
            OutfitTurnTab(self, -1, PAD->byte8a.st0 == 0, 0, POS_NONE);
        } else if (after) {
            OutfitTurnTab(self, 1, PAD->byte8a.st1 == 0, 0, POS_NONE);
        } else if (left) {
            OutfitTurnTab(self, -1, PAD->byte89.st3 == 0, 0, POS_NONE);
        } else if (right) {
            OutfitTurnTab(self, 1, PAD->byte89.st1 == 0, 0, POS_NONE);
        }
        break;
    }

    case STATE_OUTFIT_READY: {
        MenuTurnModel(self, 0);
        int scroll = 0;
        int column = self->pages[self->tab].column;
        int row = self->pages[self->tab].row;
        int last = self->pages[self->tab].count % COLUMNS;
        unsigned char left = PadPressed(&self->repeat[0], PAD_LEFT, PAD_SHOULDERS);
        unsigned char right = PadPressed(&self->repeat[1], PAD_RIGHT, PAD_SHOULDERS);
        unsigned char up = PadPressed(&self->repeat[2], PAD_UP, PAD_SHOULDERS);
        unsigned char down = PadPressed(&self->repeat[3], PAD_DOWN, PAD_SHOULDERS);
        unsigned char before = PadPressed(&self->repeat[4], 0x100, 0x200);
        unsigned char after = PadPressed(&self->repeat[5], 0x200, 0x100);
        bool back = false;
        bool start = false;
        if (self->pages[self->tab].row == 0 && PAD->byte89.st0 == 0)
            back = true;
        if (self->tab == TAB_START && PAD->byte88.st3 == 0)
            start = true;
        if (PAD->byte8b.st2 == 0 || back) {
            int columns = OutfitColumns(self, self->tab);
            int rows = OutfitRows(self, self->tab);
            PlaySound(SOUNDS, SOUND_CANCEL);
            self->nextState = STATE_OUTFIT;
            ViewOpenItems(self->view, self->tab, self->pages[self->tab].column, self->pages[self->tab].row,
                          self->pages[self->tab].top, self->pages[self->tab].rows, columns, rows, 0);
        } else if (PAD->byte8b.st1 == 0 || start) {
            unsigned short *outfit = self->outfit;
            int item = OutfitItem(self, self->pages[self->tab].column, self->pages[self->tab].row);
            bool stays = true;
            bool changed = false;
            switch (self->tab) {
            case TAB_RACKET:
                if (outfit[0] != item) {
                    PlaySound(SOUNDS, SOUND_DECIDE);
                    if (OutfitClash(self, &self->groupClash[0], &self->groupClash[1], &self->groupClash[2], TAB_RACKET, item)) {
                        self->nextState = STATE_ASK_RESET;
                        ViewHideKeys(self->view, 1);
                        if (self->groupClash[2])
                            AskClash(self, 0, 2);
                        else
                            AskClash(self, 0, 1);
                        ShowClash(self);
                    } else {
                        outfit[0] = item;
                        UpdateBonus(self);
                        ViewShowBonus(self->view, self->GetShown());
                        PreviewChange(self, POS_NONE, outfit[0], POS_NONE, POS_NONE, POS_NONE, POS_NONE);
                        changed = true;
                    }
                }
                break;
            case TAB_SHOES:
                if (outfit[1] != item) {
                    outfit[1] = item;
                    UpdateBonus(self);
                    ViewShowBonus(self->view, self->GetShown());
                    PreviewChange(self, POS_NONE, POS_NONE, outfit[1], POS_NONE, POS_NONE, POS_NONE);
                    changed = true;
                    PlaySound(SOUNDS, SOUND_DECIDE);
                }
                break;
            case TAB_WEAR:
                if (outfit[2] != item) {
                    PlaySound(SOUNDS, SOUND_DECIDE);
                    if (OutfitClash(self, &self->groupClash[0], &self->groupClash[1], &self->groupClash[2], TAB_WEAR, item)) {
                        self->nextState = STATE_ASK_RESET;
                        ViewHideKeys(self->view, 1);
                        if (self->groupClash[2])
                            AskClash(self, 1, 2);
                        else
                            AskClash(self, 1, 0);
                        ShowClash(self);
                    } else {
                        outfit[2] = item;
                        UpdateBonus(self);
                        ViewShowBonus(self->view, self->GetShown());
                        PreviewChange(self, POS_NONE, POS_NONE, POS_NONE, outfit[2], POS_NONE, POS_NONE);
                        changed = true;
                    }
                }
                break;
            case TAB_EXTRA:
                if (outfit[3] != item) {
                    PlaySound(SOUNDS, SOUND_DECIDE);
                    if (OutfitClash(self, &self->groupClash[0], &self->groupClash[1], &self->groupClash[2], TAB_EXTRA, item)) {
                        self->nextState = STATE_ASK_RESET;
                        ViewHideKeys(self->view, 1);
                        if (self->groupClash[1])
                            AskClash(self, 2, 1);
                        else
                            AskClash(self, 2, 0);
                        ShowClash(self);
                    } else {
                        outfit[3] = item;
                        UpdateBonus(self);
                        ViewShowBonus(self->view, self->GetShown());
                        PreviewChange(self, POS_NONE, POS_NONE, POS_NONE, POS_NONE, outfit[3], POS_NONE);
                        changed = true;
                    }
                }
                break;
            case TAB_START:
                if (PreviewIsReady(self->preview)) {
                    stays = false;
                    PlaySound(SOUNDS, SOUND_DECIDE);
                    self->nextState = STATE_LOAD_PREVIEW;
                    MenuStoreOutfit(self, 1);
                }
                break;
            }
            if (stays && changed) {
                int shown = OutfitItem(self, self->pages[self->tab].column, self->pages[self->tab].row);
                int index = OutfitRows(self, self->tab);
                ViewShowItems(self->view, self->tab, self->pages[self->tab].column, self->pages[self->tab].row,
                              self->pages[self->tab].top, 1, shown, index);
            }
        } else if (PAD->byte88.st3 == 0) {
            PlaySound(SOUNDS, SOUND_DECIDE);
            OutfitTurnTab(self, 0, 0, 1, TAB_START);
        } else if (PAD->byte8b.st3 == 0) {
            PlaySound(SOUNDS, SOUND_DECIDE);
            OutfitRandom(self, 0);
        } else if (PAD->byte8b.st0 == 0) {
            OutfitToggle(self, 0);
        } else if (before) {
            OutfitTurnTab(self, -1, PAD->byte8a.st0 == 0, 1, POS_NONE);
        } else if (after) {
            OutfitTurnTab(self, 1, PAD->byte8a.st1 == 0, 1, POS_NONE);
        } else if (self->tabKinds[self->tab] != TAB_START) {
            MenuPage *page = &self->pages[self->Tab()];
            if (left) {
                if (page->column > 0) {
                    page->column--;
                } else if (page->row > 0) {
                    if (page->top == page->row) {
                        page->top--;
                        scroll = -1;
                    }
                    page->row--;
                    page->column = COLUMNS - 1;
                }
            } else if (right) {
                if (page->row == page->rows - 1) {
                    if (last) {
                        if (page->column < last - 1)
                            page->column++;
                    } else if (page->column < COLUMNS - 1) {
                        page->column++;
                    }
                } else if (page->column < COLUMNS - 1) {
                    page->column++;
                } else {
                    if (page->top + SHOWN_ROWS == page->row) {
                        page->top++;
                        scroll = 1;
                    }
                    page->row++;
                    page->column = 0;
                }
            } else if (up) {
                if (page->row > 0) {
                    if (page->top == page->row) {
                        if (page->top > 0) {
                            page->top--;
                            scroll = -1;
                        }
                    }
                    page->row--;
                }
            } else if (down) {
                if (page->row < page->rows - 1) {
                    if (page->top + SHOWN_ROWS == page->row) {
                        if (page->top + SHOWN_ROWS + 1 < page->rows) {
                            page->top++;
                            scroll = 1;
                        }
                    }
                    if (page->row == page->rows - 2) {
                        if (last > 0 && last - 1 < page->column)
                            page->column = last - 1;
                    }
                    page->row++;
                }
            }
            if (scroll > 0)
                ScrollTab(self, page, 1, self->repeat[3]);
            else if (scroll < 0)
                ScrollTab(self, page, -1, self->repeat[2]);
            if (column != page->Column() || row != page->Row()) {
                int item = OutfitItem(self, page->column, page->row);
                int index = OutfitRows(self, self->tab);
                PlaySound(SOUNDS, SOUND_MOVE);
                unsigned tab = self->tab;
                ViewShowItems(self->view, tab, page->column, page->row, page->top, 1, item, index);
            }
        }
        break;
    }
    }
}
