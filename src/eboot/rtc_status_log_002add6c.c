/* HSTMATCH module=EBOOT.BIN start=0x002add6c end=0x002adda0 symbol=FUN_002add6c lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): pass the embedded RTC state; exact match verified; names and types await human review. */
typedef struct RtcState {
    char pad00[0x38];
    char unk38[];
} RtcState;

extern int FUN_002b7d28(void *);
extern void FUN_002adc74(const char *, int);
extern char DAT_00302cec[];

void FUN_002add6c(RtcState *self)
{
  int r = FUN_002b7d28(self->unk38);
  if (r != 0) {
    FUN_002adc74(DAT_00302cec, r);
  }
}
