/* HSTMATCH module=hstp_trans_main.prx start=0x00185e00 end=0x00185e0c symbol=FUN_00185e00 lang=c99 */
/* Clone of src/eboot/FUN_0017970c.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer, and the result is the address of a part of its object; exact match verified; names and types await human review. */

struct Part_00185e00 {
    char pad00[0x10];
    int unk10[1];          /* 0x10 */
};

struct Unk_00185e00 {
    char pad00[0x17c];
    struct Part_00185e00 *unk17c; /* 0x17c */
};

int *FUN_00185e00(struct Unk_00185e00 *self)
{
  return self->unk17c->unk10;
}
