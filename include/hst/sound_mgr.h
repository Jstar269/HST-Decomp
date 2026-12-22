/* Shared SoundMgr layout for sound_manager.cpp functions. */
#ifndef HST_SOUND_MGR_H
#define HST_SOUND_MGR_H

typedef struct SoundMgr {
  void *entries[474]; /* +0x000 .. +0x768 */
  void *slots[4];     /* +0x768 .. +0x778 */
  char pad778[0x10];
  void *bgm_entry;    /* +0x788 */
  char pad78c[0x10];
  int stage_id;       /* +0x79c */
  int fallback_id;    /* +0x7a0 */
  char pad7a4[0x08];
  int bgm1_handle;    /* +0x7ac */
  int bgm1_id;        /* +0x7b0 */
  int bgm2_handle;    /* +0x7b4 */
  int bgm2_id;        /* +0x7b8 */
  int pad7bc;
  int stage_se_id;    /* +0x7c0 */
} SoundMgr;

typedef struct SoundMgrHolder {
  SoundMgr *mgr; /* +0x00 */
} SoundMgrHolder;

#endif
