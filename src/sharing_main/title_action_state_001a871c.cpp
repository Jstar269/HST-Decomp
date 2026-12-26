/* HSTMATCH module=hstp_trans_main.prx start=0x001a871c end=0x001a9088 symbol=FUN_001a871c lang=c++ rodata=0x002d30f0 */
/* Reconstruction by an AI agent: port of title_action_state_0019b490.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* TitleResource::ActionState (name from its error text): one frame of the current state of the title screen: voices of
   the start, the choice of the panel, the answers of the save questions, the movie and the way to the next scene. */
#define HST_TEXT_BANK_SHARING
#define HST_TITLE_SHARING
#include "hst/pad_state.h"
#include "hst/title_resource.h"

#define ChangeState FUN_001a6ba0
#define ObjectUpdate FUN_00108a2c
#define ObjectHide FUN_00108f54
#define TexturesClear FUN_00042fb0
#define SceneChange FUN_00244258
#define RandomBelow FUN_001aa810
#define SaveReady FUN_0019cf34
#define SaveExists FUN_0019cf48
#define SaveSelection FUN_0019cf54
#define SaveNeedsQuestion FUN_0019cf60
#define SaveUserName FUN_0019d04c
#define DialogClosed FUN_001204dc
#define DialogAnswer FUN_001205f0
#define IsBlankName FUN_002bd54c
#define MoviePlaying FUN_002a28c8
#define MovieStop FUN_002a28d4
#define VoicePlay FUN_001c0ce8
#define VoiceSetVolume FUN_001c0214
#define SoundPlay FUN_001bfc3c
#define MusicStart FUN_001c1f44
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
#define TEXTURES DAT_003ba2c4
#define DIALOG DAT_003ea8ec
#define NEXT_SCENE DAT_003f39a8
#define SAVE_MENU DAT_003ea914
#define PAD DAT_003751d4
#define MOVIE_PLAYER DAT_003f3b48
#define SAVE_BUSY DAT_003eaab1
#define SLOTS DAT_003eaad8
#define RENDERER DAT_003daec4
#define SAVE_SCREEN DAT_003f469c
#define VOICES DAT_002d302c
#define VOICE_COUNT DAT_002d307c
#define VOICES_AT_ONCE DAT_00389284
#define UNKNOWN_STATE DAT_00389300

enum { IDLE_FRAMES = 900, SCENE_LOBBY = 30, TITLE_VOICES = 20, NAME_ENTERED = 2 };

struct Tag {};
struct Dialog;
struct SaveMenu;
struct MoviePlayer;
struct Textures;

struct Renderer {
    char pad00[0xc];
    float fade;             /* 0x0c */
    char pad10[0x52 - 0x10];
    bool fading;            /* 0x52 */

    bool IsFadeOver() const { return fade == 0.0f; }
    void StopFade()
    {
        fade = 0.0f;
        fading = false;
    }
};

struct SaveScreen {
    char pad000[0x5d0];
    int busy;               /* 0x5d0 */
};

struct TitleSaveSlot {
    char pad00[0x2c];
    int result;             /* 0x2c */
};
struct TitleSaveState {
    char pad00[0x70];
    TitleSaveSlot *slot;    /* 0x70 */
};

extern "C" {
void ChangeState(TitleResource *, int state);
void ObjectUpdate(TitleResource *);
void ObjectHide(void *, int hidden);
void TexturesClear(Textures *);
void SceneChange(int *scene, int);
unsigned RandomBelow(void *, unsigned n);
bool SaveReady(SaveMenu *);
unsigned char SaveExists(SaveMenu *);
unsigned char SaveSelection(SaveMenu *);
unsigned char SaveNeedsQuestion(SaveMenu *);
const unsigned short *SaveUserName(SaveMenu *);
int DialogClosed(Dialog *);
int DialogAnswer(Dialog *);
int IsBlankName(const unsigned short *);
int MoviePlaying(MoviePlayer *);
void MovieStop(MoviePlayer *);
int VoicePlay(void *, int cue);
int VoiceSetVolume(void *, float volume, int *handle);
void SoundPlay(void *, int sound);
void MusicStart(void *, int);
void DebugPrint(const char *format, ...);
extern Textures *TEXTURES;
extern Dialog *DIALOG;
extern int NEXT_SCENE;
extern SaveMenu *SAVE_MENU;
extern PadState *PAD;
extern MoviePlayer *MOVIE_PLAYER;
extern bool SAVE_BUSY;
extern char SLOTS[];
extern Renderer *RENDERER;
extern SaveScreen *SAVE_SCREEN;
extern const int VOICES[];
extern const int VOICE_COUNT;
extern int VOICES_AT_ONCE;
extern const char ASSERT_FORMAT[], FALSE_TEXT[], FILE_NAME[], UNKNOWN_STATE[];
}

struct RandomSource {
    char unk0;
    RandomSource() : unk0(0) {}
    unsigned operator()(unsigned n) { return RandomBelow(this, n); }
};

template <class T> inline void Swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class It> inline void random_shuffle(It first, It last)
{
    int n = last - first;
    if (n > 1) {
        for (; first < last - 1; ++first, --n)
            Swap(*first, *(first + RandomSource()(n)));
    }
}

template <class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }

/* Some voices of the players call out together, the later ones more quietly. */
inline void PlayVoices()
{
    int order[TITLE_VOICES];
    for (int i = 0; i < TITLE_VOICES; i++)
        order[i] = i;
    int *first = order;
    int *last = order + TITLE_VOICES;
    random_shuffle(first, last);
    int count = Min((const int &)VOICES_AT_ONCE, VOICE_COUNT);
    for (int i = 0; i < count; i++) {
        int handle = VoicePlay(SLOTS, VOICES[order[i]]);
        VoiceSetVolume(SLOTS, 0.65f * (0.25f - 0.5f * (0.5f * i)), &handle);
    }
}

/* The time until the movie starts again as long as a button is held. */
inline void CheckIdle(TitleResource *self)
{
    PadState *pad = PAD;
    if (pad->byte88.st3 == 0 || pad->byte88.st0 == 0 || pad->byte8a.st0 == 0 || pad->byte8a.st1 == 0
        || pad->byte89.st0 == 0 || pad->byte89.st1 == 0 || pad->byte89.st2 == 0 || pad->byte89.st3 == 0
        || pad->byte8b.st0 == 0 || pad->byte8b.st1 == 0 || pad->byte8b.st2 == 0 || pad->byte8b.st3 == 0
        || pad->byte8c.st0 == 0 || pad->byte8c.st1 == 0 || pad->byte8c.st2 == 0 || pad->byte8c.st3 == 0)
        self->idleFrames = IDLE_FRAMES;
}

inline bool IsCrossPressed() { return !PAD->byte8b.st2; }

extern "C" void FUN_001a871c(TitleResource *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
    case 2:
        if (SaveReady(SAVE_MENU))
            ChangeState(self, 3);
        ObjectUpdate(self);
        break;
    case 3:
        if (self->frame == 5)
            PlayVoices();
        if (self->frame > 30)
            ChangeState(self, 4);
        break;
    case 4:
        if (self->panel->phase >= 2) {
            self->idleFrames = IDLE_FRAMES;
            ChangeState(self, 13);
        }
        ObjectUpdate(self);
        CheckIdle(self);
        if (self->lastState == 20 && self->frame == 15)
            MusicStart(SLOTS, 0);
        break;
    case 5:
        if (SaveReady(SAVE_MENU)) {
            if (SaveSelection(SAVE_MENU))
                ChangeState(self, 6);
            else
                ChangeState(self, 24);
        }
        break;
    case 6:
        if (DialogClosed(DIALOG)) {
            if (DialogAnswer(DIALOG) == 0)
                ChangeState(self, 24);
            else
                ChangeState(self, 4);
        }
        break;
    case 7:
    case 8:
        if (!SAVE_BUSY) {
            if (self->saveState->slot->result != NAME_ENTERED)
                ChangeState(self, 4);
            else if (*SaveUserName(SAVE_MENU) == 0 || IsBlankName(SaveUserName(SAVE_MENU)))
                ChangeState(self, 9);
            else
                ChangeState(self, 10);
        }
        break;
    case 9:
    case 10:
        if (DialogClosed(DIALOG)) {
            if (DialogAnswer(DIALOG) == 0)
                ChangeState(self, 11);
            else
                ChangeState(self, 8);
        }
        break;
    case 11:
        if (SaveReady(SAVE_MENU)) {
            ChangeState(self, 13);
        }
        ObjectUpdate(self);
        break;
    case 12:
        if (SaveReady(SAVE_MENU)) {
            if (SaveExists(SAVE_MENU))
                ChangeState(self, 13);
            else
                ChangeState(self, 4);
        }
        ObjectUpdate(self);
        break;
    case 13:
        if (self->unk84-- <= 0) {
            TexturesClear(TEXTURES);
            ObjectHide(DIALOG, 1);
            SceneChange(&NEXT_SCENE, SCENE_LOBBY);
        }
        break;
    case 14:
        if (self->frame >= 6)
            ChangeState(self, 15);
        break;
    case 15:
        RENDERER->StopFade();
        if (PAD->byte8b.st1 == 0 || PAD->byte8b.st2 == 0 || PAD->byte88.st3 == 0 || !MoviePlaying(MOVIE_PLAYER)) {
            MovieStop(MOVIE_PLAYER);
            ChangeState(self, 16);
        }
        break;
    case 16:
        if (RENDERER->IsFadeOver()) {
            RENDERER->StopFade();
            ChangeState(self, 27);
        }
        break;
    case 17:
        ASSERT(1842);
        break;
    case 18:
        ASSERT(1904);
        break;
    case 19:
        ASSERT(1921);
        break;
    case 22:
        if (IsCrossPressed()) {
            SoundPlay(SLOTS, 4);
            ChangeState(self, 13);
        } else if (self->install.question->closed) {
            if (self->install.question->answer == 0) {
                SoundPlay(SLOTS, 3);
                ChangeState(self, 23);
            } else {
                SoundPlay(SLOTS, 4);
                ChangeState(self, 13);
            }
            break;
        }
        self->install.Update();
        break;
    case 23:
        self->install.Update();
        if (SAVE_SCREEN->busy == 0)
            ChangeState(self, 13);
        break;
    case 24:
        if (SaveReady(SAVE_MENU)) {
            if (SaveNeedsQuestion(SAVE_MENU))
                ChangeState(self, 25);
            else
                ChangeState(self, 7);
        }
        break;
    case 25:
        if (DialogClosed(DIALOG)) {
            ObjectHide(DIALOG, 1);
            if (DialogAnswer(DIALOG) == 0)
                ChangeState(self, 26);
            else
                ChangeState(self, 7);
        }
        break;
    case 26:
        if (SaveReady(SAVE_MENU))
            ChangeState(self, 22);
        break;
    case 27:
        if (RENDERER->IsFadeOver()) {
            RENDERER->StopFade();
            MusicStart(SLOTS, 0);
            ChangeState(self, 4);
        }
        break;
    default:
        DebugPrint(UNKNOWN_STATE, self->state);
        break;
    }
}
