/* HSTMATCH module=hstp_trans_main.prx start=0x00069ea8 end=0x00069f44 symbol=FUN_00069ea8 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/FUN_00068a54.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the layers of the containers are those of hst/container_layers.h; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/container_layers.h"

extern "C" {
void FUN_00000a00(void *);
void FUN_0006cf54(void *tree, int flag);
void FUN_0006d2a4(void *list, int flag);
}

struct TreeData {
  char data[0x10];
  ~TreeData() { FUN_0006cf54(this, 0); }
};
struct EntryData {
  char data[0xc];
  ~EntryData() { FUN_0006d2a4(this, 0); }
};

struct Emitters {
  char unk0[8];
  Vector<EntryData> entries;   /* 0x08 */
  Map<TreeData> map;      /* 0x14 */
};
struct Obj {
  int unk0;
  Emitters emitters; /* 0x04 */
};

/* Deleting destructor. */
extern "C" Obj *FUN_00069ea8(Obj *self, short flag)
{
  if (self != 0) {
    self->emitters.~Emitters();
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
