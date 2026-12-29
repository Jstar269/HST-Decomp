/* HSTMATCH module=hstp_trans_main.prx start=0x0011fc00 end=0x0011fc80 symbol=FUN_0011fc00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): SpriteNode of hst/sprite_group.h and its MoveTo in place of a second read through a cast; exact match verified; names and types await human review. */
#pragma RTTI off
#include "hst/sprite_group.h"

/* Puts a sprite against the right edge of another one, centred on its height. */
extern "C" void FUN_0011fc00(SpriteNode *sprite, SpriteNode *other)
{
    sprite->MoveTo(other->x1, other->y0 + (other->Height() - sprite->Height()) / 2);
}
