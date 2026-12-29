/* HSTMATCH module=EBOOT.BIN start=0x00170344 end=0x0017049c symbol=FUN_00170344 lang=c99 */
/* Clone of src/sharing_main/update_entry_data_0017c590.c (hstclone.py tag u4r2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the outfit callbacks and four-short payload; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct { u16 ids[4]; } OutfitIds;

typedef struct {
  OutfitIds parts;
  u8 unk8;
  u8 unk9;
  u8 unka;
} Outfit;

typedef struct {
  char pad00[0x178];
  void *preview;
  char pad17c[0x3ec - 0x17c];
  Outfit *(*getOutfit)(int, int);
  char pad3f0[0x550 - 0x3f0];
  int (*getCostume)(int);
  char pad554[4];
  int (*getShown)(void);
  char pad55c[0x59c - 0x55c];
  u8 outfitSaved;
  char pad59d;
  Outfit outfit;
} OutfitMenu;

extern void FUN_0016fd94(OutfitMenu *);
extern void FUN_0017c204(void *);
extern void FUN_0017d590(void *, int *, int, int);
extern void FUN_001b34b4(void *);
extern void *DAT_0034179c;

void FUN_00170344(OutfitMenu *self, int save)
{
  int id;
  int costume;
  int arr[6];

  if (save != 0) {
    Outfit *dst;
    self->outfitSaved = 0;
    id = self->getShown();
    costume = self->getShown();
    costume = self->getCostume(costume);
    dst = self->getOutfit(id, costume);
    dst->parts = self->outfit.parts;
    dst->unk8 = self->outfit.unk8;
    dst->unk9 = self->outfit.unk9;
    dst->unka = self->outfit.unka;
  } else {
    Outfit *src;
    int i;
    self->outfitSaved = 0;
    id = self->getShown();
    costume = self->getShown();
    costume = self->getCostume(costume);
    src = self->getOutfit(id, costume);
    for (i = 0; i < 6; i++)
      arr[i] = 0x7fffffff;
    for (i = 0; i < 4; i++)
      arr[i + 1] = src->parts.ids[i];
    FUN_0017d590(self->preview, arr, 0, 0);
  }
  FUN_0016fd94(self);
  FUN_001b34b4(&DAT_0034179c);
  FUN_0017c204(self->preview);
}
