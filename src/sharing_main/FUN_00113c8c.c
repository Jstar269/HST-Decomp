/* HSTMATCH module=hstp_trans_main.prx start=0x00113c8c end=0x00113ccc symbol=FUN_00113c8c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is passed on to the callee again and is the first parameter; exact match verified; names and types await human review. */

extern void FUN_00107c9c(void *self, float value);

struct Unk_00113c8c {
    char pad0[0x148];
    float unk148;
};

void FUN_00113c8c(struct Unk_00113c8c *self, float value)
{
  FUN_00107c9c(self, value);
  self->unk148 = value + 0.5f;
}
