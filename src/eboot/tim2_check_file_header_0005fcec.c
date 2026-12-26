/* HSTMATCH module=EBOOT.BIN start=0x0005fcec end=0x0005fdd0 symbol=FUN_0005fcec lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d0fc8[];
extern const char DAT_002d1000[];
extern int FUN_00012ad0(const char *format, ...);

enum {
  TIM2_VERSION_OFFSET = 4,
  TIM2_FORMAT_OFFSET = 5
};

unsigned int FUN_0005fcec(const unsigned char *header)
{
  unsigned int kind;

  /* The shipped check accepts any one matching byte in either tag. */
  if (header[0] == 'T' || header[1] == 'I' || header[2] == 'M' || header[3] == '2') {
    kind = 1;
  } else if (header[0] == 'C' || header[1] == 'L' || header[2] == 'T' || header[3] == '2') {
    kind = 2;
  } else {
    FUN_00012ad0(DAT_002d0fc8, header[0], header[1], header[2], header[3]);
    return 0;
  }
  if (header[TIM2_VERSION_OFFSET] != 3 &&
      (header[TIM2_VERSION_OFFSET] != 4 ||
       (header[TIM2_FORMAT_OFFSET] != 0 && header[TIM2_FORMAT_OFFSET] != 1))) {
    FUN_00012ad0(DAT_002d1000);
    kind = 0;
  }
  return kind;
}
