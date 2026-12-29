/* Functions that the main program hands to the scene manager (game_main_000468c8.cpp calls the setters). */
#ifndef HST_SCENE_HOOKS_H
#define HST_SCENE_HOOKS_H

typedef void (*SceneFn)(void);

typedef struct SceneHooks {
  char pad00[0x98];
  SceneFn unk98;      /* 0x98 */
  SceneFn unk9c;      /* 0x9c */
  char pada0[0xc0 - 0xa0];
  SceneFn unkc0;      /* 0xc0 */
  SceneFn unkc4;      /* 0xc4 */
} SceneHooks;

#endif
