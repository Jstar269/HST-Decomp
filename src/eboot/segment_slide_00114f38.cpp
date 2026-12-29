/* HSTMATCH module=EBOOT.BIN start=0x00114f38 end=0x00114fb8 symbol=FUN_00114f38 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): SpriteNode of hst/sprite_group.h and its MoveTo in place of a second read through a cast; exact match verified; names and types await human review. */
#pragma RTTI off
#include "hst/sprite_group.h"

/* Puts a sprite against the right edge of another one, centred on its height. */
extern "C" void FUN_00114f38(SpriteNode *sprite, SpriteNode *other)
{
    sprite->MoveTo(other->x1, other->y0 + (other->Height() - sprite->Height()) / 2);
}
