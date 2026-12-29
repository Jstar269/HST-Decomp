/* Screen object driven by a phase counter, with three text boxes and three text buffers. */
#ifndef HST_PHASE_SCREEN_H
#define HST_PHASE_SCREEN_H

#include "hst/types.h"

/* Number of text boxes and of text buffers owned by the screen. */
#define PHASE_BOX_COUNT 3
#define PHASE_BUFFER_SIZE 0x400

/* Text box widget: it shows the text of the buffer set at 0xf8. */
typedef struct TextBox {
  char pad00[0xf8];
  void *buffer;       /* 0xf8 text buffer shown by the box */
  char padfc[0x138 - 0xfc];
  u32 unk138;         /* 0x138 cleared whenever the buffer is replaced */
} TextBox;

typedef struct PhaseScreen {
  void *vtbl;                                         /* 0x00 */
  char pad04[0x50];
  int phase;                                          /* 0x54 current phase, 0..4 */
  int frame;                                          /* 0x58 frames spent in the phase */
  int unk5c;                                          /* 0x5c */
  int unk60;                                          /* 0x60 */
  int unk64;                                          /* 0x64 */
  u32 input[1];                                       /* 0x68 pad state read by the input poll */
  u8 unk6c;                                           /* 0x6c */
  u8 unk6d;                                           /* 0x6d */
  u8 unk6e;                                           /* 0x6e */
  u8 unk6f;                                           /* 0x6f the two items of FUN_0018b3d4 are shown when set */
  u8 confirm;                                         /* 0x70 confirm button pressed this frame */
  u8 unk71;                                           /* 0x71 */
  char pad72[2];
  void *unk74;                                        /* 0x74 widget shown or hidden with the phase */
  TextBox *boxes[PHASE_BOX_COUNT];                    /* 0x78 */
  u32 unk84[5];                                       /* 0x84..0x97 */
  u32 buffer_mode;                                    /* 0x98 */
  char buffers[PHASE_BOX_COUNT][PHASE_BUFFER_SIZE];   /* 0x9c */
} PhaseScreen;

typedef struct ChannelState {
  char pad00[0xdc];
  int unkdc;
} ChannelState;

#define CHANNEL_COUNT 10
#define STEP_COUNT 6

/* Owner of CHANNEL_COUNT per-channel tables; `channel` selects the active one. */
typedef struct ChannelOwner {
  char pad0[0x94];
  int channel;                 /* 0x94 */
  char pad98[0x110 - 0x98];
  int limit[CHANNEL_COUNT];    /* 0x110 */
  char pad138[0x384 - 0x138];
  ChannelState *sub;                   /* 0x384 */
  char pad388[0x3a8 - 0x388];
  int saved[CHANNEL_COUNT];    /* 0x3a8 */
  int start[CHANNEL_COUNT];    /* 0x3d0 */
  int level;                   /* 0x3f8 */
} ChannelOwner;

typedef struct ModeSelection {
  char pad00[0x7d];
  unsigned char unk7d;
} ModeSelection;

typedef struct ScreenStatus {
  char pad00[0x29];
  u8 unk29;
} ScreenStatus;

typedef struct ScreenLink {
  char pad00[0x90];
  u32 unk90;
} ScreenLink;

typedef struct ScreenData {
  char pad00[0x20];
  u32 unk20;
  ScreenLink *link;
  char pad28[0x4];
  u32 unk2c;
} ScreenData;

typedef struct ScreenOwner {
  char pad00[0x3c];
  ScreenData *data;
} ScreenOwner;

typedef struct ScreenValue {
  char pad00[0x8];
  u32 unk08;
} ScreenValue;

typedef struct ScreenValueOwner {
  char pad00[0x8];
  ScreenValue *value;
} ScreenValueOwner;

typedef struct SelectionList {
  int unk00;
  unsigned size;
} SelectionList;

typedef struct SelectionState {
  char pad00[0x2dc];
  unsigned selected;
  char pad2e0[0x80];
  SelectionList list;
} SelectionState;

#endif
