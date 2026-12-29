/* HSTMATCH module=hstp_trans_main.prx start=0x0029a220 end=0x0029a28c symbol=FUN_0029a220 lang=c++ */
/* Clone of src/eboot/virtual_pointer_adjust_00288a84.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mode_obj.h"

/* The object that contains the mode object, as its second base. */
struct ContainerHead {
  char pad00[0xe0];
};
struct ModeContainer : ContainerHead, VirtualModeObj {
};

/* In mode 2 or 3 return the containing object (null stays null), otherwise null. */
extern "C" ModeContainer *FUN_0029a220(VirtualModeObj *self)
{
  int mode;
  bool match;
  mode = self->mode();
  match = mode == 2;
  if (!match) {
    mode = self->mode();
    match = mode == 3;
  }
  if (match) {
    return static_cast<ModeContainer *>(self);
  }
  return 0;
}
