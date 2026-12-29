/* HSTMATCH module=hstp_trans_main.prx start=0x000b6da8 end=0x000b6e80 symbol=FUN_000b6da8 lang=c99 */
/* Clone of src/eboot/event_store_gate_000b3b90.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: DAT_003e19f8 and the flag at +0x1b4 typed as bytes, the gate split into gate = DAT != 0 then gate = (flag1b4 != 0) ^ 1 with an int gate; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/chara_player.h"

/* Game object: the sound manager pointer sits at 0xa8. */
typedef struct GameSound {
  char pad00[0xa8];
  void *sound;               /* 0xa8 */
} GameSound;

/* Table of per-slot sound records. */
typedef struct SoundWorld {
  char pad00[0x780];
  u32 unk780;                /* 0x780 */
} SoundWorld;

/* Record of the sound last played for a slot. */
typedef struct SoundRecord {
  char pad00[0x68];
  int sound;                 /* 0x68 */
  char flag;                 /* 0x6c */
  char pad6d[3];
  u32 unk70;                 /* 0x70 */
} SoundRecord;

extern GameSound *DAT_003e19f0;
extern u8 DAT_003e19f8;
extern SoundWorld *DAT_003e1e30;
extern SoundRecord * FUN_000c8538();
extern int FUN_001c31b4();

/* Play sound `sound` for the player and remember it (unless the player is in state 7); also log it in the slot record. */
void FUN_000b6da8(CharaPlayer *self,int sound,u32 flag)
{
  int gate;
  SoundRecord *record;

  if ((sound != SOUND_NONE) &&
     (FUN_001c31b4(DAT_003e19f0->sound,self->slot,sound,
                   flag), self->state != 7)) {
    self->last_sound = sound;
    self->last_sound_flag = (char)flag;
    gate = DAT_003e19f8 != 0;
    if (gate) {
      gate = (self->flag1b4 != 0) ^ 1;
    }
    if (((gate) && (DAT_003e1e30 != 0)) && (sound != SOUND_NONE)) {
      record = FUN_000c8538(DAT_003e1e30,self->slot);
      record->unk70 = DAT_003e1e30->unk780;
      record->sound = sound;
      record->flag = (char)flag;
    }
  }
}
