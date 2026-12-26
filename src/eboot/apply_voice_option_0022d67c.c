/* HSTMATCH module=EBOOT.BIN start=0x0022d67c end=0x0022d848 symbol=FUN_0022d67c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/voice_option_screen.h"

extern int DAT_002f33c4[];
extern char DAT_002f34bc[];
extern char DAT_002f34e8[];
extern char DAT_002f3510[];
extern unsigned int DAT_0034179c;
extern char DAT_0030ab9c;
extern char DAT_0030ebf4;
extern void *FUN_00010184(int, int);
extern void FUN_000104e0(void *);
extern void FUN_000143b0(void *, void *, int);
extern void FUN_0001bfb4(void *, void *, int);
extern void FUN_0001ca58(void *, void *);
extern void FUN_0001cb88(void *);
extern void *FUN_0001cbfc(void);
extern unsigned int FUN_0001cc54(void);
extern void FUN_001b2430(void *);
extern void FUN_001b3068(void *);
extern void FUN_001b3138(void *, int);
extern void FUN_001b3140(void *);
extern void FUN_001b3148(void *, int);
extern void FUN_001b31ac(void *);
extern void FUN_001b3e2c(void *);

static inline int *voice_entry(int index)
{
  return &DAT_002f33c4[index];
}

void FUN_0022d67c(VoiceOptionScreen *self)
{
  void *temporary;
  void *buffer;
  unsigned int buffer_size;
  int current;
  int selected;
  unsigned char text[256];

  selected = self->choices[self->selection];
  FUN_001b3e2c(&DAT_0034179c);
  FUN_001b2430(&DAT_0034179c);
  current = self->current;
  if (current == -1) {
    temporary = FUN_00010184(0x40, 0xccccc);
    FUN_0001bfb4(&DAT_0030ab9c, temporary, 0xccccc);
    FUN_001b3068(&DAT_0034179c);
    buffer = FUN_0001cbfc();
    buffer_size = FUN_0001cc54();
    FUN_0001bfb4(&DAT_0030ab9c, buffer, buffer_size);
    FUN_000104e0(temporary);
  }
  if (self->current != selected) {
    FUN_001b3140(&DAT_0034179c);
    FUN_001b31ac(&DAT_0034179c);
    if (selected < 0xf) {
      if (selected == 0xe)
        FUN_000143b0(text, DAT_002f34bc, selected);
      else
        FUN_000143b0(text, DAT_002f34e8, selected);
      FUN_0001ca58(&DAT_0030ebf4, text);
      FUN_001b3138(&DAT_0034179c, selected);
      FUN_0001cb88(&DAT_0030ebf4);
    } else {
      int *entry = voice_entry(selected - 0xf);
      FUN_000143b0(text, DAT_002f3510, *entry);
      FUN_0001ca58(&DAT_0030ebf4, text);
      FUN_001b3148(&DAT_0034179c, *entry);
      FUN_0001cb88(&DAT_0030ebf4);
    }
  }
  self->current = selected;
  self->unkac = 0;
}
