#ifndef HST_COURT_EFFECT_H
#define HST_COURT_EFFECT_H
/* A court gimmick (animal, vehicle, passer-by) as its effect and sound code sees it. Names provisional. */

/* Gimmicks, named after the sound each one starts; the numbered ones have none. */
enum {
    GIMMICK_DOG, GIMMICK_PIGEON, GIMMICK_CHICKEN, GIMMICK_DOG_3, GIMMICK_4, GIMMICK_SPARROW, GIMMICK_BEE,
    GIMMICK_7, GIMMICK_8, GIMMICK_CAT, GIMMICK_RAT, GIMMICK_11, GIMMICK_BEAR, GIMMICK_TRAIN, GIMMICK_BALL,
    GIMMICK_PIGEON_15, GIMMICK_DOG_B, GIMMICK_17, GIMMICK_PIGEON_18, GIMMICK_DOG_19, GIMMICK_20,
    GIMMICK_PIGEON_21, GIMMICK_TIGER, GIMMICK_CROW, GIMMICK_RAT_24, GIMMICK_25, GIMMICK_FISH, GIMMICK_27,
    GIMMICK_JET, GIMMICK_29, GIMMICK_30, GIMMICK_31, GIMMICK_32, GIMMICK_33, GIMMICK_34, GIMMICK_35, GIMMICK_36,
    GIMMICK_37, GIMMICK_38, GIMMICK_39, GIMMICK_WALKMAN, GIMMICK_BASEBALL_MAN, GIMMICK_MASTER_MONK,
    GIMMICK_TUNA_MAN, GIMMICK_SHIN
};

struct EffectVec {
    float x, y, z, w;
    EffectVec() {}
    EffectVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    EffectVec(const EffectVec &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct EffectMat4 {
    EffectVec r0, r1, r2, r3;
    EffectMat4() {}
    EffectMat4(const EffectMat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};

struct EffectModel {
    char pad000[0x30];
    EffectMat4 place;       /* 0x030 */
    char pad070[0x104 - 0x70];
    float frame;            /* 0x104 of the motion */
    char pad108[8];
};

struct CourtEffect {
    char pad000[0x48];
    unsigned char started;  /* 0x048 set in the frame the state changes */
    char pad049[0x50 - 0x49];
    int frame;              /* 0x050 frames since the state began */
    char pad054[0x60 - 0x54];
    EffectModel model;      /* 0x060 */
    char pad170[0x260 - 0x170];
    int kind;               /* 0x260 */
    char pad264[0x280 - 0x264];
    char pos[0x2d8 - 0x280]; /* 0x280 emitter position handed to the sound system */
    int handle;             /* 0x2d8 looping sound that plays now */
    char pad2dc[0x300 - 0x2dc];
    unsigned char active;   /* 0x300 */
    char pad301[0x30c - 0x301];
    int bone[6];            /* 0x30c bones that raise dust */
};

#endif
