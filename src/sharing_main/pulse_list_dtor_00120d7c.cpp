/* HSTMATCH module=hstp_trans_main.prx start=0x00120d7c end=0x00120e40 symbol=__dt__9PulseListFv lang=c++ vtables=0x003b11d0 helpers=@112@304@__dt__9PulseListFv@0x00121d58-0x00121d68,FUN_00110f4c@0x00110f4c-0x00110f78,@112@304@Update__9PulseListFv@0x00121d68-0x00121d78,@112@304@Setup__9PulseListFv@0x00121d78-0x00121d88 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the real C++ destructor in place of raw vtable and offset stores; exact match verified; names and types await human review. */
/* Destructor of the pulsing list: ends its shared ListGroup (the mode list and the sprite group) when it is the whole object. */
#define HST_SHARING_MAIN
#pragma RTTI off
#include "hst/sprite_group.h"

PulseList::~PulseList() {}
