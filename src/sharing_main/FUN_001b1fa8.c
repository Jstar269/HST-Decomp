/* HSTMATCH module=hstp_trans_main.prx start=0x001b1fa8 end=0x001b1fc0 symbol=FUN_001b1fa8 lang=c99 */
/* Clone of src/eboot/FUN_001a49dc.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of pointers to numbers; exact match verified; names and types await human review. */

struct Unk_001b1fa8 {
    char pad000[0x378];
    int **prizes;             /* 0x378 */
};

int FUN_001b1fa8(struct Unk_001b1fa8 *self, int index)
{
  return *self->prizes[index];
}
