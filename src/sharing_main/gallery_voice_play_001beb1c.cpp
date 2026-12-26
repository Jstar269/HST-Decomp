/* HSTMATCH module=hstp_trans_main.prx start=0x001beb1c end=0x001bee24 symbol=FUN_001beb1c lang=c++ */
/* Reconstruction by an AI agent: port of gallery_voice_play_001b10b0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct SoundPlayer;

enum {
    VOICE_NUM = 208,
    SOUNDS = 474, LAST_SOUND = 473,
    CUE_COURT = 92, CUE_CALL = 174, CUE_CALL_ALT = 175, CUE_COUNT = 180, CUE_FACE = 362, CUE_CHEER = 378, CUE_GASP = 458,
    SETTING_ALT_CALL = 8
};

extern "C" int FUN_00063a28(SoundPlayer *, const char *name, int);

struct Cue {
    int sound;
    unsigned char count;
    char pad05[3];
    const char *names[5];       /* 0x8 */
};

struct Gallery {
    SoundPlayer *sounds[SOUNDS];
    SoundPlayer *faceVoices[9]; /* 0x768 */
    SoundPlayer *cheerMan;      /* 0x78c */
    SoundPlayer *cheerWoman;    /* 0x790 */
    SoundPlayer *gasp;          /* 0x794 */
    unsigned char wide[4];      /* 0x798 */
    int court;                  /* 0x79c */
    int defaultCourt;           /* 0x7a0 */
    int unk7a4;
    int number;                 /* 0x7a8 */
    SoundPlayer *Sound(int i) const { return sounds[i]; }
    bool HasSound(int i) const { return i < SOUNDS && sounds[i] != 0; }
};

extern "C" {
void FUN_001bd5cc(const char *format, ...);
extern const char DAT_00390e3c[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00390e78[];   /* source file name */
extern const char DAT_003912e0[];   /* "0 <= voice && voice < VOICE_NUM" */
extern const Cue DAT_0038f030[];
extern unsigned DAT_003eaac8;
int FUN_000143b0(char *text, const char *format, ...);
int FUN_0023c5e0(int);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, text, DAT_00390e78, line); for (;;) {} } } while (0)

static inline int Rand()
{
    DAT_003eaac8 = DAT_003eaac8 * 0x343fd + 0x269ec3;
    return (DAT_003eaac8 >> 16) & 0x7fff;
}

static inline float RandFloat()
{
    DAT_003eaac8 = DAT_003eaac8 * 0x343fd + 0x269ec3;
    return ((DAT_003eaac8 >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Plays one of the sounds of a cue, picked at random; returns its handle or -1. */
extern "C" int FUN_001beb1c(Gallery *self, int voice)
{
    HST_ASSERT(0 <= voice && voice < VOICE_NUM, DAT_003912e0, 3202);
    const Cue *cue = &DAT_0038f030[voice];
    int sound = cue->sound;
    int pick = Rand() % cue->count;
    if (sound == CUE_FACE) {
        if (self->faceVoices[8])
            return FUN_00063a28(self->faceVoices[8], cue->names[pick], 0);
    }
    if (sound == CUE_CHEER) {
        SoundPlayer *player = RandFloat() < 0.5f ? self->cheerMan : self->cheerWoman;
        if (player)
            return FUN_00063a28(player, cue->names[pick], 0);
    }
    if (sound == CUE_GASP) {
        if (self->gasp)
            return FUN_00063a28(self->gasp, cue->names[pick], 0);
    }
    if (sound == CUE_COURT) {
        sound += self->court;
        if (self->HasSound(sound))
            return FUN_00063a28(self->sounds[sound], cue->names[pick], 0);
    }
    if (sound == CUE_COUNT) {
        int number = self->number;
        sound += number;
        if (self->HasSound(sound)) {
            char name[32];
            FUN_000143b0(name, cue->names[pick], number);
            return FUN_00063a28(self->sounds[sound], name, 0);
        }
    }
    if (sound == CUE_CALL) {
        if (FUN_0023c5e0(SETTING_ALT_CALL))
            sound = CUE_CALL_ALT;
    }
    return (sound <= LAST_SOUND && self->Sound(sound)) ? FUN_00063a28(self->sounds[sound], cue->names[pick], 0) : -1;
}
