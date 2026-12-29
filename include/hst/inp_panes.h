/* Layout panes of the 0xee000 sources: the shared PaneBase header and the replay / slot / small pane layouts. */
#ifndef HST_INP_PANES_H
#define HST_INP_PANES_H

#define REPLAY_LAYER_COUNT 5
#define REPLAY_ITEM_COUNT 12
#define SLOT_PANE_ITEM_COUNT 14
#define SLOT_PANE_COLUMNS 5
#define SMALL_PANE_ITEM_COUNT 4

/* Base of the layout panes (constructed by FUN_00102e38): vtable pointer and a flag; the draw functions do nothing while it is set. */
typedef struct PaneBase {
  void *vtbl;                   /* 0x00 */
  char pad04[0x50];
  unsigned char hidden;         /* 0x54 */
  char pad55[3];
} PaneBase;                     /* size 0x58 */

/* Sub-layout loaded by FUN_001039d8; it has virtual methods (slot 1 takes a hidden flag), a float lives at 0x64. */
typedef struct PaneLayer {
  char pad0[0x64];
  float offset;                 /* 0x64 */
} PaneLayer;

/* Layout item found by name with FUN_001026b8; words 0x24 and 0x28 hold its range. */
typedef struct PaneItem {
  char pad0[0x20];
  void *unk20;                  /* 0x20 drawing pane of the item */
  int unk24;                    /* 0x24 */
  int unk28;                    /* 0x28 */
} PaneItem;

/* One row of the tables that map pane items to layers: layer index, item name, and the item's word 0x24. */
typedef struct PaneItemDef {
  int layer;                    /* index into the pane's layers */
  char *name;
  int value;                    /* receives PaneItem.unk24 */
} PaneItemDef;

/* The items a pane keeps. The compiled code shows an index of another type than the loop counters
   (compare PartList in screen_part.h); C sources see a plain array. */
#ifdef __cplusplus
template <class T, int count>
struct PaneList {
  T item[count];
  T &operator[](long index) { return item[index]; }
};
#define PANE_LIST(T, name, count) PaneList<T, count> name
#else
#define PANE_LIST(T, name, count) T name[count]
#endif

/* Replay pane (layout inp_replay.lay): five layers and twelve items. */
typedef struct ReplayPane {
  PaneBase base;                /* 0x00 */
  int unk58;
  PANE_LIST(PaneLayer *, layer, REPLAY_LAYER_COUNT); /* 0x5c */
  PANE_LIST(PaneItem *, item, REPLAY_ITEM_COUNT); /* 0x70 */
  void *unkA0;                  /* 0xa0 copy of item[10]->unk20 */
} ReplayPane;

/* Indices into SlotPane.item. */
enum { SLOT_ITEM_NUMBER = 2, SLOT_ITEM_MODE = 3, SLOT_ITEM_ROW_A = 4, SLOT_ITEM_ROW_B = 9 };

/* Slot pane: one layer, fourteen items (two selector items, then two rows of five slot items). */
typedef struct SlotPane {
  PaneBase base;                /* 0x00 */
  PaneLayer *layer[1];          /* 0x58 */
  PANE_LIST(PaneItem *, item, SLOT_PANE_ITEM_COUNT); /* 0x5c */
} SlotPane;

/* Small pane: one layer, four items. */
typedef struct SmallPane {
  PaneBase base;                /* 0x00 */
  PaneLayer *layer[1];          /* 0x58 */
  PANE_LIST(PaneItem *, item, SMALL_PANE_ITEM_COUNT); /* 0x5c */
  int unk6c;                    /* 0x6c */
  int unk70;                    /* 0x70 */
} SmallPane;

typedef struct SixItemGroup {
  void *items[6];
  int unk18, unk1c, unk20;
  char unk24;
  char pad25[3];
  int unk28;
} SixItemGroup;

typedef struct SixItemOwner {
  void *vtable;
  char pad04[0x38];
  SixItemGroup *group;
} SixItemOwner;

typedef struct LobbyAddPane {
  PaneBase base;
  int unk58;
  int timer;
  PaneLayer *layers[1];
  PANE_LIST(PaneItem *, items, 3);
  int unk70;
  char unk74;
} LobbyAddPane;

typedef struct PaneWidget {
  char pad00[0x78];
  float unk78;
} PaneWidget;

typedef struct LayoutBase {
  void *vtable;
  char pad04[0xd0 - 4];
  int baseOffset;
} LayoutBase;

typedef struct LayoutOwner {
  LayoutBase *layout;
  char pad04[0x7c - 4];
  void *vtable;
  PaneBase base;
} LayoutOwner;

typedef struct PaneContext {
  char pad00[0x138];
  int unk138;
} PaneContext;

typedef struct PaneControl {
  void *vtable;
  char pad04[0x4c];
  unsigned char unk50;
  unsigned char unk51;
  unsigned char unk52;
  unsigned char unk53;
  unsigned unk54;
} PaneControl;

typedef struct ResetSlot {
  unsigned char unk00;
  char pad01[0x3];
  int unk04;
  int unk08;
  int key;
  int unk10;
  char pad14[0xc];
  int unk20;
  int unk24;
  int unk28;
  float unk2c;
  int unk30;
  int unk34;
  int unk38;
  char pad3c[0x4];
} ResetSlot;

typedef struct ResetSlotTable {
  char pad00[0x30];
  ResetSlot slots[32];
  char pad830[0x40];
  unsigned char dirty;
} ResetSlotTable;

typedef struct ImageMetrics {
  char pad00[0x4];
  int handle;
  int width;
  int height;
  float invWidth;
  float invHeight;
} ImageMetrics;

typedef struct LobbyGoPane {
  void *vtable;
  char pad04[0x50];
  int unk54;
  char pad58[0x8];
  int unk60;
  PANE_LIST(PaneLayer *, layers, 5);
  PANE_LIST(PaneItem *, items, 9);
  char unk9c;
} LobbyGoPane;

typedef struct PairPane {
  char pad00[0x168];
  PaneItem *items[4];
  char pad178[0x80];
  unsigned unk1f8;
  char pad1fc[0x8];
  unsigned char selected[2];
  char pad206[0xa];
  unsigned char unk210;
  char pad211[0x3];
  int mode;
  unsigned char unk218;
} PairPane;

#ifdef __cplusplus
struct ConfirmWidgetBase {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void SetState(int);
  virtual void SetSize(float);
};

struct ConfirmWidget : ConfirmWidgetBase {
  char pad04[0xd8 - 4];
  int unkd8;
  char paddc[0x114 - 0xdc];
  char unk114;
};

typedef struct ConfirmPage1 {
  void *layout;
  void *groups[7];
  int panes[47][5];
  int items[3][3];
  int unk3f0[3];
  ConfirmWidget *widget;
} ConfirmPage1;

typedef struct ConfirmPage2 {
  void *layout;
  void *groups[10];
  int panes[104][5];
  int items[50][3];
} ConfirmPage2;

typedef struct ConfirmPage3 {
  void *layout;
  void *groups[8];
  int panes[106][5];
  int items[13][3];
  int unk908[3];
  ConfirmWidget *widget;
  unsigned color;
  unsigned dimColor;
} ConfirmPage3;

typedef struct ConfirmPage4 {
  void *layout;
  void *groups[1];
  int panes[1][5];
  int unk1c[3];
} ConfirmPage4;

typedef struct LastConfirm {
  int unk00;
  ConfirmPage1 *page1;
  ConfirmPage2 *page2;
  ConfirmPage3 *page3;
  ConfirmPage4 *page4;
  int unk14;
  int unk18;
  void *overlay;
} LastConfirm;
#endif

#endif
