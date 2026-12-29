/* State-machine object of the 0x122000 sources (constructor, destructor, per-frame update) and the state table it indexes. */
#ifndef HST_ACTOR_STATE_H
#define HST_ACTOR_STATE_H

#include "hst/types.h"
#include "hst/vec.h"

#define ACTOR_CHILD_COUNT 3     /* child objects and the slot words that point back at them */
#define ACTOR_STATE_NONE (-1)   /* stateIdx value while no state is selected */
#define STATE_ROW_SIZE 0x58     /* bytes per row of the state table */

/* One row of the state table (DAT_0033b584); only the fields read here are named. */
typedef struct StateRow {
    char pad00[0x1c];
    float unk1c;            /* 0x1c */
    char pad20[0x44 - 0x20];
    short unk44;            /* 0x44 */
    short unk46;            /* 0x46 */
    short unk48;            /* 0x48 */
    char pad4a[3];
    char unk4d;             /* 0x4d */
    signed char unk4e;      /* 0x4e */
    char unk4f;             /* 0x4f */
    signed char unk50;      /* 0x50 */
    char pad51[3];
    signed char unk54;      /* 0x54 */
    char pad55[STATE_ROW_SIZE - 0x55];
} StateRow;

/* Child object (0xa0 bytes) created per slot; records which slot word owns it. */
typedef struct ActorChild {
    char pad00[0x90];
    StateRow **slot;        /* 0x90, address of the slot word that holds its row */
    int index;              /* 0x94 */
    char pad98[8];
} ActorChild;

typedef struct ActorState {
    const void *vtable;     /* 0x00 */
    char pad04[0x3c - 4];
    ActorChild *children[ACTOR_CHILD_COUNT]; /* 0x3c */
    StateRow *slots[ACTOR_CHILD_COUNT]; /* 0x48, row of the current state first */
    int unk54;              /* 0x54, 0x50-byte helper object */
    int stateIdx;           /* 0x58, row of the state table, ACTOR_STATE_NONE for none */
    int unk5c;              /* 0x5c */
    float unk60;            /* 0x60 */
    float unk64;            /* 0x64 */
    float unk68;            /* 0x68 */
    float unk6c;            /* 0x6c */
    float unk70;            /* 0x70 */
    int unk74;              /* 0x74 */
    u8 active;              /* 0x78, update does nothing when zero */
    u8 unk79;               /* 0x79 */
    u8 unk7a;               /* 0x7a */
    u8 unk7b;               /* 0x7b */
    u8 unk7c;               /* 0x7c */
    char pad7d[3];
    int unk80;              /* 0x80 */
    float unk84;            /* 0x84 */
    float unk88;            /* 0x88 */
    u8 unk8c;               /* 0x8c */
    char pad8d[3];
    int unk90;              /* 0x90 */
    u8 unk94;               /* 0x94 */
    u8 unk95;               /* 0x95 */
    char pad96[2];
    int unk98;              /* 0x98 */
    int unk9c;              /* 0x9c */
} ActorState;

typedef struct TrackTarget {
  char pad00[8];
  float f8;
} TrackTarget;

typedef struct TrackHandle {
  TrackTarget *target;
} TrackHandle;

typedef struct MotionTrack {
  int motion;
  TrackHandle *ref;
  char pad08[8];
  u32 unk10;
  float value;
  char pad18[4];
  float active;
  u32 unk20;
  char pad24[0x10];
} MotionTrack;

typedef struct TrackController {
  char pad00[0x80];
  float f80;
  char pad84[0x40];
  float fc4;
  char padc8[8];
  float fd0;
  char padd4[0xc];
  u32 unke0;
  u32 unke4;
  u32 unke8;
  u8 unkec;
  char paded[3];
  MotionTrack tracks[2];
  int lo;
  int hi;
  u32 unk160, unk164, unk168, unk16c;
  u8 unk170, unk171;
  char pad172[2];
  u32 unk174, unk178;
  char pad17c[4];
  u32 unk180, unk184;
  char pad188[8];
  u32 unk190, unk194, unk198;
  char pad19c[4];
  u32 unk1a0, unk1a4;
  u8 unk1a8;
  char pad1a9[7];
  int cnt;

#ifdef __cplusplus
  int Last() const { return hi; }
  bool AnyActive() const {
    for (int i = lo; i <= Last(); i++) {
      if (tracks[i].active != 0.0f) return true;
    }
    return false;
  }
  bool AllReady() const {
    for (int i = lo; i <= Last(); i++) {
      TrackHandle *h = tracks[i].ref;
      float t = h ? h->target->f8 : 0.0f;
      if (tracks[i].value < t) return false;
    }
    return true;
  }
#endif
} TrackController;

typedef struct ResourceRef {
  u32 *data;
  u32 unk04;
  u8 owned;
  s8 unk09;
  s16 unk0a, unk0c;
} ResourceRef;

typedef struct StateBlock {
  u32 unk00;
  u32 unk04;
  u32 unk08;
  u32 unk0c;
  u32 unk10;
  u8 unk14;
} StateBlock;

typedef struct TrackOwner {
  char pad00[0x58];
  TrackController *controller;
} TrackOwner;

typedef struct StateResource {
  char pad00[0x8];
  int unk08;
  u32 unk0c;
  char pad10[0x20];
} StateResource;

typedef struct StateResourceOwner {
  char pad00[0x8c];
  StateResource *resource;
  u8 owned;
} StateResourceOwner;

typedef struct StateBuffer {
  char pad00[0x1c];
  void *data;
  int handle;
} StateBuffer;

typedef struct StateSource {
  char pad00[0x6c];
  u8 unk6c;
} StateSource;

typedef struct StateSelection {
  char pad00[0x58];
  StateSource *source;
  char pad5c[0xc];
  int mode;
  char pad6c[0x10];
  u8 unk7c;
  char pad7d[0x7];
  u8 unk84;
} StateSelection;

typedef struct StateBanks {
  char pad00[0xf4];
  int values[4];
  int banks[4][2][11];
} StateBanks;

typedef struct BatchSource {
  char pad00[0x40];
  int unk40;
  char pad44[0xc];
} BatchSource;

typedef struct BatchOwner {
  char pad00[0x7a4];
  BatchSource *items;
  int count;
} BatchOwner;

typedef struct BatchItem {
  char *vtable;
  char pad04[0xc];
  char data[64];
  int unk50;
  int unk54;
  int unk58;
  int unk5c;
  char unk60;
  char pad61[0xf];
} BatchItem;

typedef struct CommandWriter {
  char pad00[0x4];
  int unk04;
  char pad08[0x20];
  u32 *cursor;
} CommandWriter;

typedef struct TransformState {
  char pad00[0x40];
  Float4 position;
  Float4 initial;
  Float4 source[4];
  Float4 matrix[4];
  Float4 copy[4];
  char pad120[0x324];
  void *unk444;
  char pad448[0x18];
  int unk460;
  char unk464;
  char unk465;
  char pad466[0x56];
  char unk4bc;
  char pad4bd[0x23];
  int unk4e0;
  char pad4e4[0x4];
  char unk4e8;
} TransformState;

typedef struct ActorVectors {
  char pad00[0x40];
  Float4 first;
  char pad50[0x10];
  Float4 second;
} ActorVectors;

typedef struct ViewSource {
  Float4 frame[2];
  float unk20;
  float unk24;
  char pad28[0x8];
  Float4 axes[2];
  Float4 slots[2];
  Float4 payload;
} ViewSource;

typedef struct ViewTarget {
  char pad00[0x1d0];
  Float4 rows[3];
} ViewTarget;

#endif
