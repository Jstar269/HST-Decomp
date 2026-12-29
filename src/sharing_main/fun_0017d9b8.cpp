/* HSTMATCH module=hstp_trans_main.prx start=0x0017d9b8 end=0x0017da40 symbol=FUN_0017d9b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): CharacterMenu type, a loop for the sum and an early return; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

struct SoundPlayer;

enum { SOUND_BONUS = 0x58, BONUS_LEAST = 5 };

extern "C" {
void FUN_001c0018(SoundPlayer *, int *handle);
int FUN_001c0ce8(SoundPlayer *, int sound);
extern SoundPlayer DAT_003eaad8;
}

/* Plays the sound of the outfit bonus when the five bonus values add up to at least five. */
extern "C" void FUN_0017d9b8(CharacterMenu *self)
{
    int total = 0;
    for (int i = 0; i < 5; i++)
        total += self->bonus[i];
    if (total < BONUS_LEAST)
        return;
    if (self->bonusSound >= 0)
        FUN_001c0018(&DAT_003eaad8, &self->bonusSound);
    self->bonusSound = FUN_001c0ce8(&DAT_003eaad8, SOUND_BONUS);
}
