/* HSTMATCH module=EBOOT.BIN start=0x0017168c end=0x00171714 symbol=FUN_0017168c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): CharacterMenu type, a loop for the sum and an early return; exact match verified; names and types await human review. */
#include "hst/character_menu.h"

struct SoundPlayer;

enum { SOUND_BONUS = 0x58, BONUS_LEAST = 5 };

extern "C" {
void FUN_001b1f84(SoundPlayer *, int *handle);
int FUN_001b2bb8(SoundPlayer *, int sound);
extern SoundPlayer DAT_0034179c;
}

/* Plays the sound of the outfit bonus when the five bonus values add up to at least five. */
extern "C" void FUN_0017168c(CharacterMenu *self)
{
    int total = 0;
    for (int i = 0; i < 5; i++)
        total += self->bonus[i];
    if (total < BONUS_LEAST)
        return;
    if (self->bonusSound >= 0)
        FUN_001b1f84(&DAT_0034179c, &self->bonusSound);
    self->bonusSound = FUN_001b2bb8(&DAT_0034179c, SOUND_BONUS);
}
