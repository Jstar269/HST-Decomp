/* HSTMATCH module=hstp_trans_main.prx start=0x00063854 end=0x00063888 symbol=FUN_00063854 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the float that the callers pass is a parameter again and goes on to the callee; exact match verified; names and types await human review. */

extern void FUN_00063908(struct Unk_00063854 *self, int id);
extern void FUN_00077d4c(int bank, float seconds);

struct Unk_00063854 {
    char pad0[4];
    int bank;               /* 0x04 */
    char pad8[4];
    int id;                 /* 0x0c */
};

void FUN_00063854(struct Unk_00063854 *self, float seconds)
{
  FUN_00077d4c(self->bank, seconds);
  FUN_00063908(self, self->id);
}
