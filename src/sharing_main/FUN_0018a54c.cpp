/* HSTMATCH module=hstp_trans_main.prx start=0x0018a54c end=0x0018a620 symbol=FUN_0018a54c lang=c++ */
/* Clone of src/eboot/FUN_0017de58.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent: typed the float stack record and modeled the singleton member call; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/slot_mgr.h"

extern "C" SlotSettings *FUN_00177ea4();

/* Record looked up by id: a direction vector at 0x04. */
struct DirRec {
  char pad00[4];
  float x, y, z;
};

/* Character record looked up by id; byte 0x24 selects the mode. */
struct InfoRec {
  char pad00[0x24];
  u8 flag;
};

struct Receiver {
  void FUN_00198214(float,float,float,int *,int,int,int,float *);
};

extern "C" Receiver *FUN_00197fb4();
extern "C" InfoRec *FUN_0019fc84(u32);
extern "C" DirRec *FUN_00212c68(u32);

/* Hand slot `slot`'s sub-object, the id's direction and the settings position to the receiver. */
extern "C" void FUN_0018a54c(SlotMgr *self,u32 id,int slot)
{
  SlotSettings *settings;
  DirRec *dir;
  InfoRec *info;
  u32 mode;
  float x;
  float z;
  float y;
  float pos[4];
  
  settings = FUN_00177ea4();
  dir = FUN_00212c68(id);
  info = FUN_0019fc84(id);
  if (info->flag == '\0') {
    mode = 4;
  }
  else {
    mode = 2;
  }
  x = settings->pos[0];
  z = settings->pos[2];
  y = settings->pos[1];
  pos[0] = x;
  pos[1] = y;
  pos[2] = z;
  pos[3] = 0.0f;
  FUN_00197fb4()->FUN_00198214(dir->x,dir->y,dir->z,
                               self->entries[slot]->sub,id,slot,mode,
                               pos);
}
