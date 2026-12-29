/* HSTMATCH module=EBOOT.BIN start=0x00062990 end=0x000629c4 symbol=FUN_00062990 lang=c99 */
/* Clone of src/sharing_main/FUN_00063854.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes on to the callee; exact match verified; names and types await human review. */

extern void FUN_00062a44(struct Unk_00062990 *self, int id);
extern void FUN_0007658c(int bank, float seconds);

struct Unk_00062990 {
    char pad0[4];
    int bank;               /* 0x04 */
    char pad8[4];
    int id;                 /* 0x0c */
};

void FUN_00062990(struct Unk_00062990 *self, float seconds)
{
  FUN_0007658c(self->bank, seconds);
  FUN_00062a44(self, self->id);
}
