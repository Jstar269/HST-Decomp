/* HSTMATCH module=EBOOT.BIN start=0x00288a84 end=0x00288af0 symbol=FUN_00288a84 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mode_obj.h"

/* The object that contains the mode object, as its second base. */
struct ContainerHead {
  char pad00[0xe0];
};
struct ModeContainer : ContainerHead, VirtualModeObj {
};

/* In mode 2 or 3 return the containing object (null stays null), otherwise null. */
extern "C" ModeContainer *FUN_00288a84(VirtualModeObj *self)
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
