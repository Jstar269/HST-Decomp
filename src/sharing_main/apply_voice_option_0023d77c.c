/* HSTMATCH module=hstp_trans_main.prx start=0x0023d77c end=0x0023d948 symbol=FUN_0023d77c lang=c99 */
/* Reconstruction by an AI agent: port of apply_voice_option_0022d67c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/voice_option_screen.h"

extern int DAT_0039bc88[];
extern char DAT_0039bd80[];
extern char DAT_0039bdac[];
extern char DAT_0039bdd4[];
extern unsigned int DAT_003eaad8;
extern char DAT_003b3e6c;
extern char DAT_003b7ebc;
extern void *FUN_00010184(int, int);
extern void FUN_000104e0(void *);
extern void FUN_000143b0(void *, void *, int);
extern void FUN_0001bb2c(void *, void *, int);
extern void FUN_0001c5f4(void *, void *);
extern void FUN_0001c73c(void *);
extern void *FUN_0001c848(void);
extern unsigned int FUN_0001c8a0(void);
extern void FUN_001c04c4(void *);
extern void FUN_001c1198(void *);
extern void FUN_001c1268(void *, int);
extern void FUN_001c1338(void *);
extern void FUN_001c1394(void *, int);
extern void FUN_001c142c(void *);
extern void FUN_001c20b8(void *);

static inline int *voice_entry(int index)
{
  return &DAT_0039bc88[index];
}

void FUN_0023d77c(VoiceOptionScreen *self)
{
  void *temporary;
  void *buffer;
  unsigned int buffer_size;
  int current;
  int selected;
  unsigned char text[256];

  selected = self->choices[self->selection];
  FUN_001c20b8(&DAT_003eaad8);
  FUN_001c04c4(&DAT_003eaad8);
  current = self->current;
  if (current == -1) {
    temporary = FUN_00010184(0x40, 0xccccc);
    FUN_0001bb2c(&DAT_003b3e6c, temporary, 0xccccc);
    FUN_001c1198(&DAT_003eaad8);
    buffer = FUN_0001c848();
    buffer_size = FUN_0001c8a0();
    FUN_0001bb2c(&DAT_003b3e6c, buffer, buffer_size);
    FUN_000104e0(temporary);
  }
  if (self->current != selected) {
    FUN_001c1338(&DAT_003eaad8);
    FUN_001c142c(&DAT_003eaad8);
    if (selected < 0xf) {
      if (selected == 0xe)
        FUN_000143b0(text, DAT_0039bd80, selected);
      else
        FUN_000143b0(text, DAT_0039bdac, selected);
      FUN_0001c5f4(&DAT_003b7ebc, text);
      FUN_001c1268(&DAT_003eaad8, selected);
      FUN_0001c73c(&DAT_003b7ebc);
    } else {
      int *entry = voice_entry(selected - 0xf);
      FUN_000143b0(text, DAT_0039bdd4, *entry);
      FUN_0001c5f4(&DAT_003b7ebc, text);
      FUN_001c1394(&DAT_003eaad8, *entry);
      FUN_0001c73c(&DAT_003b7ebc);
    }
  }
  self->current = selected;
  self->unkac = 0;
}
