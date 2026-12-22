/* Scene menu base object initialized at 0x00257be0 and destroyed at 0x00258180. */
#ifndef HST_SCENE_MENU_BASE_H
#define HST_SCENE_MENU_BASE_H

#include "hst/types.h"
#include "hst/ui_node.h"

enum {
  SCENE_MENU_OWNER_COLUMNS = 4,
  SCENE_MENU_OWNER_ROWS = 0x29,
  SCENE_MENU_ENTRY_COUNT = 4,
  SCENE_MENU_ENTRY_SIZE = 0x458
};

typedef struct SceneMenuVector {
  void *data;
  u32 size;
  u32 capacity;
} SceneMenuVector;

typedef struct SceneMenuGroup {
  char pad_000[4];
  SceneMenuVector field_004;
  SceneMenuVector field_010;
  char pad_01c[0x60 - 0x1c];
  float field_60;
  char pad_064[0xc0 - 0x64];
  const char *key;                /* 0x0c0 */
} SceneMenuGroup;

typedef struct SceneMenuFinder {
  void *vtable;                   /* 0x000 */
  SceneMenuVector items;          /* 0x004 */
  char pad_010[0x54 - 0x10];
} SceneMenuFinder;

typedef struct SceneMenuItem SceneMenuItem;
typedef struct SceneGame_00257be0 SceneGame_00257be0;

typedef struct SceneMenuRegion {
  char pad_24c[0x270 - 0x24c];
  UiNode *owner_table[SCENE_MENU_OWNER_COLUMNS][SCENE_MENU_OWNER_ROWS]; /* 0x270 */
  char pad_500[0x51c - 0x500];
  u8 ready;                         /* 0x51c */
  char pad_51d[0x640 - 0x51d];
  SceneGame_00257be0 *active_game;   /* 0x640 */
  u8 single_player;                 /* 0x644 */
  char pad_645[3];
  int player_count_minus_one;       /* 0x648 */
  char pad_64c[4];
  SceneMenuGroup *title_node;       /* 0x650 */
  SceneMenuGroup *key_assign_node;  /* 0x654 */
  SceneMenuGroup *command_node;     /* 0x658 */
  SceneMenuGroup *single_player_nodes[2]; /* 0x65c */
  char pad_664[8];
  SceneMenuGroup *double_player_nodes[4]; /* 0x66c */
  SceneMenuGroup *doubles_node;      /* 0x67c */
  SceneMenuGroup *handicap_node;     /* 0x680 */
  SceneMenuGroup *banner_node;       /* 0x684 */
  SceneMenuItem *settings_data;      /* 0x688 */
  UiNode *title_controls[4];        /* 0x68c */
  UiNode *key_controls[4];          /* 0x69c */
  UiNode *command_controls[4];      /* 0x6ac */
  UiNode *command_info;             /* 0x6bc */
  UiNode *handicap_controls[9];     /* 0x6c0 */
  int handicap_info_value;          /* 0x6e4 */
  int field_6e8;                    /* 0x6e8 */
  char pad_6ec[4];
} SceneMenuRegion;

typedef struct SceneMenuBase {
  SceneMenuFinder finder;           /* 0x000 */
  u8 field_54;                      /* 0x054 */
  u8 field_55;                      /* 0x055 */
  char pad_056[2];
  void *field_58;                   /* 0x058 */
  char pad_05c[4];
  char component_60[0xc0 - 0x60];   /* 0x060 */
  void *children[SCENE_MENU_ENTRY_COUNT]; /* 0x0c0 */
  char pad_0d0[0x24c - 0x0d0];
  SceneMenuRegion region;           /* 0x24c */
  char entries[SCENE_MENU_ENTRY_COUNT][SCENE_MENU_ENTRY_SIZE]; /* 0x6f0 */
} SceneMenuBase;

struct SceneGame_00257be0 {
  char pad_000[0x5c];
  int mode;
};

typedef struct SceneConfig_00257be0 {
  char pad_000[0x40];
  SceneGame_00257be0 *game;
} SceneConfig_00257be0;

typedef struct SceneOptions_00257be0 {
  char pad_000[0x178];
  u8 enabled;
} SceneOptions_00257be0;

#ifdef __cplusplus
struct SceneMenuItem {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void set(int);
  char pad_004[0x60 - 0x04];
  u32 field_60;                    /* 0x060 */
  char pad_064[0xf8 - 0x064];
  char *field_f8;                   /* 0x0f8 */
  char pad_0fc[0x138 - 0x0fc];
  int field_138;                    /* 0x138 */
};
#endif

#endif
