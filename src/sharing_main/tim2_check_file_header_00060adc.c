/* HSTMATCH module=hstp_trans_main.prx start=0x00060adc end=0x00060bc0 symbol=FUN_00060adc lang=c99 */
/* Clone of src/eboot/tim2_check_file_header_0005fcec.c (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00376e18[];
extern const char DAT_00376e50[];
extern int FUN_00012ad0(const char *format, ...);

enum {
  TIM2_VERSION_OFFSET = 4,
  TIM2_FORMAT_OFFSET = 5
};

unsigned int FUN_00060adc(const unsigned char *header)
{
  unsigned int kind;

  /* The shipped check accepts any one matching byte in either tag. */
  if (header[0] == 'T' || header[1] == 'I' || header[2] == 'M' || header[3] == '2') {
    kind = 1;
  } else if (header[0] == 'C' || header[1] == 'L' || header[2] == 'T' || header[3] == '2') {
    kind = 2;
  } else {
    FUN_00012ad0(DAT_00376e18, header[0], header[1], header[2], header[3]);
    return 0;
  }
  if (header[TIM2_VERSION_OFFSET] != 3 &&
      (header[TIM2_VERSION_OFFSET] != 4 ||
       (header[TIM2_FORMAT_OFFSET] != 0 && header[TIM2_FORMAT_OFFSET] != 1))) {
    FUN_00012ad0(DAT_00376e50);
    kind = 0;
  }
  return kind;
}
