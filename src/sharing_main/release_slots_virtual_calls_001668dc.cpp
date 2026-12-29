/* HSTMATCH module=hstp_trans_main.prx start=0x001668dc end=0x001669a4 symbol=FUN_001668dc lang=c++ */
/* Clone of src/eboot/release_slots_virtual_calls_0015a304.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: byte flag unsigned char (lbu), the two indirect calls written as C++ virtual calls (slot 3), readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/panel_host.h"

extern "C" void FUN_001669a4(...);

/* The two owned widgets; slot 3 releases their resources. */
struct Widget {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
};

/* Release the widgets and hand each slot object back, unless the panel is in one of the busy states. */
extern "C" void FUN_001668dc(PanelHost *self)
{
  Widget *widget;
  int i;
  
  if ((self->unk1c == 0) ||
     ((self->unk18 == 0 && self->state != 8 && self->state != 3))) {
    if (self->widgetA != 0) {
      ((Widget *)self->widgetA)->v3();
    }
    widget = (Widget *)self->widgetB;
    if (widget != 0) {
      widget->v3();
    }
    for (i = 0; i < PANEL_HOST_SLOTS; i++) {
      if (self->slot[i] != 0) {
        FUN_001669a4(self,self->slot[i],i);
      }
    }
  }
}
