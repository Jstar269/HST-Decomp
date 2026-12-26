/* HSTMATCH module=hstp_trans_main.prx start=0x001c86fc end=0x001c8808 symbol=FUN_001c86fc lang=c++ */
/* Clone of src/eboot/slot_select_001ba9b4.cpp (hstclone.py tag r28b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of slot_select_001c85f0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct Ent48 {
  unsigned char flag;
  char pad[0x2f];
};

struct ArrWrap {
  Ent48 *entries;
};

struct Info {
  char pad0[0x40];
  short s40;
  short s42;
  short s44;
  short s46;
  short s48;
  short s4a;
  char pad4c[0xa6 - 0x4c];
  unsigned char ba6;
  char pada7[0xdc - 0xa7];
  unsigned char bdc;
  unsigned char bdd;
  unsigned char bde;
};

struct Slot {
  int f0;
  int f4;
};

struct Obj {
  int f0;
  Slot **slots;
  char pad8[8];
  unsigned char f10[4];
  unsigned char f14[4];
};

extern "C" {
Info *FUN_0020d694(void);
unsigned char FUN_001c8cc8(int);
void FUN_00214960(Slot *, unsigned char, int *, unsigned char, unsigned char, unsigned char, bool);
}

extern "C" void FUN_001c86fc(Obj *self, int idx, ArrWrap *wrap)
{
  if (wrap->entries[idx].flag == 0)
    return;
  Info *info = FUN_0020d694();
  int first = info->s40;
  int arr[6] = { first };
  arr[1] = info->s42;
  arr[2] = info->s44;
  arr[3] = info->s46;
  arr[4] = info->s48;
  arr[5] = info->s4a;
  unsigned char r = FUN_001c8cc8(self->slots[idx]->f4);
  FUN_00214960(self->slots[idx], r, arr, info->bde, info->bdc, info->bdd, info->ba6 == 2);
  self->f10[idx] = 1;
  self->f14[idx] = 0;
}
