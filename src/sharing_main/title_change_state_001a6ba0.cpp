/* HSTMATCH module=hstp_trans_main.prx start=0x001a6ba0 end=0x001a7658 symbol=FUN_001a6ba0 lang=c++ rodata=0x002d3080 */
/* Reconstruction by an AI agent: port of title_change_state_0019a218.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* TitleResource::ChangeState (name from its error text): enters a state of the title screen: the start of the panel,
   the save requests, the messages about the user's name, the install and save screens, the movie and the fades. */
#define HST_TEXT_BANK_SHARING
#define HST_TITLE_SHARING
#include "hst/text_bank_lookup.h"
#include "hst/title_resource.h"

#pragma inline_depth(8)

#define TexturesClear FUN_00042fb0
#define ObjectHide FUN_00108f54
#define SceneChange FUN_00244258
#define SaveRequest FUN_0019cdc8
#define SaveUserName FUN_0019d04c
#define SaveStateStart FUN_001a5d3c
#define PadReset FUN_0001dc34
#define PadHold FUN_0001de88
#define MoviePlaying FUN_002a28c8
#define MovieStop FUN_002a28d4
#define MoviePlayerInit FUN_002a2acc
#define MoviePlay FUN_002a2860
#define PanelSelect FUN_00111aa4
#define GetTextBank FUN_001991d4
#define TextWrap FUN_001a4bcc
#define DialogShow FUN_0011fe78
#define StringCopy FUN_000149a8
#define StringFormat FUN_000143b0
#define StringFromWide FUN_00045830
#define MusicFade FUN_001c2130
#define RendererFadeOut FUN_000647e0
#define RendererFadeIn FUN_000649e4
#define RendererFlash FUN_00064ad8
#define MovieIndex FUN_0008f188
#define InstallStart FUN_001a6794
#define SaveScreenStart FUN_002b44d0
#define DebugPrint FUN_001a7658
#define ASSERT_FORMAT DAT_00389288
#define FALSE_TEXT DAT_003892b4
#define FILE_NAME DAT_003892bc
#define ASSERT(line)                                               \
    {                                                              \
        DebugPrint(ASSERT_FORMAT, FALSE_TEXT, FILE_NAME, line);    \
        for (;;) {                                                 \
        }                                                          \
    }
#define PanelSprite FUN_0011fc88
#define SpriteReset FUN_001055d8
#define SpriteRestart FUN_0011fc80
#define SpriteScale FUN_001a8688
#define SpriteMoveTo FUN_0011be94
#define MinFloat FUN_001a86fc
#define SoundPlay FUN_001bfc3c
#define LAST_OPEN_FRAME DAT_00389254
#define TEXTURES DAT_003ba2c4
#define DIALOG DAT_003ea8ec
#define NEXT_SCENE DAT_003f39a8
#define SAVE_MENU DAT_003ea914
#define PAD DAT_003751d4
#define MOVIE DAT_003f3b4c
#define MOVIE_PLAYER DAT_003f3b48
#define TEXT_DRAW DAT_003eaaac
#define SAVE_TEXT DAT_003eaabc
#define SAVE DAT_003ea8e8
#define SLOTS DAT_003eaad8
#define KEPT_COURSE DAT_003eaab4
#define KEPT_FLAG DAT_003eaab8
#define RENDERER DAT_003daec4
#define SAVE_SCREEN DAT_003f469c
#define UNKNOWN_STATE DAT_003892c8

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
struct Sprite;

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
Sprite *PanelSprite(TitlePanel *, int index);
void SpriteReset(Sprite *);
void SpriteRestart(Sprite *);
void SpriteScale(float x, float y, Sprite *);
void SpriteMoveTo(Sprite *, short x, short y);
const float *MinFloat(const float *, const float *);
void SoundPlay(void *, int sound);
extern const float LAST_OPEN_FRAME;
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
extern const char ASSERT_FORMAT[], FALSE_TEXT[], FILE_NAME[], UNKNOWN_STATE[];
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

/* The picture starts 28 times as large and has its own size after 27 frames. */
inline float OpenScale(float frame) { return 28.0f - *MinFloat(&LAST_OPEN_FRAME, &frame); }

/* One step of the opening of the panel: its picture shrinks to its own size and moves to its place. */
inline void OpenPanelStep(TitlePanel *panel)
{
    SpriteRestart(PanelSprite(panel, 6));
    float scale = OpenScale(panel->openFrames);
    SpriteReset(PanelSprite(panel, 6));
    SpriteScale(scale, scale, PanelSprite(panel, 6));
    SpriteMoveTo(PanelSprite(panel, 6), 288.0f - panel->x + 24.0f * (scale - 1.0f),
                 128.0f - panel->y - 68.0f * (scale - 1.0f));
    if (++panel->openFrames == 33)
        SoundPlay(SLOTS, 13);
}

extern "C" void FUN_001a6ba0(TitleResource *self, int state)
{
    char text[192];

    self->lastState = self->state;
    self->state = state;
    OpenPanelStep(self->panel);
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
        PanelSelect(self->panel, 0, 0);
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
        ASSERT(1507);
        break;
    case 18:
        ASSERT(1519);
        break;
    case 19:
        ASSERT(1528);
        break;
    case 20:
        ASSERT(1539);
        break;
    case 21:
        ASSERT(1550);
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
