/* HSTMATCH module=EBOOT.BIN start=0x0010d6e4 end=0x0010d724 symbol=FUN_0010d6e4 lang=c99 */
/* Clone of src/sharing_main/FUN_00113c8c.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the callee again and is the first parameter; exact match verified; names and types await human review. */

extern void FUN_00102230(void *self, float value);

struct Unk_0010d6e4 {
    char pad0[0x148];
    float unk148;
};

void FUN_0010d6e4(struct Unk_0010d6e4 *self, float value)
{
  FUN_00102230(self, value);
  self->unk148 = value + 0.5f;
}
