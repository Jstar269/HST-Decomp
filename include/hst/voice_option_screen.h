/* Fields of the option screen used to select a voice setting. */
#ifndef HST_VOICE_OPTION_SCREEN_H
#define HST_VOICE_OPTION_SCREEN_H

typedef struct VoiceOptionScreen {
  char pad00[0xac];
  int unkac;             /* 0xac cleared after updating */
  char padb0[4];
  int current;           /* 0xb4 last applied voice setting */
  char padb8[0x258 - 0xb8];
  int selection;         /* 0x258 index into choices */
  char pad25c[0x2cc - 0x25c];
  int *choices;          /* 0x2cc */
} VoiceOptionScreen;

#endif
