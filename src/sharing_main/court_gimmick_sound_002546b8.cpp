/* HSTMATCH module=hstp_trans_main.prx start=0x002546b8 end=0x002559a8 symbol=FUN_002546b8 lang=c++ rodata=0x002daa78 data=0x003a0e60 */
/* Reconstruction by an AI agent: port of court_gimmick_sound_002444b0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Sounds of the court gimmicks (named by the sounds they start): one sound when the gimmick starts, then a second one that
   is started again whenever it has ended and that follows the gimmick. */
#include "hst/court_effect.h"
#define SoundIsPlaying FUN_001c0010
#define SoundPlay FUN_001c0984
#define SoundFollow FUN_001c02ac
#define SOUND DAT_003eaad8
#define SWING_FRAME DAT_003a0e58
#define TUNA_FRAME DAT_003a0e5c

enum { WALKMAN_DOG_PERIOD = 5 };

extern "C" {
int SoundIsPlaying(void *system, int handle);
int SoundPlay(void *system, const char *name);
int SoundFollow(void *system, int *handle, const void *pos, int, int);
extern char SOUND[];
extern const int SWING_FRAME;
extern const int TUNA_FRAME;
}

/* A sound of its own that is only given the place of the gimmick. */
static inline void PlayOnce(CourtEffect *self, const char *name)
{
    int handle = SoundPlay(SOUND, name);
    SoundFollow(SOUND, &handle, self->pos, 0, 0);
}

static inline void Follow(CourtEffect *self)
{
    SoundFollow(SOUND, &self->handle, self->pos, 0, 0);
}

static inline void PlayLoop(CourtEffect *self, const char *name)
{
    self->handle = SoundPlay(SOUND, name);
    Follow(self);
}

/* Starts the sound again when it has ended, else moves it with the gimmick. */
static inline void KeepPlaying(CourtEffect *self, const char *name)
{
    if (!SoundIsPlaying(SOUND, self->handle))
        PlayLoop(self, name);
    else
        Follow(self);
}

extern "C" void FUN_002546b8(CourtEffect *self)
{
    switch (self->kind) {
    case GIMMICK_DOG:
        if (self->started) {
            PlayOnce(self, "court_dog1");
            PlayLoop(self, "court_dog2");
        }
        KeepPlaying(self, "court_dog2");
        break;
    case GIMMICK_PIGEON:
        if (self->started) {
            PlayOnce(self, "court_pigeon1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_pigeon2");
        }
        KeepPlaying(self, "court_pigeon2");
        break;
    case GIMMICK_CHICKEN:
        KeepPlaying(self, "court_chicken");
        break;
    case GIMMICK_DOG_3:
        if (self->started) {
            PlayOnce(self, "court_dog1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_dog2");
        }
        KeepPlaying(self, "court_dog2");
        break;
    case GIMMICK_SPARROW:
        KeepPlaying(self, "court_sparrow");
        break;
    case GIMMICK_BEE:
        KeepPlaying(self, "court_bee");
        break;
    case GIMMICK_CAT:
        if (self->started) {
            PlayOnce(self, "court_cat1");
            KeepPlaying(self, "court_cat2");
        }
        KeepPlaying(self, "court_cat2");
        break;
    case GIMMICK_RAT:
        KeepPlaying(self, "court_rat");
        break;
    case GIMMICK_BEAR:
        if (self->started) {
            PlayOnce(self, "court_bear1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_bear2");
        }
        KeepPlaying(self, "court_bear2");
        break;
    case GIMMICK_FISH:
        if (self->started)
            PlayOnce(self, "court_fish");
        break;
    case GIMMICK_TRAIN:
        KeepPlaying(self, "court_train");
        break;
    case GIMMICK_BALL:
        KeepPlaying(self, "court_ball");
        break;
    case GIMMICK_PIGEON_15:
        if (self->started) {
            PlayOnce(self, "court_pigeon1");
            KeepPlaying(self, "court_pigeon2");
        }
        KeepPlaying(self, "court_pigeon2");
        break;
    case GIMMICK_DOG_B:
        if (self->started) {
            PlayOnce(self, "court_dogB1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_dogB2");
        }
        KeepPlaying(self, "court_dogB2");
        break;
    case GIMMICK_PIGEON_18:
        if (self->started) {
            PlayOnce(self, "court_pigeon1");
            KeepPlaying(self, "court_pigeon2");
        }
        if (!SoundIsPlaying(SOUND, self->handle))
            PlayLoop(self, "court_pigeon2");
        Follow(self);
        break;
    case GIMMICK_DOG_19:
        if (self->started) {
            PlayOnce(self, "court_dog1");
            if (!SoundIsPlaying(SOUND, self->handle))
                self->handle = SoundPlay(SOUND, "court_dog2");
            else
                Follow(self);
        }
        if (!SoundIsPlaying(SOUND, self->handle))
            self->handle = SoundPlay(SOUND, "court_dog2");
        else
            Follow(self);
        break;
    case GIMMICK_PIGEON_21:
        if (self->started) {
            PlayOnce(self, "court_pigeon1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_pigeon2");
        }
        KeepPlaying(self, "court_pigeon2");
        break;
    case GIMMICK_TIGER:
        if (self->started) {
            PlayOnce(self, "court_tiger1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_tiger2");
        }
        KeepPlaying(self, "court_tiger2");
        break;
    case GIMMICK_CROW:
        if (self->started) {
            PlayOnce(self, "court_crow1");
            if (!SoundIsPlaying(SOUND, self->handle))
                PlayLoop(self, "court_crow2");
        }
        KeepPlaying(self, "court_crow2");
        break;
    case GIMMICK_RAT_24:
        KeepPlaying(self, "court_rat");
        break;
    case GIMMICK_JET:
        if (self->started)
            PlayLoop(self, "court_jet");
        else
            Follow(self);
        break;
    case GIMMICK_BASEBALL_MAN:
        if (self->started) {
            PlayLoop(self, "court_baseballman");
            PlayOnce(self, "swing_normal");
        }
        if (self->frame == SWING_FRAME)
            PlayOnce(self, "court__BaseBallMan");
        break;
    case GIMMICK_MASTER_MONK:
        if (self->started) {
            PlayLoop(self, "impact_hard");
            PlayOnce(self, "court_mastermonk");
        }
        break;
    case GIMMICK_SHIN:
        KeepPlaying(self, "court_shin2");
        break;
    case GIMMICK_WALKMAN:
        if (self->started)
            PlayOnce(self, "court_Walkman");
        if (self->frame % WALKMAN_DOG_PERIOD == 0 && !SoundIsPlaying(SOUND, self->handle))
            PlayLoop(self, "court_dog1");
        break;
    case GIMMICK_TUNA_MAN:
        if (self->frame == TUNA_FRAME)
            PlayOnce(self, "court_tunaman");
        break;
    case GIMMICK_4:
    case GIMMICK_7:
    case GIMMICK_8:
    case GIMMICK_11:
    case GIMMICK_17:
    case GIMMICK_20:
    case GIMMICK_25:
    case GIMMICK_27:
    case GIMMICK_29:
    case GIMMICK_30:
    case GIMMICK_31:
    case GIMMICK_32:
    case GIMMICK_33:
    case GIMMICK_34:
    case GIMMICK_35:
    case GIMMICK_36:
    case GIMMICK_37:
    case GIMMICK_38:
    case GIMMICK_39:
        break;
    }
}
