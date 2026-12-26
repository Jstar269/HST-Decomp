/* HSTMATCH module=hstp_trans_main.prx start=0x0001e6b0 end=0x0001e768 symbol=FUN_0001e6b0 lang=c99 */
/* Reconstruction by an AI agent: port of pad_repeat_interval_0001ea64.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Pad { int pad[0x80 / 4]; unsigned int held; };

extern const char DAT_003751d8[];
extern const char DAT_00375204[];
extern const char DAT_00375214[];
extern void FUN_0001e768(const char *, ...);

int FUN_0001e6b0(struct Pad *pad, unsigned int *count, unsigned int mask, int interval, unsigned int delay)
{
  int fire;
  unsigned int n;

  if (!(interval > 0)) {
    FUN_0001e768(DAT_003751d8, DAT_00375204, DAT_00375214, 648);
    for (;;) {
    }
  }
  if (pad->held & mask) {
    n = *count + 1;
    *count = n;
    if (n == 0) {
      *count = 0xffffffff;
      return 0;
    }
  } else {
    *count = 0;
    return 0;
  }
  if (n == 1)
    return 1;
  if (n < delay)
    return 0;
  {
    int d = n - delay;
    fire = !(d && d % interval);
    return fire;
  }
}
