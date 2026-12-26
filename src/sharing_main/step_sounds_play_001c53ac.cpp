/* HSTMATCH module=hstp_trans_main.prx start=0x001c53ac end=0x001c5800 symbol=FUN_001c53ac lang=c++ */
/* Reconstruction by an AI agent: port of step_sounds_play_001b76ec.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Plays a player's step sounds: when the running animation passes a foot-contact frame, the cue starts at that foot
   (walk and, more quietly, slow walk) or at the player's position (the three slides). */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Animation {
    char pad000[0x100];
    float step;             /* 0x100 frames advanced this tick */
    float time;             /* 0x104 */

};

struct Body {
    char pad00[0x58];
    Animation *animation;   /* 0x58 */
};

struct Player {
    char pad000[0x5bc];
    Body *body;             /* 0x5bc */
};

enum { CUE_STEP = 85, CUE_SLIDE = 86 };

extern "C" {
extern float DAT_003915c0;    /* 4.0 */
extern float DAT_003915c4;    /* 9.0 */
extern float DAT_003915c8;    /* 4.0 */
extern float DAT_003915cc;    /* 12.0 */
extern float DAT_003915d0;    /* 3.0 */
extern float DAT_003915d4;    /* 8.0 */
extern float DAT_003915d8;    /* 5.0 */
extern float DAT_003915dc;    /* 0.7 */
extern const char DAT_003915e0[];   /* "Bip01LFoot" */
extern const char DAT_003915ec[];   /* "Bip01RFoot" */
extern char DAT_003eaad8[];
Mat4 FUN_00056008(Animation *animation, const char *bone);
Vec4 *FUN_0009575c(Body *body);
int FUN_000b6644(Player *player);
int FUN_000b667c(Player *player);
int FUN_000b66a8(Player *player);
int FUN_000b66e8(Player *player);
int FUN_000b6770(Player *player);
int FUN_001bfd3c(void *sound, int cue, const Vec4 &position, const float *volume);
void FUN_001c01a0(void *sound, int *handle, float left, float right);
}

static inline Vec4 BonePosition(Animation *animation, const char *bone)
{
    Mat4 matrix = FUN_00056008(animation, bone);
    return matrix.r3;
}

static inline Vec4 BodyPosition(Body *body)
{
    return *FUN_0009575c(body);
}

extern "C" void FUN_001c53ac(void *self, Player *player)
{
    Body *body = player->body;
    Animation *animation = body->animation;
    float time = animation->time;
    float step = animation->step;
    if (FUN_000b667c(player)) {
        if (DAT_003915c0 <= time && time < DAT_003915c0 + step) {
            FUN_001bfd3c(DAT_003eaad8, CUE_STEP, BonePosition(animation, DAT_003915e0), 0);
        } else if (DAT_003915c4 <= time && time < DAT_003915c4 + step) {
            FUN_001bfd3c(DAT_003eaad8, CUE_STEP, BonePosition(animation, DAT_003915ec), 0);
        }
    } else if (FUN_000b6644(player)) {
        float volume = 1.0f;
        if (DAT_003915c8 <= time && time < DAT_003915c8 + step) {
            int handle = FUN_001bfd3c(DAT_003eaad8, CUE_STEP, BonePosition(animation, DAT_003915e0), &volume);
            volume *= DAT_003915dc;
            FUN_001c01a0(DAT_003eaad8, &handle, volume, volume);
        } else if (DAT_003915cc <= time && time < DAT_003915cc + step) {
            int handle = FUN_001bfd3c(DAT_003eaad8, CUE_STEP, BonePosition(animation, DAT_003915ec), &volume);
            volume *= DAT_003915dc;
            FUN_001c01a0(DAT_003eaad8, &handle, volume, volume);
        }
    } else if (FUN_000b66a8(player)) {
        if (DAT_003915d0 <= time && time < DAT_003915d0 + step) {
            FUN_001bfd3c(DAT_003eaad8, CUE_SLIDE, BodyPosition(body), 0);
        }
    } else if (FUN_000b66e8(player)) {
        if (DAT_003915d4 <= time && time < DAT_003915d4 + step) {
            FUN_001bfd3c(DAT_003eaad8, CUE_SLIDE, BodyPosition(body), 0);
        }
    } else if (FUN_000b6770(player)) {
        if (DAT_003915d8 <= time && time < DAT_003915d8 + step) {
            FUN_001bfd3c(DAT_003eaad8, CUE_STEP, BodyPosition(body), 0);
        }
    }
}
