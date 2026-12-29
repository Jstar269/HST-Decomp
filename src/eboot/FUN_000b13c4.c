/* HSTMATCH module=EBOOT.BIN start=0x000b13c4 end=0x000b1404 symbol=FUN_000b13c4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use the player extension to reach the optional object; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

typedef struct {
  char pad00[0xf0];
  int unkf0;
} PlayerData;

int FUN_000b13c4(PlayerObj *player)
{
  PlayerData *obj = (PlayerData *)player->unk5bc->unk58;
  int v = obj ? obj->unkf0 : -1;
  if (v >= 0x48 && v < 0x4a) return 1;
  return 0;
}
