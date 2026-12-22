/* Sound bank entry pairing a slot index with a cue name. */
#ifndef HST_SOUND_ENTRY_H
#define HST_SOUND_ENTRY_H

typedef struct SoundEntry {
  int slot_id;      /* 0x0 */
  const char *name; /* 0x4 */
} SoundEntry;

#endif
