/* HSTMATCH module=EBOOT.BIN start=0x002b07c4 end=0x002b23d8 symbol=FUN_002b07c4 lang=c++ helpers=FUN_002b0640@0x002b0640-0x002b066c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One frame of the NPC list: the buttons, the question before a jump to a character's place, the seal and the message of a
   cleared lobby, then the numbers, the key guide and the cards, which slide while the list scrolls. */
#include "hst/npc_list_screen.h"
#include "hst/pad_state.h"

#pragma inline_depth(8)

#define FindLayer FUN_001039d8
#define FindSprite FUN_001026b8
#define PadPressed FUN_001fe080
#define PadRepeat FUN_0001ea64
#define DialogDone FUN_001155c0
#define DialogAnswer FUN_001156d4
#define DialogHide FUN_00103628
#define DialogAsk FUN_00114168
#define PlaySound FUN_001b1c44
#define SoundPlaying FUN_001b1f7c
#define MusicFade FUN_001b413c
#define GetText FUN_001fea10
#define CursorSetRange FUN_0010b6d4
#define CursorSelect FUN_0010b8cc
#define SetNumber FUN_0010f5d4
#define HideSprite FUN_000ffb3c
#define PlaceUpdate FUN_00102c54
#define HelpSetText FUN_00110a78
#define SealStart FUN_002b34b0
#define SealUpdate FUN_00217940
#define ClearStart FUN_0021f1fc
#define ClearIsIdle FUN_002b34cc
#define CardFill FUN_002b2da4
#define CardFillBelow FUN_002b2d78
#define StringFormat FUN_000143b0
#define DebugPrint FUN_002b0640
#define PAD DAT_002cfc8c
#define DIALOG DAT_003415ac
#define SOUNDS DAT_0034179c
#define LOBBY_SCENE DAT_0034a114
#define KEYASSIGN DAT_00302e50
#define CARD_FORMAT DAT_00302e90
#define TOPINFO DAT_00302eac
#define SCROLL_BAR DAT_00302eb4
#define VOLUME_LOW DAT_00302eec
#define VOLUME_HIGH DAT_00302ef0
#define START_SEAL DAT_00302ef4
#define END_SEAL DAT_00302f00
#define START_CLEAR DAT_00302f0c
#define END_CLEAR DAT_00302f1c
#define LOBBY_NAME DAT_00302f34
#define DONE_COUNT DAT_00302f40
#define ALL_COUNT DAT_00302f50
#define LOBBY_DONE DAT_00302f60
#define LOBBY_TOTAL DAT_00302f6c
#define LOBBY_WIN DAT_00302f78
#define KEY_RIGHT DAT_00302f84
#define KEY_LEFT DAT_00302f8c
#define KEY_JUMP DAT_00302f94
#define KEY_JUMP_TEXT DAT_00302f9c
#define CARD_7 DAT_00302fac
#define CARD_8 DAT_00302fb4
#define FADE_OUT DAT_00302fbc
#define FADE_IN DAT_00302fc8

enum {
    PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80, PAD_L = 0x100, PAD_R = 0x200, REPEAT_FIRST = 9,
    REPEAT_NEXT = 2
};
enum { SOUND_CURSOR = 1, SOUND_DECIDE = 3, SOUND_REFUSE = 5, SOUND_PAGE = 6, SOUND_SEAL = 13 };
enum { TEXT_BANK_DIALOG = 17, TEXT_BANK_HELP = 18, SEAL_FRAMES = 30, COLUMNS = 2, CARDS_SHOWN = 6, LINES_SHOWN = 3 };

struct PlaceScene {
    char pad00[0xcc];
    int lobby;                      /* 0xcc */
    int room;                       /* 0xd0 */
};

struct Dialog {
    char pad00[0x54];
    ListPanel *window;              /* 0x54 */
    ListPanel **text;               /* 0x58 */
    ListPanel *yes;                 /* 0x5c */
    ListPanel *no;                  /* 0x60 */
    ListPanel ***cursor;            /* 0x64 */

    void SetPriority(int priority)
    {
        window->SetPriority(priority);
        (*text)->SetPriority(priority);
        yes->SetPriority(priority);
        no->SetPriority(priority);
        (**cursor)->SetPriority(priority);
    }
};

extern "C" {
static void DebugPrint(...) { }
ListLayer *FindLayer(void *layout, const char *name, int number);
ListSprite *FindSprite(ListLayer *, const char *name);
unsigned char PadPressed(unsigned *repeat, unsigned buttons, unsigned blocked);
int PadRepeat(PadState *, unsigned *repeat, unsigned buttons, int interval, unsigned delay);
int DialogDone(Dialog *);
int DialogAnswer(Dialog *);
void DialogHide(Dialog *, int hidden);
void DialogAsk(Dialog *, int kind, const char *text, int, int);
int PlaySound(char *, int sound);
unsigned char SoundPlaying(char *, int sound);
void MusicFade(char *, float level, float amount);
const char *GetText(int bank, int group, int index);
void CursorSetRange(CursorPanel *, int first, int last);
void CursorSelect(CursorPanel *, int item, int);
void SetNumber(void *digits, int number);
void HideSprite(ListSprite *, int hidden);
void PlaceUpdate(ListLayer *);
void HelpSetText(ListPanel *, const char *text, int);
void SealStart(NpcListScreen *);
void SealUpdate(char *);
void ClearStart(ClearOverlay *);
int ClearIsIdle(NpcListScreen *);
void CardFill(NpcListScreen *, int card, int kind);
void CardFillBelow(NpcListScreen *, int card, int kind);
int StringFormat(char *, const char *format, ...);
extern PadState *PAD;
extern Dialog *DIALOG;
extern char SOUNDS[];
extern PlaceScene *LOBBY_SCENE;
extern const float VOLUME_LOW, VOLUME_HIGH;
extern const char KEYASSIGN[], CARD_FORMAT[], TOPINFO[], SCROLL_BAR[], START_SEAL[], END_SEAL[], START_CLEAR[], END_CLEAR[];
extern const char LOBBY_NAME[], DONE_COUNT[], ALL_COUNT[], LOBBY_DONE[], LOBBY_TOTAL[], LOBBY_WIN[], KEY_RIGHT[], KEY_LEFT[];
extern const char KEY_JUMP[], KEY_JUMP_TEXT[], CARD_7[], CARD_8[], FADE_OUT[], FADE_IN[];
}

static inline float Lower(const float &a, const float &b) { return b < a ? b : a; }

static inline ListLayer *Layer(NpcListScreen *self, const char *name) { return FindLayer(&self->layout, name, 0); }
static inline ListSprite *Find(NpcListScreen *self, const char *layer, const char *name)
{
    return FindSprite(Layer(self, layer), name);
}

static inline int Lines(NpcListScreen *self) { return (int)(0.5f + (float)self->total[self->kind] / 2.0f); }

static inline Row &SelectedRow(NpcListScreen *self)
{
    int first = self->scroll[self->kind] * COLUMNS;
    int cursor = self->cursor[self->kind];
    return self->rows[self->kind][first + cursor];
}

/* Puts the cursor on a card; only cards with a character can be reached. */
static inline void Select(NpcListScreen *self, int item)
{
    int shown = 0;
    for (int i = 0; i < CARDS_SHOWN; i++) {
        if (self->scroll[self->kind] * COLUMNS + i < self->total[self->kind])
            shown++;
    }
    if (self->lastItem != shown - 1) {
        CursorSetRange(self->cursorPanel, 0, shown - 1);
        self->lastItem = shown - 1;
    }
    CursorSelect(self->cursorPanel, item, 0);
    self->cursor[self->kind] = self->cursorPanel->item;
}

static inline void SetKind(NpcListScreen *self, int kind)
{
    if (self->kind != kind) {
        self->scrolled = 1;
        self->kind = kind;
        Select(self, self->cursor[self->kind]);
    }
}

/* Lets the cards slide by one line. */
static inline void StartSlide(NpcListScreen *self, int state)
{
    self->state = state;
    self->scrolled = 1;
    self->slide = 0;
    PlaySound(SOUNDS, SOUND_CURSOR);
}

static inline void MoveCursor(NpcListScreen *self, int from, int to)
{
    Select(self, to);
    if (from != self->cursor[self->kind])
        PlaySound(SOUNDS, SOUND_CURSOR);
}

static inline void PlaceCard(NpcListScreen *self, const char *name, int card)
{
    ListPlace *place = Layer(self, name);
    place->matrix = self->card[card];
}

extern "C" void FUN_002b07c4(NpcListScreen *self)
{
    if (self->closing)
        return;
    ScrollBar *bar = (ScrollBar *)Find(self, TOPINFO, SCROLL_BAR)->part;
    if (self->accepted)
        return;
    unsigned char lastPage = PadPressed(&self->repeat[0], PAD_L, PAD_R);
    unsigned char nextPage = PadPressed(&self->repeat[1], PAD_R, PAD_L);
    unsigned char up = PadRepeat(PAD, &self->repeat[4], PAD_UP, REPEAT_NEXT, REPEAT_FIRST);
    unsigned char down = PadRepeat(PAD, &self->repeat[5], PAD_DOWN, REPEAT_NEXT, REPEAT_FIRST);
    unsigned char left = PadRepeat(PAD, &self->repeat[2], PAD_LEFT, REPEAT_NEXT, REPEAT_FIRST);
    unsigned char right = PadRepeat(PAD, &self->repeat[3], PAD_RIGHT, REPEAT_NEXT, REPEAT_FIRST);
    switch (self->clearState) {
    case CLEAR_NONE: {
        if (self->left || (PAD->byte8b.st2 == 0 && !self->asking)) {
            self->left = 1;
            return;
        }
        if (self->asking) {
            /* The answer to the question before a jump, or the end of a notice. */
            self->cursorPanel->Hide(1);
            if (self->noticeOnly) {
                if (DialogDone(DIALOG)) {
                    DialogHide(DIALOG, 1);
                    self->asking = 0;
                    self->noticeOnly = 0;
                }
                return;
            }
            if (DialogDone(DIALOG)) {
                if (DialogAnswer(DIALOG) == 0)
                    self->accepted = 1;
                else
                    self->accepted = 0;
                DialogHide(DIALOG, 1);
                self->asking = 0;
            }
            return;
        }
        if (self->state != LIST_STILL)
            break;
        int cursor = self->cursor[self->kind];
        int index = self->scroll[self->kind] * COLUMNS;
        index += cursor;
        if (PAD->byte8b.st1 == 0) {
            if (self->rows[self->kind][index].hidden == 0 || self->rows[self->kind][index].visits != 0) {
                self->lobby = self->rows[self->kind][index].lobby;
                self->room = self->rows[self->kind][index].room;
                self->asking = 1;
                PlaySound(SOUNDS, SOUND_DECIDE);
                int lobby = -1;
                int room = -1;
                if (LOBBY_SCENE != 0) {
                    lobby = LOBBY_SCENE->lobby;
                    room = LOBBY_SCENE->room;
                }
                if (self->lobby == lobby + 1 && self->room == room + 1) {
                    DialogAsk(DIALOG, 2, GetText(TEXT_BANK_DIALOG, 8, 4), 0, 0);
                    self->noticeOnly = 1;
                } else {
                    DialogAsk(DIALOG, 1, GetText(TEXT_BANK_DIALOG, 8, 3), 0, 0);
                }
                DIALOG->SetPriority(-1);
                return;
            }
            PlaySound(SOUNDS, SOUND_REFUSE);
        } else if (nextPage) {
            if (self->kind + 1 < NPC_KINDS) {
                SetKind(self, self->kind + 1);
                PlaySound(SOUNDS, SOUND_PAGE);
                bar->SetPages(Lines(self), LINES_SHOWN);
            }
        } else if (lastPage) {
            if (self->kind - 1 >= 0) {
                SetKind(self, self->kind - 1);
                PlaySound(SOUNDS, SOUND_PAGE);
                bar->SetPages(Lines(self), LINES_SHOWN);
            }
        } else if (up) {
            if (cursor < COLUMNS) {
                self->scroll[self->kind]--;
                if (self->scroll[self->kind] < 0)
                    self->scroll[self->kind] = 0;
                else
                    StartSlide(self, LIST_SCROLL_UP);
                Select(self, cursor);
            } else {
                MoveCursor(self, cursor, cursor - COLUMNS);
            }
        } else if (down) {
            if (cursor >= CARDS_SHOWN - COLUMNS) {
                self->scroll[self->kind]++;
                int last = Lines(self) - LINES_SHOWN;
                if (last < self->scroll[self->kind]) {
                    self->scroll[self->kind] = last;
                    if (self->scroll[self->kind] < 0)
                        self->scroll[self->kind] = 0;
                } else {
                    StartSlide(self, LIST_SCROLL_DOWN);
                }
                Select(self, cursor);
            } else {
                MoveCursor(self, cursor, cursor + COLUMNS);
            }
        } else if (left) {
            if (cursor <= 0) {
                self->scroll[self->kind]--;
                if (self->scroll[self->kind] < 0) {
                    self->scroll[self->kind] = 0;
                } else {
                    StartSlide(self, LIST_SCROLL_UP);
                    Select(self, cursor + 1);
                }
            } else {
                MoveCursor(self, cursor, cursor - 1);
            }
        } else if (right) {
            if (cursor >= CARDS_SHOWN - 1) {
                self->scroll[self->kind]++;
                int last = Lines(self) - LINES_SHOWN;
                if (last < self->scroll[self->kind]) {
                    self->scroll[self->kind] = last;
                    if (self->scroll[self->kind] < 0)
                        self->scroll[self->kind] = 0;
                } else {
                    StartSlide(self, LIST_SCROLL_DOWN);
                    Select(self, cursor - 1);
                }
            } else {
                MoveCursor(self, cursor, cursor + 1);
            }
        }
        break;
    }
    case CLEAR_SEAL:
        switch (self->clearStep) {
        case 0:
            if (++self->clearFrames > SEAL_FRAMES) {
                self->clearStep++;
                self->clearFrames = 0;
                SealStart(self);
                PlaySound(SOUNDS, SOUND_SEAL);
                DebugPrint(START_SEAL);
            }
            break;
        case 1:
            if (++self->clearFrames > SEAL_FRAMES) {
                self->clearFrames = 0;
                DebugPrint(END_SEAL);
                if (self->total[self->kind] <= self->done[self->kind]) {
                    self->clearState = CLEAR_LOBBY;
                    self->clearStep = 0;
                    DebugPrint(START_CLEAR);
                    ClearStart(self->lobbyClear);
                } else {
                    self->clearState = CLEAR_NONE;
                    self->clearStep = 0;
                }
            }
            break;
        }
        break;
    case CLEAR_LOBBY:
        if (self->lobbyClear->Finished()) {
            DebugPrint(END_CLEAR);
            if (self->count <= self->doneCount) {
                self->clearState = CLEAR_NONE;
                self->clearStep = 0;
                self->left = 1;
                return;
            }
            self->clearState = CLEAR_NONE;
            self->clearStep = 0;
        }
        break;
    }

    Find(self, TOPINFO, LOBBY_NAME)->SetFrame(self->kind);
    SetNumber(Find(self, TOPINFO, DONE_COUNT)->part, self->doneCount);
    SetNumber(Find(self, TOPINFO, ALL_COUNT)->part, self->count);
    if (self->done[self->kind] != self->total[self->kind]) {
        SetNumber(Find(self, TOPINFO, LOBBY_DONE)->part, self->done[self->kind]);
        Digits *total = (Digits *)Find(self, TOPINFO, LOBBY_TOTAL)->part;
        SetNumber(total, self->total[self->kind]);
        total->align = 2;
        HideSprite(Find(self, TOPINFO, LOBBY_WIN), 1);
    } else {
        HideSprite(Find(self, TOPINFO, LOBBY_DONE), 1);
        HideSprite(Find(self, TOPINFO, LOBBY_TOTAL), 1);
        HideSprite(Find(self, TOPINFO, LOBBY_WIN), 0);
    }

    const char *keyassign = KEYASSIGN;
    ListSprite *keyRight = Find(self, TOPINFO, KEY_RIGHT);
    ListSprite *keyLeft = Find(self, TOPINFO, KEY_LEFT);
    ListSprite *keyJump = Find(self, keyassign, KEY_JUMP);
    ListSprite *keyJumpText = Find(self, keyassign, KEY_JUMP_TEXT);
    if (ClearIsIdle(self)) {
        Layer(self, keyassign)->Hide(0);
        if (self->asking || self->noticeOnly)
            self->cursorPanel->Hide(1);
        else
            self->cursorPanel->Hide(0);
        if (SelectedRow(self).hidden == 0 || SelectedRow(self).visits != 0) {
            HideSprite(keyJump, 0);
            HideSprite(keyJumpText, 0);
        } else {
            HideSprite(keyJump, 1);
            HideSprite(keyJumpText, 1);
        }
        if (self->kind <= 0) {
            HideSprite(keyLeft, 1);
            HideSprite(keyRight, 0);
        } else if (self->kind >= NPC_KINDS - 1) {
            HideSprite(keyLeft, 0);
            HideSprite(keyRight, 1);
        } else {
            HideSprite(keyLeft, 0);
            HideSprite(keyRight, 0);
        }
    } else {
        self->cursorPanel->Hide(1);
        Layer(self, keyassign)->Hide(1);
        HideSprite(keyLeft, 1);
        HideSprite(keyRight, 1);
    }

    bar->position = (float)self->scroll[self->kind];
    if (self->state == LIST_STILL) {
        for (int i = 1; i <= CARDS_SHOWN; i++) {
            char name[8];
            StringFormat(name, CARD_FORMAT, i);
            Layer(self, name)->Hide(1);
            PlaceCard(self, name, i - 1);
            PlaceUpdate(Layer(self, name));
            if (self->total[self->kind] >= i + self->scroll[self->kind] * COLUMNS)
                CardFill(self, i, self->kind);
        }
        char name[8];
        StringFormat(name, CARD_7);
        Layer(self, name)->Hide(1);
        PlaceCard(self, name, 6);
        PlaceUpdate(Layer(self, name));
        StringFormat(name, CARD_8);
        Layer(self, name)->Hide(1);
        PlaceCard(self, name, 7);
        PlaceUpdate(Layer(self, name));
        if (self->scrolled)
            self->scrolled = 0;
        if (self->slideFrames > self->slide)
            self->slide++;
        else
            self->state = LIST_STILL;
    } else if (self->state == LIST_SCROLL_DOWN) {
        for (int i = 1; i <= NPC_CARDS; i++) {
            char name[8];
            StringFormat(name, CARD_FORMAT, i);
            Layer(self, name)->matrix.r3[1] -= 63.0f * ((float)self->slide / (float)self->slideFrames);
            PlaceUpdate(Layer(self, name));
            Layer(self, name)->Hide(1);
            PlaceCard(self, name, i - 1);
            if (self->total[self->kind] >= i + (self->scroll[self->kind] - 1) * COLUMNS)
                CardFillBelow(self, i, self->kind);
        }
        if (self->slideFrames > self->slide)
            self->slide++;
        else
            self->state = LIST_STILL;
    } else if (self->state == LIST_SCROLL_UP) {
        for (int i = 1; i <= NPC_CARDS; i++) {
            char name[8];
            StringFormat(name, CARD_FORMAT, i);
            Layer(self, name)->matrix.r3[1] += -63.0f + 63.0f * ((float)self->slide / (float)self->slideFrames);
            PlaceUpdate(Layer(self, name));
            Layer(self, name)->Hide(1);
            PlaceCard(self, name, i - 1);
            if (self->total[self->kind] >= i + self->scroll[self->kind] * COLUMNS)
                CardFill(self, i, self->kind);
        }
        if (self->slideFrames > self->slide)
            self->slide++;
        else
            self->state = LIST_STILL;
    }

    if (self->help != 0) {
        if (SelectedRow(self).visits == 0)
            HelpSetText(self->help, GetText(TEXT_BANK_HELP, 50, 1), 0);
        else
            HelpSetText(self->help, GetText(TEXT_BANK_HELP, 50, 0), 0);
    }
    self->layout.Update();
    if (self->help != 0)
        self->help->Update();
    SealUpdate(self->seal);
    if (self->lobbyClear != 0)
        self->lobbyClear->Update();

    bool jingle = false;
    float low = Lower(self->volume, VOLUME_LOW);
    float high = Lower(self->volume, VOLUME_HIGH);
    if (self->lobbyClear != 0 && self->lobbyClear->sound != -1)
        jingle = SoundPlaying(SOUNDS, self->lobbyClear->sound) != 0;
    if (jingle && !self->faded) {
        MusicFade(SOUNDS, low, 0.1f);
        self->faded = 1;
        DebugPrint(FADE_OUT);
    } else if (!jingle && self->faded) {
        MusicFade(SOUNDS, high, 0.3f);
        self->faded = 0;
        DebugPrint(FADE_IN);
    }
}
