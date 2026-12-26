/* HSTMATCH module=hstp_trans_main.prx start=0x001fa51c end=0x001fa630 symbol=FUN_001fa51c lang=c++ */
/* Reconstruction by an AI agent: port of update_player_flags_001ec210.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Rect { char pad[0xe]; unsigned short flags; };
struct RectList { char pad[0x10]; Rect **rects; int count; };
struct Scene { char pad[0x54]; RectList *list; };
struct Settings { char pad[0x4c]; unsigned char flag; };
struct Notify { virtual void d0(); virtual void m(int); };
struct Pane { char pad[0x24]; int unk24; int unk28; };
struct Menu {
  char pad0[0x60];
  Notify *notify;     /* 0x60 */
  char pad64[0xc0 - 0x64];
  void *unkc0;        /* 0xc0 */
  void *unkc4;        /* 0xc4 */
  char padc8[0xd0 - 0xc8];
  Pane *pane;         /* 0xd0 */
  char padd4[0x134 - 0xd4];
  int unk134;         /* 0x134 */
};

extern "C" {
extern Settings *DAT_003e19f0;
extern Scene *DAT_003ea8ec;
extern const char DAT_002d0050[];
extern const char DAT_002d005c[];
extern const char DAT_002d0090[];
extern void FUN_001f6e3c(const char *, ...);
extern void FUN_00105470(void *, bool);
extern void FUN_00108a2c(Menu *);
}

/* Refresh the menu from the selection flags: notify, toggle the two widgets and set the pane values. */
extern "C" void FUN_001fa51c(Menu *self)
{
  unsigned char flag;
  int v;
  int b;
  Pane *pane;

  flag = DAT_003e19f0->flag;
  if (!(DAT_003ea8ec->list->count > 0)) {
    FUN_001f6e3c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
    for (;;) {
    }
  }
  v = (*DAT_003ea8ec->list->rects)->flags & 3;
  b = (flag | (unsigned char)((v != 0) ^ 1)) != 0;
  self->notify->m(b);
  FUN_00105470(self->unkc0, (self->unk134 != 0) || b);
  FUN_00105470(self->unkc4, (self->unk134 == 0) || b);
  v = self->unk134 != 0 ? 0 : 0x16;
  pane = self->pane;
  pane->unk24 = v;
  pane->unk28 = v;
  FUN_00108a2c(self);
}
