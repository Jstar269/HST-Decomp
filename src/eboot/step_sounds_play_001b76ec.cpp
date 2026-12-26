/* HSTMATCH module=EBOOT.BIN start=0x001b76ec end=0x001b7b40 symbol=FUN_001b76ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern float DAT_002e9a04;    /* 4.0 */
extern float DAT_002e9a08;    /* 9.0 */
extern float DAT_002e9a0c;    /* 4.0 */
extern float DAT_002e9a10;    /* 12.0 */
extern float DAT_002e9a14;    /* 3.0 */
extern float DAT_002e9a18;    /* 8.0 */
extern float DAT_002e9a1c;    /* 5.0 */
extern float DAT_002e9a20;    /* 0.7 */
extern const char DAT_002e9a24[];   /* "Bip01LFoot" */
extern const char DAT_002e9a30[];   /* "Bip01RFoot" */
extern char DAT_0034179c[];
Mat4 FUN_0005548c(Animation *animation, const char *bone);
Vec4 *FUN_00093838(Body *body);
int FUN_000b342c(Player *player);
int FUN_000b3464(Player *player);
int FUN_000b3490(Player *player);
int FUN_000b34d0(Player *player);
int FUN_000b3558(Player *player);
int FUN_001b1d10(void *sound, int cue, const Vec4 &position, const float *volume);
void FUN_001b210c(void *sound, int *handle, float left, float right);
}

static inline Vec4 BonePosition(Animation *animation, const char *bone)
{
    Mat4 matrix = FUN_0005548c(animation, bone);
    return matrix.r3;
}

static inline Vec4 BodyPosition(Body *body)
{
    return *FUN_00093838(body);
}

extern "C" void FUN_001b76ec(void *self, Player *player)
{
    Body *body = player->body;
    Animation *animation = body->animation;
    float time = animation->time;
    float step = animation->step;
    if (FUN_000b3464(player)) {
        if (DAT_002e9a04 <= time && time < DAT_002e9a04 + step) {
            FUN_001b1d10(DAT_0034179c, CUE_STEP, BonePosition(animation, DAT_002e9a24), 0);
        } else if (DAT_002e9a08 <= time && time < DAT_002e9a08 + step) {
            FUN_001b1d10(DAT_0034179c, CUE_STEP, BonePosition(animation, DAT_002e9a30), 0);
        }
    } else if (FUN_000b342c(player)) {
        float volume = 1.0f;
        if (DAT_002e9a0c <= time && time < DAT_002e9a0c + step) {
            int handle = FUN_001b1d10(DAT_0034179c, CUE_STEP, BonePosition(animation, DAT_002e9a24), &volume);
            volume *= DAT_002e9a20;
            FUN_001b210c(DAT_0034179c, &handle, volume, volume);
        } else if (DAT_002e9a10 <= time && time < DAT_002e9a10 + step) {
            int handle = FUN_001b1d10(DAT_0034179c, CUE_STEP, BonePosition(animation, DAT_002e9a30), &volume);
            volume *= DAT_002e9a20;
            FUN_001b210c(DAT_0034179c, &handle, volume, volume);
        }
    } else if (FUN_000b3490(player)) {
        if (DAT_002e9a14 <= time && time < DAT_002e9a14 + step) {
            FUN_001b1d10(DAT_0034179c, CUE_SLIDE, BodyPosition(body), 0);
        }
    } else if (FUN_000b34d0(player)) {
        if (DAT_002e9a18 <= time && time < DAT_002e9a18 + step) {
            FUN_001b1d10(DAT_0034179c, CUE_SLIDE, BodyPosition(body), 0);
        }
    } else if (FUN_000b3558(player)) {
        if (DAT_002e9a1c <= time && time < DAT_002e9a1c + step) {
            FUN_001b1d10(DAT_0034179c, CUE_STEP, BodyPosition(body), 0);
        }
    }
}
