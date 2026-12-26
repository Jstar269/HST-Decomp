/* HSTMATCH module=hstp_trans_main.prx start=0x000d4e34 end=0x000d5014 symbol=FUN_000d4e34 lang=c++ */
/* Reconstruction by an AI agent: port of init_effects_000d1238.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0037c690[];
extern const char DAT_0037d128[];
extern const char DAT_0037c6c8[];
extern "C" void FUN_000cb244(const char *, ...);

extern "C" int DAT_0037d008[];
extern "C" char DAT_0037d018[];
extern "C" char DAT_0037d04c[];
extern "C" char DAT_0037d080[];
extern "C" char DAT_0037d0a8[];
extern "C" char DAT_0037d0d8[];
extern "C" char DAT_0037d0f8[];

extern "C" void *FUN_00000bcc(unsigned int);
extern "C" void *FUN_00051908(void *, void *, int);
struct Tag {
  char c;
};

extern "C" void FUN_0007021c(void **, void **, Tag);
extern "C" void *FUN_00057840(void *, char *, char *, int, int, int, int);
extern "C" void FUN_00057ff4(void *, int, char *, int, int);
extern "C" void *FUN_000ea80c(void *, void *, int);
extern "C" void FUN_000ebfc0(void *, void *);
extern "C" void FUN_0001ef34(void *, void *);

struct Obj {
  char pad0[0xc8];
  void **items;           /* 0xc8, growable array of created items */
  unsigned int count;     /* 0xcc */
  unsigned int cap;       /* 0xd0 */
  void *unk0d4;
  char pad1[0x130 - 0xd8];
  char data130[0x50];
  void *unk180;
  char pad2[0x190 - 0x184];
  void *unk190;
  void *unk194;
};

#define ITEM_COUNT 4   /* items created from the first table */

/* Create the owned objects: four items pushed into the item array, then the remaining sub-objects. */
extern "C" void FUN_000d4e34(struct Obj *self)
{
  unsigned int i;
  void *item;
  void *p;

  i = 0;
  do {
    p = FUN_00000bcc(0x48);
    if (p != 0)
      p = FUN_00051908(p, (void *)DAT_0037d008[i], 0);
    item = p;
    if (self->count < self->cap) {
      self->count++;
      self->items[self->count - 1] = item;
    } else {
      FUN_0007021c((void **)&self->items, &item, Tag());
    }
    i++;
  } while (i < ITEM_COUNT);

  p = FUN_00000bcc(0x48);
  if (p != 0)
    p = FUN_00051908(p, DAT_0037d018, 0);
  self->unk0d4 = p;

  p = FUN_00000bcc(0x1b0);
  if (p != 0)
    p = FUN_00057840(p, DAT_0037d04c, DAT_0037d080, 0, 0, 0, 0);
  self->unk190 = p;

  p = FUN_00000bcc(0x1b0);
  if (p != 0)
    p = FUN_00057840(p, DAT_0037d0a8, DAT_0037d0d8, 0, 0, 0, 0);
  self->unk194 = p;
  FUN_00057ff4(p, 0, DAT_0037d0f8, 0, 0);

  if (!(self->unk190)) { FUN_000cb244(DAT_0037c690, DAT_0037d128, DAT_0037c6c8, 3160); for (;;) {} }
  p = FUN_00000bcc(0x100);
  if (p != 0)
    p = FUN_000ea80c(p, self->unk0d4, 8);
  self->unk180 = p;
  FUN_000ebfc0(p, self->data130);
  FUN_0001ef34(self, self->unk180);
}
