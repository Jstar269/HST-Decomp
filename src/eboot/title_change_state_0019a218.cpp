/* HSTMATCH module=EBOOT.BIN start=0x0019a218 end=0x0019ab34 symbol=FUN_0019a218 lang=c++ rodata=0x002c2b74 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* TitleResource::ChangeState (name from its error text): enters a state of the title screen: the start of the panel,
   the save requests, the messages about the user's name, the install and save screens, the movie and the fades. */
#include "hst/text_bank_lookup.h"
#include "hst/title_resource.h"

#pragma inline_depth(8)

#define TexturesClear FUN_00042ecc
#define ObjectHide FUN_00103628
#define SceneChange FUN_00234158
#define SaveRequest FUN_001905b8
#define SaveSelection FUN_00190744
#define SaveUserName FUN_0019083c
#define SaveStateStart FUN_00199244
#define PadReset FUN_0001dfe8
#define PadHold FUN_0001e23c
#define MoviePlaying FUN_002911c0
#define MovieStop FUN_002911cc
#define MoviePlayerInit FUN_002914c0
#define MoviePlay FUN_00291158
#define PanelSelect FUN_0010b8cc
#define GetTextBank FUN_0018c9f4
#define TextWrap FUN_00198278
#define DialogShow FUN_00115088
#define StringCopy FUN_000149a8
#define StringFormat FUN_000143b0
#define StringFromWide FUN_00045730
#define MusicFade FUN_001b3ea4
#define RendererFadeOut FUN_0006391c
#define RendererFadeIn FUN_00063b20
#define RendererFlash FUN_00063c14
#define MovieIndex FUN_0008d9ac
#define InstallStart FUN_00199e0c
#define SaveScreenStart FUN_002a4d40
#define DebugPrint FUN_0019ab34
#define TEXTURES DAT_00310fc4
#define DIALOG DAT_003415ac
#define NEXT_SCENE DAT_0034a678
#define SAVE_MENU DAT_003415d4
#define PAD DAT_002cfc8c
#define MOVIE DAT_0034a81c
#define MOVIE_PLAYER DAT_0034a818
#define TEXT_DRAW DAT_0034176c
#define SAVE_TEXT DAT_00341780
#define SAVE DAT_003415a8
#define SLOTS DAT_0034179c
#define KEPT_COURSE DAT_00341774
#define KEPT_FLAG DAT_00341778
#define RENDERER DAT_00331b84
#define SAVE_SCREEN DAT_0034b350
#define UNKNOWN_STATE DAT_002e1a84

enum { TEXT_GROUP_SAVE = 12, TEXT_GROUP_NAME = 13, BUTTON_CIRCLE = 0x2000, IDLE_FRAMES = 900, SCENE_LOBBY = 30 };

struct TextDraw;
struct Dialog;
struct SaveMenu;
struct Pad;
struct Movie {
    virtual ~Movie();
};
struct MoviePlayer;
struct Renderer;
struct SaveScreen;
struct Textures;

struct Save {
    char pad00000[0x20];
    char userName[0x86d20 - 0x20]; /* 0x20 */
    int course;             /* 0x86d20 */
};

struct TitleSaveSlot {
    char pad00[0x20];
    char *text;             /* 0x20 */
};
struct TitleSaveState {
    char pad00[0x70];
    TitleSaveSlot *slot;    /* 0x70 */
};

void *operator new(unsigned size);

extern "C" {
void TexturesClear(Textures *);
void ObjectHide(void *, int hidden);
void SceneChange(int *scene, int);
void SaveRequest(SaveMenu *, int request);
unsigned char SaveSelection(SaveMenu *);
const unsigned short *SaveUserName(SaveMenu *);
void SaveStateStart(TitleSaveState *);
void PadReset(Pad *, int buttons);
void PadHold(Pad *, int buttons, int on);
int MoviePlaying(MoviePlayer *);
void MovieStop(MoviePlayer *);
void *MoviePlayerInit(void *, int);
void MoviePlay(MoviePlayer *, int index, Movie *);
void PanelSelect(TitlePanel *, int index, int);
TextBank *GetTextBank(int bank);
const char *TextWrap(TextDraw *, const char *text, int size, char *buffer);
void DialogShow(Dialog *, int kind, const char *text, int, int);
char *StringCopy(char *, const char *);
int StringFormat(char *, const char *format, ...);
StrPair StringFromWide(const unsigned short *);
void MusicFade(float, void *);
void RendererFadeOut(float, Renderer *, int frames);
void RendererFadeIn(float, Renderer *, int frames);
void RendererFlash(float, Renderer *, int frames);
int MovieIndex(int);
void InstallStart(TitleInstall *);
void SaveScreenStart(SaveScreen *);
void DebugPrint(const char *format, ...);
extern Textures *TEXTURES;
extern Dialog *DIALOG;
extern int NEXT_SCENE;
extern SaveMenu *SAVE_MENU;
extern Pad *PAD;
extern Movie *MOVIE;
extern MoviePlayer *MOVIE_PLAYER;
extern TextDraw *TEXT_DRAW;
extern char SAVE_TEXT[];
extern Save *SAVE;
extern char SLOTS[];
extern int KEPT_COURSE;
extern bool KEPT_FLAG;
extern Renderer *RENDERER;
extern SaveScreen *SAVE_SCREEN;
extern const char UNKNOWN_STATE[];
}

inline void DeleteMovie()
{
    if (MOVIE != 0) {
        delete MOVIE;
        MOVIE = 0;
    }
}

/* Shows a message of the save group with its lines broken. */
inline void ShowSaveText(TitleResource *self, int index)
{
    const char *text = TextWrap(TEXT_DRAW, TextGet(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_SAVE, index),
                                sizeof(self->textBuffer), self->textBuffer);
    DialogShow(DIALOG, 1, text, 0, 0);
}

/* Takes the user's name from the system. */
inline void TakeUserName(TitleResource *self) { self->message = StringFromWide(SaveUserName(SAVE_MENU)); }

/* Stores the user's name, which is in the message, and asks whether it is right. */
inline void AskUserName(TitleResource *self, char *text)
{
    StringCopy(SAVE->userName, self->message.s.c_str());
    const char *name = self->message.s.c_str();
    StringFormat(text, TextGet(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_NAME, 1), name);
    self->message = StrPair(text);
    DialogShow(DIALOG, 1, self->message.s.c_str(), 0, 0);
}

extern "C" void FUN_0019a218(TitleResource *self, int state)
{
    char text[192];

    self->lastState = self->state;
    self->state = state;
    self->panel->Hide(1);
    switch (state) {
    case 0:
        TexturesClear(TEXTURES);
        ObjectHide(DIALOG, 1);
        SceneChange(&NEXT_SCENE, SCENE_LOBBY);
        break;
    case 1:
        SaveRequest(SAVE_MENU, 0);
        self->panel->Hide(1);
        break;
    case 2:
        SaveRequest(SAVE_MENU, 1);
        self->panel->Hide(1);
        break;
    case 3:
        self->frame = 0;
        self->idleFrames = IDLE_FRAMES;
        self->panel->Hide(1);
        break;
    case 4:
        PadReset(PAD, BUTTON_CIRCLE);
        PadHold(PAD, BUTTON_CIRCLE, 1);
        if (MOVIE != 0 && MoviePlaying(MOVIE_PLAYER))
            MovieStop(MOVIE_PLAYER);
        DeleteMovie();
        self->panel->Open();
        self->panel->Hide(0);
        if (self->lastState == 20)
            PanelSelect(self->panel, 2, 0);
        else
            PanelSelect(self->panel, SaveSelection(SAVE_MENU), 0);
        self->panel->Refresh();
        for (int i = 0; i < 20; i++)
            self->panel->Step();
        ObjectHide(DIALOG, 1);
        self->idleFrames = IDLE_FRAMES;
        break;
    case 5:
        SaveRequest(SAVE_MENU, 2);
        break;
    case 6:
        ShowSaveText(self, 9);
        break;
    case 7:
    case 8:
        ObjectHide(DIALOG, 1);
        self->saveState->slot->text = SAVE_TEXT;
        SaveStateStart(self->saveState);
        break;
    case 9:
        self->message = StrPair(TextGet(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_NAME, 0));
        AskUserName(self, text);
        break;
    case 10:
        TakeUserName(self);
        AskUserName(self, text);
        break;
    case 11:
        SaveRequest(SAVE_MENU, 4);
        break;
    case 12:
        SaveRequest(SAVE_MENU, 5);
        break;
    case 13:
        self->unk84 = 15;
        MusicFade(0.45f, SLOTS);
        SAVE->course = KEPT_COURSE;
        break;
    case 14:
        self->frame = 0;
        RendererFadeOut(65535.0f, RENDERER, 5);
        MusicFade(0.1f, SLOTS);
        break;
    case 15: {
        ObjectHide(self, 1);
        void *mem = operator new(72);
        if (mem != 0)
            MoviePlayerInit(mem, 0);
        MoviePlay(MOVIE_PLAYER, KEPT_FLAG ? MovieIndex(3) : MovieIndex(2), MOVIE);
        break;
    }
    case 16:
        RendererFadeIn(65535.0f, RENDERER, 8);
        self->idleFrames = IDLE_FRAMES;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        break;
    case 22:
        InstallStart(&self->install);
        break;
    case 23:
        MusicFade(0.5f, SLOTS);
        ObjectHide(&self->install, 1);
        SaveScreenStart(SAVE_SCREEN);
        break;
    case 24:
        SaveRequest(SAVE_MENU, 9);
        break;
    case 25:
        ShowSaveText(self, 31);
        break;
    case 26:
        SaveRequest(SAVE_MENU, 10);
        break;
    case 27:
        DeleteMovie();
        RendererFlash(65535.0f, RENDERER, 8);
        break;
    default:
        DebugPrint(UNKNOWN_STATE, self->state);
        break;
    }
}
