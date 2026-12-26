/* HSTMATCH module=EBOOT.BIN start=0x002add24 end=0x002add6c symbol=FUN_002add24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* matching idiom: int local holding the code unit with (unsigned short) casts at the compares, result preset to 1 and cleared on break. */
// Returns 1 when every code unit of the zero-terminated 16-bit string is 0x20 or 0x3000 (empty string included).
extern "C" int FUN_002add24(unsigned short *s)
{
  int r = 1;
  int c = *s;
  while (c != 0) {
    if ((unsigned short)c != 0x20 && (unsigned short)c != 0x3000) { r = 0; break; }
    s++;
    c = *s;
  }
  return r;
}
