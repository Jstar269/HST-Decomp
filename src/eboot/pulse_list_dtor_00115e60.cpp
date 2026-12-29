/* HSTMATCH module=EBOOT.BIN start=0x00115e60 end=0x00115f24 symbol=__dt__9PulseListFv lang=c++ vtables=0x00307f04 helpers=@112@304@__dt__9PulseListFv@0x00116e3c-0x00116e4c,@112@304@Update__9PulseListFv@0x00116e4c-0x00116e5c,@112@304@Setup__9PulseListFv@0x00116e5c-0x00116e6c */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the real C++ destructor in place of raw vtable and offset stores; exact match verified; names and types await human review. */
/* Destructor of the pulsing list: ends its shared ListGroup (the mode list and the sprite group) when it is the whole object. */
#pragma RTTI off
#include "hst/sprite_group.h"

PulseList::~PulseList() {}
