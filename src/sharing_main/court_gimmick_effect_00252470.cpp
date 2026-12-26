/* HSTMATCH module=hstp_trans_main.prx start=0x00252470 end=0x00253b30 symbol=FUN_00252470 lang=c++ */
/* Reconstruction by an AI agent: port of court_gimmick_effect_00242268.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Dust and other effects of the court gimmicks: at fixed frames of its motion each one starts an effect at a bone,
   turned like the gimmick itself (the ball and gimmick 37 leave the effect unturned). */
#include "hst/court_effect.h"
#define BoneMatrix FUN_00055d60
#define StartEffect FUN_000d2350
#define IDENTITY DAT_002cc260

struct Effects {
    char pad00[0x44];
    void *owner;            /* 0x44 */
};

struct Game {
    char pad00[0x90];
    Effects *effects;       /* 0x90 */
};

enum {
    EFFECT_JET = 500,
    EFFECT_DUST = 506,
    EFFECT_DROPS = 520,
    EFFECT_SPLASH = 521,
    EFFECT_522 = 522,
    EFFECT_523 = 523,
    EFFECT_534 = 534,
    EFFECT_SMALL_DUST = 570,
    WALKMAN_PERIOD = 5
};

#define EFFECT_RANGE 3500.0f

extern "C" {
extern const EffectMat4 IDENTITY;
extern Game *DAT_003e19f0;
EffectMat4 BoneMatrix(EffectModel *, int);
void StartEffect(void *, EffectMat4 *, int, float, float, int, float);
}

extern "C" void FUN_00252470(CourtEffect *self)
{
    EffectMat4 place = IDENTITY;
    int frame = (int)self->model.frame;
    void *owner = DAT_003e19f0->effects->owner;

    if (self->kind == GIMMICK_CHICKEN) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 0 || frame == 9 || frame == 18) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_DOG_3) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame >= 7 && frame < 14) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_CAT) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 0 || frame == 8 || frame == 13) {
            StartEffect(owner, &place, EFFECT_SMALL_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_RAT) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 0 || frame == 8) {
            StartEffect(owner, &place, EFFECT_SMALL_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_BEAR) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame >= 4 && frame < 11) {
            StartEffect(owner, &place, EFFECT_522, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_DOG_19) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame >= 7 && frame < 14) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_TIGER) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 9 || frame == 13) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_RAT_24) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 0 || frame == 8) {
            StartEffect(owner, &place, EFFECT_SMALL_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_FISH) {
        if (frame == 45) {
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
            StartEffect(owner, &place, EFFECT_SPLASH, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
        if (frame >= 20 && frame < 26) {
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[1]).r3;
            StartEffect(owner, &place, EFFECT_DROPS, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_DOG_B) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 4 || frame == 13) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_DOG) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 5 || frame == 16) {
            StartEffect(owner, &place, EFFECT_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_JET) {
        if (frame > 0 && frame < 11) {
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[1]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[2]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[3]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[4]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
            place = self->model.place;
            place.r3 = BoneMatrix(&self->model, self->bone[5]).r3;
            StartEffect(owner, &place, EFFECT_JET, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_BALL) {
        place = IDENTITY;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 28) {
            StartEffect(owner, &place, EFFECT_534, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_WALKMAN) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (self->frame % WALKMAN_PERIOD == 0) {
            StartEffect(owner, &place, EFFECT_522, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_SHIN) {
        place = self->model.place;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 15) {
            StartEffect(owner, &place, EFFECT_523, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    } else if (self->kind == GIMMICK_37) {
        place = IDENTITY;
        place.r3 = BoneMatrix(&self->model, self->bone[0]).r3;
        if (frame == 0 || frame == 8 || frame == 13) {
            StartEffect(owner, &place, EFFECT_SMALL_DUST, EFFECT_RANGE, 1.0f, 1, 0.0f);
        }
    }
}
