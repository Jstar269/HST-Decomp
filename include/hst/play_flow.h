/* Flow object: a state id with a pending next state, a countdown, a slot table and two helpers. */
#ifndef HST_PLAY_FLOW_H
#define HST_PLAY_FLOW_H

#include "hst/types.h"

#define PLAY_FLOW_SLOTS 4 /* entries in the slot table at +0x70 */

/* Helper object reached through +0xa0; only flag bytes are read. */
typedef struct PlayFlowSub {
  char pad00[0x515];
  u8 unk515;          /* 0x515 */
  u8 unk516;          /* 0x516 */
  char pad517[0x5a2 - 0x517];
  u8 unk5a2;          /* 0x5a2 */
} PlayFlowSub;

typedef struct PlayFlowObj {
  char pad00[0x3c];
  int state;          /* 0x3c current state id */
  int nextState;      /* 0x40 state to switch to, written by the state handlers */
  int step;           /* 0x44 sub-step of the current handler */
  int unk48;          /* 0x48 */
  u8 armed;           /* 0x4c set once, together with the countdown */
  char pad4d[3];
  int countdown;      /* 0x50 counted down by the check; the check acts when it reaches 0 */
  char pad54[8];
  int unk5c;          /* 0x5c column used to index the rows compared against unk64 */
  int unk60;          /* 0x60 */
  int unk64;          /* 0x64 */
  char pad68[8];
  int slots[PLAY_FLOW_SLOTS]; /* 0x70 handles passed on while armed, 0 = empty */
  char pad80[0x10];
  int unk90;          /* 0x90 handle released with the object */
  char pad94[0xc];
  PlayFlowSub *sub;   /* 0xa0 */
  void *ctx;          /* 0xa4 */
} PlayFlowObj;

typedef struct SoundStep {
  char pad00[0x3c];
  int unk3c;
  int unk40;
  int unk44;
  char pad48[0x4];
  int unk4c;
  int unk50;
  int unk54;
  int unk58;
  int *handles;
  u8 *flags;
  int unk64;
  int unk68;
  int unk6c;
  u8 unk70;
  char pad71[0x7];
  u8 unk78;
  u8 unk79;
  u8 unk7a;
  char pad7b[0x1];
  int unk7c;
  int unk80;
  int unk84;
  int unk88;
  int unk8c;
  char pad90[0x60];
  int unkf0;
  int unkf4;
  int unkf8;
} SoundStep;

typedef struct PlayTarget {
  char pad00[0x4];
  u8 unk04;
} PlayTarget;

typedef struct PlayStateEntry {
  char pad00[0xb8];
  u8 unkb8;
  char padb9[0x157];
  struct PlaySwitch *widget;
  int unk214;
  char pad218[0x4];
  PlayTarget *target;
  char pad220[0x34];
  unsigned unk254;
  char pad258[0x8];
  int unk260;
  char pad264[0x80];
  int *indices;
  char pad2e8[0x12c];
  int state;
} PlayStateEntry;

typedef struct NoticeState {
  char pad00[0x5d0];
  int state;
  int response;
  char pad5d8[0x480];
  char buffer[0x180];
} NoticeState;

#endif
