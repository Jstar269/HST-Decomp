/* HSTMATCH module=EBOOT.BIN start=0x000c45e0 end=0x000c4708 symbol=FUN_000c45e0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): construct four typed online slots and their parts; exact match verified; names and types await human review. */
#include "hst/types.h"

extern char DAT_00307430[];
extern char DAT_002d5ac8[];
typedef struct { u32 words[3]; } SlotPart;

typedef struct {
  u8 unk0;
  u8 unk1;
  u16 unk2;
  u32 unk4;
  u32 unk8;
  u32 unkc[2];
  SlotPart unk14;
  char unk20[0x30];
  SlotPart unk50[2];
  SlotPart unk68;
  SlotPart unk74;
  char unk80[0x30];
  char unkb0[0x30];
  char unke0[0x10];
  char unkf0[0x40];
  char unk130[8];
  u8 unk138[8];
  char unk140[0x90];
} OnlineSlot;

typedef struct {
  void *vtable;
  char pad04[0x40 - 4];
  OnlineSlot slots[4];
} OnlineGame;

extern OnlineGame *DAT_00338af0;
extern u32 * FUN_0001f06c();
extern u32 * FUN_00095d64();
extern u8 * FUN_00095d94();
extern u32 * FUN_00095da8();
extern u32 * FUN_00095dd8();
extern u32 * FUN_00095e10();
extern u32 * FUN_00095e40();
extern u32 * FUN_00095e70();
extern u32 * FUN_00095ea0();
extern u32 * FUN_00095ed0();
extern u32 * FUN_00095f00();
extern u32 * FUN_00095f30();
extern u32 * FUN_00095f60();
extern u32 * FUN_00095f90();
extern void FUN_000c4708(const char *, int);
extern void FUN_000c4bd4();

/* Constructor: base init, then constructs the four slots (members, then the small header fields) and registers the object as the global instance. */
OnlineGame *FUN_000c45e0(OnlineGame *self)
{
  OnlineSlot *slot;
  u32 *member;
  SlotPart *part;

  FUN_0001f06c(self);
  self->vtable = DAT_00307430;
  slot = self->slots;
  do {
    member = slot->unkc;
    do {
      FUN_00095f90(member);
      member = member + 1;
    } while (member < slot->unkc + 2);
    FUN_00095f60(&slot->unk14);
    FUN_00095f30(slot->unk20);
    part = slot->unk50;
    do {
      FUN_00095f00(part);
      part++;
    } while (part < slot->unk50 + 2);
    FUN_00095ed0(&slot->unk68);
    FUN_00095ea0(&slot->unk74);
    FUN_00095e70(slot->unk80);
    FUN_00095e40(slot->unkb0);
    FUN_00095e10(slot->unke0);
    FUN_00095dd8(slot->unkf0);
    FUN_00095da8(slot->unk130);
    FUN_00095d94(slot->unk138);
    FUN_00095d64(slot->unk140);
    slot->unk0 = 0;
    slot->unk1 = 0;
    slot->unk2 = 0;
    slot->unk4 = 0;
    slot->unk8 = 0;
    ++slot;
  } while (slot < self->slots + 4);
  FUN_000c4708(DAT_002d5ac8, sizeof(OnlineSlot));
  DAT_00338af0 = self;
  FUN_000c4bd4(self);
  return self;
}
