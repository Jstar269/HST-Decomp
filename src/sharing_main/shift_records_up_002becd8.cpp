/* HSTMATCH module=hstp_trans_main.prx start=0x002becd8 end=0x002bee50 symbol=FUN_002becd8 lang=c++ */
/* Reconstruction by an AI agent: port of shift_records_down_002befc0.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224h3, Claude Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" char DAT_003abef4[], DAT_003abfa4[], DAT_003abf44[];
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
extern "C" void FUN_002becd8(Rec *base, int n)
{
  if (n < 0 || n >= RECORD_COUNT) {
      FUN_002be7c0(DAT_003abef4, DAT_003abfa4, DAT_003abf44, 24);
      for (;;) {}
  }
  Rec *end = base + RECORD_COUNT;
  Rec *src = end - n;
  Rec *dst = end;
  while (base < src) {
    *--dst = *--src;
  }
}
