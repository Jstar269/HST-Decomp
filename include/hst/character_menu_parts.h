/* What the two updates of the character select menu share (0x00171714 with its twin 0x0017da40, and 0x001755b8 with its
   twin 0x001819fc): the objects around the menu, the functions they call and the small steps in common. C++ only. */
#ifndef HST_CHARACTER_MENU_PARTS_H
#define HST_CHARACTER_MENU_PARTS_H

#include "hst/character_menu.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same names have other addresses there. */
#ifdef HST_SHARING_MAIN
#define MenuClear FUN_0017b6a8
#define MenuEnter FUN_0017d1d4
#define MenuFixedPair FUN_0017c6e8
#define ListSetCursor FUN_0017f918
#define ListScroll FUN_0017c8a4
#define MenuShowItem FUN_0017f75c
#define MenuShowRandom FUN_0017f844
#define MenuStoreOutfit FUN_0017c590
#define MenuStoreBonus FUN_0017bfe0
#define MenuResetModes FUN_001808f4
#define MenuLeaveRoom FUN_00181960
#define OutfitOpen FUN_0017c2b4
#define OutfitColumns FUN_00185c10
#define OutfitRows FUN_00185c54
#define ViewOpenList FUN_0018dcf4
#define ViewCloseList FUN_0018e070
#define ViewClear FUN_0018c9a8
#define ViewSetCharacter FUN_0018e2ec
#define ViewOpenItems FUN_0018eb74
#define ViewSelect FUN_00190fd0
#define ViewShowBonus FUN_00192ac4
#define ViewHidePage FUN_00193708
#define ViewHideKeys FUN_001939b8
#define ViewHideCursor FUN_001939cc
#define ViewShowDialog FUN_001939e0
#define CardUpdate FUN_0018afb0
#define CardOpen FUN_0018b018
#define PreviewHide FUN_001896a8
#define PreviewSetAlpha FUN_0018a380
#define PreviewSetTurn FUN_0018a544
#define PreviewLoad FUN_0018a54c
#define PreviewStart FUN_0018a620
#define PreviewReset FUN_0018a628
#define MusicIsOwn FUN_00178160
#define NextSceneStart FUN_0017803c
#define NextSceneSilent FUN_001781f0
#define ResultStore FUN_00177f64
#define FadeIn FUN_000646f4
#define FadeOut FUN_00064bcc
#define MovieIsPlaying FUN_002a4a08
#define MovieFadeIn FUN_002a47a0
#define PlaySound FUN_001bfc3c
#define StopSound FUN_001c0018
#define PlayVoice FUN_001c0ce8
#define PlayMusic FUN_001c1f44
#define MusicFade FUN_001c2130
#define DialogHide FUN_00108f54
#define DialogAsk FUN_0011e940
#define DialogSelect FUN_0011e950
#define DialogShow FUN_0011fe30
#define DialogDone FUN_001204dc
#define DialogCancelled FUN_00120568
#define DialogAnswer FUN_001205f0
#define CursorSelect FUN_00111aa4
#define GetText FUN_0020d1e0
#define StringFormat FUN_000143b0
#define StringCopy FUN_000149a8
#define SaveRequest FUN_0019cdc8
#define SaveIsIdle FUN_0019cf34
#define PadPressed FUN_0020c850
#define PadEnable FUN_0020c8c4
#define PartnerState FUN_0020d694
#define PartnerReady FUN_0020dbac
#define NetIsUp FUN_0020dd24
#define NetRestart FUN_0020dd74
#define NetLeave FUN_000be4b4
#define RoomCancel FUN_00292408
#define RoomAnswer FUN_00297224
#define HostName FUN_001d0034
#define LevelIndex FUN_0025df78
#define OutfitData FUN_000dba70
#define OutfitDataEnd FUN_000dbb20
#define OutfitDataBonus FUN_000dbf2c
#define OutfitDataSet FUN_00212e50
#define DIALOG DAT_003ea8ec
#define SCENE DAT_003f39a8
#define RENDERER DAT_003daec4
#define MOVIE DAT_003f3b50
#define SOUNDS DAT_003eaad8
#define ROOM_MENU DAT_003e1a08
#define NET_GAME DAT_003e1e04
#define SAVE_MENU DAT_003ea914
#define MENU_SETTINGS DAT_003ea858
#define LEVELS DAT_003f3aac
#define TeamGet FUN_00177328
#define TeamSet FUN_0017788c
#else
#define MenuClear FUN_0016f45c
#define MenuEnter FUN_00170f08
#define MenuFixedPair FUN_0017049c
#define ListSetCursor FUN_0017358c
#define ListScroll FUN_00170658
#define MenuShowItem FUN_001733d0
#define MenuShowRandom FUN_001734b8
#define MenuStoreOutfit FUN_00170344
#define MenuStoreBonus FUN_0016fd94
#define MenuResetModes FUN_001744b0
#define MenuLeaveRoom FUN_0017551c
#define OutfitOpen FUN_00170068
#define OutfitColumns FUN_0017951c
#define OutfitRows FUN_00179560
#define ViewOpenList FUN_00181600
#define ViewCloseList FUN_0018197c
#define ViewClear FUN_001802b4
#define ViewSetCharacter FUN_00181bf8
#define ViewOpenItems FUN_00182480
#define ViewSelect FUN_00184884
#define ViewShowBonus FUN_00186378
#define ViewHidePage FUN_00186fbc
#define ViewHideKeys FUN_0018726c
#define ViewHideCursor FUN_00187280
#define ViewShowDialog FUN_00187294
#define CardUpdate FUN_0017e8bc
#define CardOpen FUN_0017e924
#define PreviewHide FUN_0017cfb4
#define PreviewSetAlpha FUN_0017dc8c
#define PreviewSetTurn FUN_0017de50
#define PreviewLoad FUN_0017de58
#define PreviewStart FUN_0017df2c
#define PreviewReset FUN_0017df34
#define MusicIsOwn FUN_0016bee8
#define NextSceneStart FUN_0016bdc4
#define NextSceneSilent FUN_0016bf78
#define ResultStore FUN_0016bcec
#define FadeIn FUN_00063830
#define FadeOut FUN_00063d08
#define MovieIsPlaying FUN_002933fc
#define MovieFadeIn FUN_00293194
#define PlaySound FUN_001b1c44
#define StopSound FUN_001b1f84
#define PlayVoice FUN_001b2bb8
#define PlayMusic FUN_001b3ce8
#define MusicFade FUN_001b3ea4
#define DialogHide FUN_00103628
#define DialogAsk FUN_00114168
#define DialogSelect FUN_00114178
#define DialogShow FUN_00115040
#define DialogDone FUN_001155c0
#define DialogCancelled FUN_0011564c
#define DialogAnswer FUN_001156d4
#define CursorSelect FUN_0010b8cc
#define GetText FUN_001fea10
#define StringFormat FUN_000143b0
#define StringCopy FUN_000149a8
#define SaveRequest FUN_001905b8
#define SaveIsIdle FUN_00190724
#define PadPressed FUN_001fe080
#define PadEnable FUN_001fe0f4
#define PartnerState FUN_001feec4
#define PartnerReady FUN_001ff3dc
#define NetIsUp FUN_001ff554
#define NetRestart FUN_001ff5a4
#define NetLeave FUN_000bb06c
#define RoomCancel FUN_00281090
#define RoomAnswer FUN_00285c14
#define HostName FUN_001c1e20
#define LevelIndex FUN_0024dd40
#define OutfitData FUN_000d7d80
#define OutfitDataEnd FUN_000d7e30
#define OutfitDataBonus FUN_000d8160
#define OutfitDataSet FUN_002045e8
#define DIALOG DAT_003415ac
#define SCENE DAT_0034a678
#define RENDERER DAT_00331b84
#define MOVIE DAT_0034a820
#define SOUNDS DAT_0034179c
#define ROOM_MENU DAT_003386c8
#define NET_GAME DAT_00338ac4
#define SAVE_MENU DAT_003415d4
#define MENU_SETTINGS DAT_00341518
#define LEVELS DAT_0034a77c
#define TeamGet FUN_0016b164
#define TeamSet FUN_0016b6c8
#endif

/* The states; those without a role keep their number. */
enum {
    STATE_1 = 1, STATE_NOTICE = 3, STATE_SELECT = 4, STATE_ITEMS_READY = 5, STATE_6 = 6, STATE_7, STATE_CHOSEN,
    STATE_TURN_LIST = 10, STATE_LIST_TURNED, STATE_TURN_ITEMS, STATE_ITEMS_TURNED, STATE_OUTFIT, STATE_OUTFIT_READY,
    STATE_OPEN_OUTFIT, STATE_LOAD_PREVIEW, STATE_PREVIEW_LOADED, STATE_ASK_STORE, STATE_ASK_DONE, STATE_ASK_RESET,
    STATE_SAVING, STATE_OPEN, STATE_WAIT_NET, STATE_ROOM_WAIT, STATE_ROOM_ASK, STATE_ROOM_LEFT, STATE_28, STATE_READY_WAIT,
    STATE_ASK_LEAVE, STATE_LEAVE_WAIT, STATE_PARTNER_WAIT, STATE_PARTNER_CANCEL, STATE_ASK_QUIT, STATE_FADE_IN,
    STATE_FADE_DONE, STATE_FADE_NEXT, STATE_38, STATE_FADE_LEAVE, STATE_ITEMS_OPEN, STATE_LIST_OPEN, STATE_END
};
enum { SCENE_LOBBY = 3, SCENE_OUTFIT = 36, SCENE_41 = 41, SCENE_48 = 48, SCENE_55 = 55, SCENE_56 = 56 };
enum { TEXT_BANK_DIALOG = 17, CHARACTERS = 15 };
enum { PAD_UP = 0x10, PAD_RIGHT = 0x20, PAD_DOWN = 0x40, PAD_LEFT = 0x80, PAD_SHOULDERS = 0x300 };

struct FadeColor {
    int r, g, b, a;
    FadeColor() : r(0), g(0), b(0), a(0) {}
} __attribute__((aligned(16)));

struct Renderer {
    char pad00[0xc];
    float fade;                     /* 0x0c */
    char pad10[0x52 - 0x10];
    unsigned char fading;           /* 0x52 */
};

struct Movie {
    char pad00[8];
    float fade;                     /* 0x08 */
};

struct Sprite {
    char pad00[0xe];
    unsigned short flags;           /* 0x0e */
    char pad10[0x60 - 0x10];
    float x;                        /* 0x60 */
    float y;                        /* 0x64 */
};

struct SpriteSet {
    char pad00[0x10];
    Sprite **sprites;               /* 0x10 */
    int count;                      /* 0x14 */
    int GetSpriteNum() const { return count; }
    Sprite *GetSprite(int sprite_index)
    {
        ASSERT(sprite_index >= 0 && sprite_index < GetSpriteNum(), SPRITE_INDEX_TEXT, SPRITE_FILE, 1019);
        return sprites[sprite_index];
    }
};

struct CursorPanel;

struct Dialog {
    char pad00[4];
    Sprite **sprites;               /* 0x04 */
    char pad08[0x54 - 8];
    SpriteSet *set;                 /* 0x54 */
    CursorPanel **buttons;          /* 0x58 */
    char pad5c[0x74 - 0x5c];
    float scaleX;                   /* 0x74 */
    float scaleY;                   /* 0x78 */
    void SetScale(float s) { scaleX = s; scaleY = s; }
    void SetPos(float x, float y) { sprites[0]->x = x; sprites[0]->y = y; }
};

struct NetGame {
    char pad00[0x178];
    unsigned char isHost;           /* 0x178 */
};

/* A character on its way into the room; the state is written behind the first of the two. */
struct RoomPlayer {
    char data[0xf4];
    int state;                      /* 0x0f4 */
    char padf8[0x458 - 0xf8];
};

struct AdhocRoom {
    char pad0000;
    unsigned char open;             /* 0x0001 */
    char pad0002[0x2390 - 2];
    RoomPlayer players[2];          /* 0x2390 */
    char pad2c40[0x31a5 - 0x2c40];
    unsigned char closed;           /* 0x31a5 */
    char pad31a6[0x34d0 - 0x31a6];
    int request;                    /* 0x34d0 */
};

struct RoomMenu {
    char pad00[0x40];
    AdhocRoom *room;                /* 0x40 */
};

/* What the other player sent last. */
struct Partner {
    char pad000[0x3a8];
    unsigned char valid;            /* 0x3a8 */
    char pad3a9[3];
    int scene;                      /* 0x3ac */
    char pad3b0[8];
    int state;                      /* 0x3b8 */
    int frames;                     /* 0x3bc */
    char pad3c0[0x450 - 0x3c0];
    int kind;                       /* 0x450 */
};

struct MenuSettings {
    char pad000[0x304];
    int fadeFrames;                 /* 0x304 */
};

/* What an outfit does to a character. */
struct OutfitRecord {
    char data[200];
};

struct SaveMenu;

extern "C" {
void MenuClear(CharacterMenu *);
void MenuEnter(CharacterMenu *);
void MenuFixedPair(CharacterMenu *, int first);
void ListSetCursor(CharacterMenu *, int id);
void ListScroll(CharacterMenu *, int id);
void MenuShowItem(CharacterMenu *, MenuList *, int id);
void MenuShowRandom(CharacterMenu *);
void MenuStoreOutfit(CharacterMenu *, int own);
void MenuStoreBonus(CharacterMenu *);
void MenuResetModes(CharacterMenu *);
void MenuLeaveRoom(CharacterMenu *);
void OutfitOpen(CharacterMenu *);
int OutfitColumns(CharacterMenu *, int tab);
int OutfitRows(CharacterMenu *, int tab);
void ViewOpenList(MenuView *, MenuList *, int id, int, unsigned char entered);
void ViewCloseList(MenuView *, MenuList *, int id, unsigned char entered, int);
void ViewClear(MenuView *);
void ViewSetCharacter(MenuView *, int id);
void ViewOpenItems(MenuView *, int tab, int column, int row, int top, int cursor, int columns, int rows, int);
void ViewSelect(MenuView *, int id, int);
void ViewShowBonus(MenuView *, int id);
void ViewHidePage(MenuView *, int hidden);
void ViewHideKeys(MenuView *, int hidden);
void ViewHideCursor(MenuView *, int hidden);
void ViewShowDialog(MenuView *, int shown);
void CardUpdate(MenuCard *, char *data);
void CardOpen(MenuCard *, char *data);
void PreviewHide(MenuPreview *, int hidden);
void PreviewSetAlpha(MenuPreview *, float alpha);
void PreviewSetTurn(MenuPreview *, float turn);
void PreviewLoad(MenuPreview *, int id, int costume);
void PreviewStart(MenuPreview *);
void PreviewReset(MenuPreview *);
int MusicIsOwn();
void NextSceneStart(int state);
int NextSceneSilent(int);
void ResultStore(int result);
void FadeIn(float, float, Renderer *, const FadeColor &, const FadeColor &, int frames, int, int);
void FadeOut(Renderer *, int frames, float from, float to);
int MovieIsPlaying(Movie *);
void MovieFadeIn(float, Movie *);
int PlaySound(char *, int sound);
void StopSound(char *, int *handle);
int PlayVoice(char *, int voice);
void PlayMusic(char *, int music);
void MusicFade(char *, float seconds);
void DialogHide(Dialog *, int hidden);
void DialogAsk(Dialog *, int kind, const char *text, int, int);
void DialogSelect(Dialog *, int kind, const char *text, int button);
void DialogShow(Dialog *, int kind, const char *text, int, int);
int DialogDone(Dialog *);
int DialogCancelled(Dialog *);
int DialogAnswer(Dialog *);
void CursorSelect(CursorPanel *, int item, int);
const char *GetText(int bank, int group, int index);
int StringFormat(char *, const char *format, ...);
char *StringCopy(char *, const char *);
void SaveRequest(SaveMenu *, int request);
int SaveIsIdle(SaveMenu *);
unsigned char PadPressed(unsigned *repeat, unsigned buttons, unsigned blocked);
void PadEnable(int);
Partner *PartnerState();
int PartnerReady(int);
int NetIsUp();
void NetRestart();
void NetLeave(NetGame *);
void RoomCancel(AdhocRoom *);
int RoomAnswer(AdhocRoom *, int accepted);
const char *HostName();
int LevelIndex(void *levels, float level);
void OutfitData(OutfitRecord *);
void OutfitDataEnd(OutfitRecord *, int);
void OutfitDataBonus(OutfitRecord *, int *bonus);
void OutfitDataSet(OutfitRecord *, int id, int racket, int shoes, int wear, int extra, int voice, int level, int);
int TeamGet();
void TeamSet(int id);
extern Dialog *DIALOG;
extern int SCENE;
extern Renderer *RENDERER;
extern Movie *MOVIE;
extern char SOUNDS[];
extern RoomMenu *ROOM_MENU;
extern NetGame *NET_GAME;
extern SaveMenu *SAVE_MENU;
extern MenuSettings *MENU_SETTINGS;
extern void *LEVELS;
}

static inline int CountItems(CharacterMenu *self)
{
    int n = 0;
    for (int g = 0; g < self->teamList.groups.size; g++)
        n += self->teamList.groups[g].Size();
    return n;
}

/* Position of a character in the list on show. Matching idiom: `list` is self->shown; the size of a row is read through
   the one and the row through the other, so that the list is loaded twice. */
static inline MenuPos FindPos(CharacterMenu *self, MenuList *list, int id)
{
    unsigned idx = POS_NONE, grp = POS_NONE;
    for (int g = 0; g < list->groups.Size(); g++) {
        for (int i = 0; i < self->shown->groups[g].Size(); i++) {
            if (list->groups[g][i]->id == id) {
                idx = i;
                grp = g;
                goto done;
            }
        }
    }
done:
    return MenuPos(idx, grp);
}

/* Unit scale, centred on the 480x272 screen. */
static inline void ResetDialog()
{
    if (DIALOG) {
        DIALOG->SetScale(1.0f);
        DIALOG->SetPos(240.0f, 136.0f);
    }
}

static inline void RestoreDialog(CharacterMenu *self)
{
    if (DIALOG && (DIALOG->set->GetSprite(0)->flags & 3) == 0) {
        DialogHide(DIALOG, 1);
        ResetDialog();
        ViewShowDialog(self->view, 1);
    }
}

static inline bool FadeIsDone()
{
    bool done = true;
    if (RENDERER->fade != 0.0f)
        done = false;
    if (MOVIE && MOVIE->fade != 0.0f)
        done = false;
    return done;
}

/* Shows the list of the team or the player's own list and puts the cursor on the character. */
static inline void OpenList(CharacterMenu *self, int first)
{
    if (self->teamPlay) {
        int id = self->GetCharacter();
        for (int i = 0; i < CountItems(self); i++) {
            MenuItem *item = self->teamList.items[i];
            if (item->id == id)
                item->selected = 1;
            else
                item->selected = 0;
        }
        self->entered = 1;
        self->shown = &self->teamList;
        self->SetShown = TeamSet;
        self->GetShown = TeamGet;
        self->shownCursor = self->teamCursor;
        ListSetCursor(self, self->GetShown());
        ListScroll(self, self->GetShown());
        if (self->GetShown() == CHARACTER_RANDOM)
            MenuShowRandom(self);
        else
            RestoreDialog(self);
    } else if (self->fixedPair) {
        MenuFixedPair(self, first);
    } else {
        self->entered = 0;
        self->shown = &self->list;
        self->SetShown = self->SetCharacter;
        self->GetShown = self->GetCharacter;
        self->shownCursor = self->cursor;
        ListSetCursor(self, self->GetShown());
        ListScroll(self, self->GetShown());
    }
}

static inline void ShowList(CharacterMenu *self)
{
    MenuList *list = self->shown;
    ViewOpenList(self->view, list, self->GetShown(), 1, self->entered);
}
static inline void CloseList(CharacterMenu *self, int turn)
{
    MenuList *list = self->shown;
    ViewCloseList(self->view, list, self->GetShown(), self->entered, turn);
}
static inline void ShowItem(CharacterMenu *self)
{
    MenuList *list = self->shown;
    MenuShowItem(self, list, self->GetShown());
}

static inline void FadeScreen(const MenuSettings *settings) { FadeOut(RENDERER, settings->fadeFrames, 65535.0f, -1.0f); }

/* Fades the menu out before the match or the lobby. */
static inline void FadeMenu(CharacterMenu *self)
{
    FadeScreen(MENU_SETTINGS);
    self->frame = 0;
    self->nextState = STATE_LIST_OPEN;
}
static inline void FadeMenuMusic()
{
    if (SCENE != SCENE_OUTFIT)
        MusicFade(SOUNDS, (float)MENU_SETTINGS->fadeFrames / 30.0f);
}

static inline void FadeMusic(int leaving)
{
    if ((unsigned char)NextSceneSilent(leaving))
        MusicFade(SOUNDS, 1.0f / 3.0f);
    else if (SCENE == SCENE_LOBBY)
        MusicFade(SOUNDS, 1.0f / 3.0f);
}

/* Goes on to the next scene. */
static inline void GoOn(CharacterMenu *self)
{
    self->nextState = STATE_FADE_NEXT;
    NextSceneStart(STATE_FADE_NEXT);
    FadeMusic(0);
    PadEnable(1);
    DialogHide(DIALOG, 1);
}

static inline void StopFade(Renderer *renderer)
{
    renderer->fade = 0.0f;
    renderer->fading = 0;
}

static inline bool HostIsGone()
{
    if (NetIsUp() && NET_GAME->isHost) {
        AdhocRoom *room = ROOM_MENU->room;
        if (room->open && !room->closed)
            return true;
    }
    return false;
}

static inline void ShowHostGone(CharacterMenu *self)
{
    self->nextState = STATE_ROOM_LEFT;
    StringFormat(self->message, GetText(TEXT_BANK_DIALOG, 16, 14), self->hostName);
    DialogShow(DIALOG, 0, self->message, 0, 0);
}

/* The other player waits in one of the two scenes that follow. */
static inline bool PartnerIsReady(CharacterMenu *self)
{
    bool ready = false;
    if (self->hasPartner) {
        Partner *partner = PartnerState();
        switch (partner->scene) {
        case SCENE_41:
        case SCENE_48:
            if (partner->state != 1 && partner->state != 0 && partner->state < 27 && partner->frames > 30)
                ready = true;
            break;
        }
    }
    return ready;
}

/* Works out the bonus of the outfit and plays the sound when all five parts have one. */
static inline int ShownVoice(CharacterMenu *self, int id)
{
    if (id != CHARACTER_RANDOM && id != CHARACTER_EMPTY)
        return self->GetVoice(id);
    return 0;
}

static inline void UpdateBonus(CharacterMenu *self)
{
    int id = self->GetShown();
    int voice = ShownVoice(self, id);
    unsigned short *outfit = self->outfit;
    int level = LevelIndex(LEVELS, self->GetAbility(id)->level);
    OutfitRecord record;
    OutfitData(&record);
    OutfitDataSet(&record, id, outfit[0], outfit[1], outfit[2], outfit[3], voice, level, 0);
    OutfitDataBonus(&record, self->bonus);
    int total = 0;
    total += self->bonus[0];
    total += self->bonus[1];
    total += self->bonus[2];
    total += self->bonus[3];
    total += self->bonus[4];
    if (total >= 5) {
        if (self->bonusSound >= 0)
            StopSound(SOUNDS, &self->bonusSound);
        self->bonusSound = PlayVoice(SOUNDS, 88);
    }
    OutfitDataEnd(&record, -1);
}

static inline void ResetPreview(CharacterMenu *self)
{
    PreviewSetAlpha(self->preview, 1.0f);
    PreviewSetTurn(self->preview, 0.0f);
    self->preview->unk40 = 0;
    PreviewReset(self->preview);
}

#endif
