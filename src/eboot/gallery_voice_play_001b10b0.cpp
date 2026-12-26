/* HSTMATCH module=EBOOT.BIN start=0x001b10b0 end=0x001b1384 symbol=FUN_001b10b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, neighbour of gallery_voices_load_001b0958.cpp; exact match verified; names and types await human review. */

struct SoundPlayer;

enum {
    VOICE_NUM = 208,
    SOUNDS = 474, LAST_SOUND = 473,
    CUE_COURT = 92, CUE_CALL = 174, CUE_CALL_ALT = 175, CUE_COUNT = 180, CUE_FACE = 362, CUE_CHEER = 378, CUE_GASP = 458,
    SETTING_ALT_CALL = 8
};

extern "C" int FUN_00062b64(SoundPlayer *, const char *name, int);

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
extern const Cue DAT_002e7700[];
extern unsigned DAT_0034178c;
int FUN_000143b0(char *text, const char *format, ...);
int FUN_0022c988(int);
}

static inline int Rand()
{
    DAT_0034178c = DAT_0034178c * 0x343fd + 0x269ec3;
    return (DAT_0034178c >> 16) & 0x7fff;
}

static inline float RandFloat()
{
    DAT_0034178c = DAT_0034178c * 0x343fd + 0x269ec3;
    return ((DAT_0034178c >> 16) & 0x7fff) * (1.0f / 32768.0f);
}

/* Plays one of the sounds of a cue, picked at random; returns its handle or -1. */
extern "C" int FUN_001b10b0(Gallery *self, int voice)
{
    const Cue *cue = &DAT_002e7700[voice];
    int sound = cue->sound;
    int pick = Rand() % cue->count;
    if (sound == CUE_FACE) {
        if (self->faceVoices[8])
            return FUN_00062b64(self->faceVoices[8], cue->names[pick], 0);
    }
    if (sound == CUE_CHEER) {
        SoundPlayer *player = RandFloat() < 0.5f ? self->cheerMan : self->cheerWoman;
        if (player)
            return FUN_00062b64(player, cue->names[pick], 0);
    }
    if (sound == CUE_GASP) {
        if (self->gasp)
            return FUN_00062b64(self->gasp, cue->names[pick], 0);
    }
    if (sound == CUE_COURT) {
        sound += self->court;
        if (self->HasSound(sound))
            return FUN_00062b64(self->sounds[sound], cue->names[pick], 0);
    }
    if (sound == CUE_COUNT) {
        int number = self->number;
        sound += number;
        if (self->HasSound(sound)) {
            char name[32];
            FUN_000143b0(name, cue->names[pick], number);
            return FUN_00062b64(self->sounds[sound], name, 0);
        }
    }
    if (sound == CUE_CALL) {
        if (FUN_0022c988(SETTING_ALT_CALL))
            sound = CUE_CALL_ALT;
    }
    return (sound <= LAST_SOUND && self->Sound(sound)) ? FUN_00062b64(self->sounds[sound], cue->names[pick], 0) : -1;
}
