/* HSTMATCH module=EBOOT.BIN start=0x0027ff98 end=0x0027ffa0 symbol=FUN_0027ff98 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the four-word cell of the menu header in place of a one-field struct; exact match verified; names and types await human review. */
#include "hst/main_menu.h"

extern "C" void FUN_0027ff98(MenuCell *self)
{
  self->c = 0;
}
