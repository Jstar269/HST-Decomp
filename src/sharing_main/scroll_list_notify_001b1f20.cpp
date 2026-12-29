/* HSTMATCH module=hstp_trans_main.prx start=0x001b1f20 end=0x001b1f64 symbol=FUN_001b1f20 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): KakManager type with its own list in place of a volatile count; exact match verified; names and types await human review. */
#include "hst/kak_manager.h"

extern "C" {
void FUN_0020d594(int *row, int *top, int count, int visible, int step, int wrapped);
void FUN_001bcfbc(KakPages *);
}

enum { VISIBLE_ROWS = 6 };

/* Moves the cursor of the prize list by `step` and brings the page up to date. */
extern "C" void FUN_001b1f20(KakManager *self, int step)
{
    FUN_0020d594(&self->unk2c0, &self->unk2c8, self->prizes.count, VISIBLE_ROWS, step, 0);
    FUN_001bcfbc(&self->pages);
}
