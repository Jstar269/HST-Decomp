/* Game state table reached through DAT_0034a13c; only the fields the menu sources use are named. */
#ifndef HST_GAME_H
#define HST_GAME_H

#include "hst/types.h"

typedef struct Game {
    char pad00[0x4c];
    int unk4c;          /* 0x4c, table index */
    char pad50[4];
    int unk54;          /* 0x54 */
    char unk58[0x6c];   /* 0x58, passed by address; extent up to unkc4 */
    u8 unkc4;           /* 0xc4, flag */
    char padc5[0xcd0 - 0xc5];
    char unkcd0[0x2c0]; /* 0xcd0, passed by address */
    char unkf90[0x12c4 - 0xf90]; /* 0xf90, passed by address */
    char unk12c4[4];    /* 0x12c4, lookup table passed by address */
} Game;

/* pointlight.dat starts with a count and packed position / colour triples. */
typedef struct PointLightRecord {
    float x, y, z;
    float r, g, b;
} PointLightRecord;

typedef struct PointLightFile {
    int count;
    PointLightRecord lights[];
} PointLightFile;

typedef struct PanelSelection {
    char pad00[0x8178];
    int mode;
} PanelSelection;

typedef struct TaskEntry {
  int kind;
  int amount;
  float param;
} TaskEntry;

/* Block queue of TaskEntry records (block map plus start/size of the elements). */
typedef struct TaskEntryQueue {
  u32 map_cap;
  int map_size;
  u32 map_start;
  TaskEntry **map;
  u32 start;
  int size;
} TaskEntryQueue;

typedef struct TaskQueueOwner {
  char pad00[0x2e0];
  TaskEntryQueue queue;
} TaskQueueOwner;

typedef struct QuestManager {
    char pad00[0x3c];
    int unk3c;
    char pad40[12];
    void **npc;
    char pad50[0xcc - 0x50];
    int unkcc;
    char padd0[0xfc - 0xd0];
    bool unkfc;
    u8 unkfd;
} QuestManager;

typedef struct QuestArguments {
  char pad00[0xc];
  u32 unk0c;
  u32 unk10;
} QuestArguments;

typedef struct QuestAction {
  char pad00[0x4];
  QuestArguments *args;
} QuestAction;

#endif
