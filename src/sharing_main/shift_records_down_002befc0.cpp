/* HSTMATCH module=hstp_trans_main.prx start=0x002befc0 end=0x002bf13c symbol=FUN_002befc0 lang=c++ */
/* Reconstruction by an AI agent: port of shift_records_down_002af5b0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_003abef4[], DAT_003abfc4[], DAT_003abf44[];
extern "C" void FUN_002be7c0(const char *, ...);

#define RECORD_COUNT 100  /* records in the list */
struct F2 { float x, y; };
struct Rec {
  char unk00[16];
  F2 pos;           /* 0x10 */
  char unk18[21];
  float unk30;
  int unk34;
  int unk38;
  char unk3c[75];
  int unk88;
  int unk8c;
  int unk90;
  int unk94;
  int unk98;
  int unk9c;
  float unka0;
  float unka4;
  int unka8;
  int unkac;
  Rec() {}
};
/* Remove record index from the list at base by moving every later record down one place. */
extern "C" void FUN_002befc0(Rec *base, int index)
{
  Rec *src;
  if (index < 0 || index >= RECORD_COUNT) {
      FUN_002be7c0(DAT_003abef4, DAT_003abfc4, DAT_003abf44, 33);
      for (;;) {}
  }
  Rec *dst = base + index;
  Rec *end = base + RECORD_COUNT;
  for (src = dst + 1; src < end; ++src, ++dst) {
    *dst = *src;
  }
}
