/* HSTMATCH module=hstp_trans_main.prx start=0x000b603c end=0x000b6164 symbol=FUN_000b603c lang=c99 */
/* Reconstruction by an AI agent: port of short_table_record_000b2f0c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0037a6cc[];
extern const char DAT_0037afa0[];
extern const char DAT_0037a704[];
extern void FUN_00097e3c(const char *, ...);
extern const char DAT_002d00f0[];
extern const char DAT_002d00c8[];
extern const char DAT_002d00bc[];
#include "hst/chara_player.h"

extern unsigned char *DAT_003e1e48;

struct Records { int base; unsigned count; int capacity; };
extern struct Records *DAT_003f3b18;
struct CharacterSlot { short id; char pad[0x11e]; };
extern struct CharacterSlot DAT_003eab46[];
struct Character { char pad[98]; signed char kind : 4; };
extern struct Character *FUN_000dca74(unsigned char *, int, int);

/* Address of the 0x68-byte table record for the player's character (or the slot's own id when the kind is non-zero). */
int FUN_000b603c(CharaPlayer *self)
{
  short *chara = self->chara;
  int chara_id = *chara;
  struct Character *rec = FUN_000dca74(DAT_003e1e48, 0, chara_id);
  int kind = rec->kind;
  struct Records *tbl = &DAT_003f3b18[kind != 0];
  int id;
  if (kind == 0) {
    id = chara_id;
  } else {
    id = DAT_003eab46[self->slot].id;
  }
  if (!(id >= 0 && (unsigned)id < tbl->count)) { FUN_00097e3c(DAT_0037a6cc, DAT_0037afa0, DAT_0037a704, 12374); for (;;) {} }
  if (!(id >= 0 && (unsigned)id < tbl->count)) { FUN_00097e3c(DAT_002d00f0, DAT_002d00c8, DAT_002d00bc, 67); for (;;) {} }
  return tbl->base + id * 0x68;
}
