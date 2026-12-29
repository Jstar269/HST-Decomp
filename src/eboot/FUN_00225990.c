/* HSTMATCH module=EBOOT.BIN start=0x00225990 end=0x0022599c symbol=FUN_00225990 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the three parameters that the callers pass are there again and go on to the callee; exact match verified; names and types await human review. */

extern void FUN_0021b088(void *panel, int area, int room, int mode);

struct Unk_00225990 {
    char pad0[0x3c];
    void **unk3c;           /* 0x3c its first word is the panel */
};

void FUN_00225990(struct Unk_00225990 *self, int area, int room, int mode)
{
  FUN_0021b088(*self->unk3c, area, room, mode);
}
