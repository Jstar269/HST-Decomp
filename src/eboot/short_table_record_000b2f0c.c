/* HSTMATCH module=EBOOT.BIN start=0x000b2f0c end=0x000b2fc0 symbol=FUN_000b2f0c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): selected the character flag table and slot id using the own-face nibble; exact match verified; names and types await human review. */
#include "hst/chara_player.h"
#include "hst/char_model.h"

typedef struct {
  char pad00[0x50];
  unsigned char flags[24];
} CharacterFlags;

typedef struct {
  CharacterFlags *data;
  int unk04;
  int unk08;
} CharacterTable;

typedef struct {
  short id;
  char pad02[0x120 - 2];
} SlotInfo;

extern unsigned char *DAT_00338b08;
extern CharacterTable *DAT_0034a7e8;
extern SlotInfo DAT_0034180e[];
extern ItemEntry *FUN_000d8c24(unsigned char *, int, int);

CharacterFlags *FUN_000b2f0c(CharaPlayer *self)
{
  short *chara = self->chara;
  int chara_id = *chara;
  ItemEntry *rec = FUN_000d8c24(DAT_00338b08, 0, chara_id);
  int kind = rec->ownFace;
  CharacterTable *tbl = &DAT_0034a7e8[kind != 0];
  int id;
  if (kind == 0) {
    id = chara_id;
  } else {
    id = DAT_0034180e[self->slot].id;
  }
  return &tbl->data[id];
}
