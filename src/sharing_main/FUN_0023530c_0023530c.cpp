/* HSTMATCH module=hstp_trans_main.prx start=0x0023530c end=0x00235358 symbol=FUN_0023530c lang=c++ */
/* Clone of src/eboot/FUN_00225d98_00225d98.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mode_parts.h"

struct GameOwner;
extern "C" void FUN_00108f54(GameOwner *, int);

struct GameObject {
  virtual ~GameObject();
  virtual void Init(int);
};

struct GameOwner {
  char pad_00[0x5c];
  unsigned char flag; /* 0x5c */
  char pad_5d[0x1b];
  GameObject *child;  /* 0x78 */
};

/* Switch on the first part: set its flag and initialise its child object. */
extern "C" void FUN_0023530c(ModeObj *self)
{
  GameOwner *owner;
  unsigned char flag = 1;
  
  owner = (GameOwner *)self->parts->part00;
  FUN_00108f54(owner,flag);
  owner->flag = flag;
  owner->child->Init(1);
}
