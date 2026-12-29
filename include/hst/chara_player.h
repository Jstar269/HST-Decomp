/* Player object seen through its state word, slot index, character pointer, sound record and model chain. */
#ifndef HST_CHARA_PLAYER_H
#define HST_CHARA_PLAYER_H

enum {
  MOTION_UNSET = -1,      /* motion id read when the model has no effect object */
  SOUND_NONE = 0xd0       /* sound id meaning "no sound" */
};

/* Effect object of a model; its first track holds the current motion id. */
typedef struct MotionEffect {
  char pad00[0x8c];
  struct PlayerSkeleton *skeleton;
  char pad90[0xf0 - 0x90];
  int motion;           /* 0xf0 */
  char padf4[0x10];
  float frame104;       /* 0x104 */
  char pad108[0x1c];
  int motion124;
} MotionEffect;

typedef struct PlayerRangeParam {
  char pad00[0x24];
  float range24;        /* 0x24 */
  char pad28[4];
  float range2c;
} PlayerRangeParam;

typedef struct MotionModel {
  char pad00[0x58];
  MotionEffect *effect; /* 0x58 */
} MotionModel;

typedef struct TwoQuadTex {
  int unk00;
  int unk04;
  int w;
  int h;
} TwoQuadTex;

typedef struct CharaPlayer {
  char pad000[0x3c];
  int state;            /* 0x3c */
  char pad40[0x144 - 0x40];
  int unk144;           /* 0x144 */
  int slot;             /* 0x148 index of the player's slot */
  char pad14c[4];
  int unk150;
  short *chara;         /* 0x154 points at the character id */
  int chara_group;      /* 0x158 character container index */
  int chara_index;      /* 0x15c row inside the container */
  char pad160[0x1b4 - 0x160];
  unsigned char flag1b4; /* 0x1b4 */
  char pad1b5[0x43c - 0x1b5];
  float unk43c;         /* 0x43c compared against a scaled global limit */
  int unk440;           /* 0x440 index into the percentage table when positive */
  int unk444;           /* 0x444 */
  int unk448;           /* 0x448 */
  int unk44c;           /* 0x44c */
  int unk450;           /* 0x450 */
  int unk454;           /* 0x454 */
  int unk458;           /* 0x458 */
  char pad45c[0x4d9 - 0x45c];
  unsigned char unk4d9;
  char pad4da[0x5b4 - 0x4da];
  int last_sound;       /* 0x5b4 sound id last played */
  char last_sound_flag; /* 0x5b8 */
  char pad5b9[0x5bc - 0x5b9];
  MotionModel *model;   /* 0x5bc */
  char pad5c0[0x788 - 0x5c0];
  TwoQuadTex tex;
  char pad798[0x84c - 0x798];
  int drop_count;       /* 0x84c printed as "not drop" */
  int lob_count;        /* 0x850 printed as "not lob" */
  int unk854;           /* 0x854 */
  int unk858;           /* 0x858 */
} CharaPlayer;

typedef struct PlayerSkeleton {
  char pad00[8];
  void *root;
} PlayerSkeleton;

typedef struct PlayerCamera {
  char pad00[0x20];
  float x, y, z, w;
  char pad30[0x234 - 0x30];
  int playerIndex;
} PlayerCamera;

typedef struct CharaScene {
  char pad00[0x3c];
  int mode;
  int unk40;
  char pad44[8];
  unsigned char unk4c;
  char pad4d[0x70 - 0x4d];
  CharaPlayer *players[4];
  char pad80[8];
  PlayerCamera *cam;
  char pad8c[0x10];
  struct SceneTiming *timing;
} CharaScene;

typedef struct SceneTiming {
  char pad00[0x58];
  int unk58;
} SceneTiming;

typedef struct PlayModeFlags {
  char pad00[0x78];
  unsigned char unk78;
} PlayModeFlags;

typedef struct PlayModeState {
  char pad00[0x80];
  PlayModeFlags *flags;
  char pad84[8];
  int unk8c;
  char pad90[0x128 - 0x90];
  int unk128;
  int unk12c;
} PlayModeState;

#endif
