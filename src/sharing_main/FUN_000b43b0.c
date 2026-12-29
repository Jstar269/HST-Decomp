/* HSTMATCH module=hstp_trans_main.prx start=0x000b43b0 end=0x000b43f0 symbol=FUN_000b43b0 lang=c99 */
/* Clone of src/eboot/FUN_000b13c4.c (hstclone.py tag c32): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the player extension to reach the optional object; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

typedef struct {
  char pad00[0xf0];
  int unkf0;
} PlayerData;

int FUN_000b43b0(PlayerObj *player)
{
  PlayerData *obj = (PlayerData *)player->unk5bc->unk58;
  int v = obj ? obj->unkf0 : -1;
  if (v >= 0x48 && v < 0x4a) return 1;
  return 0;
}
