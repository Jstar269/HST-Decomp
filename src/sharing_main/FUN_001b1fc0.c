/* HSTMATCH module=hstp_trans_main.prx start=0x001b1fc0 end=0x001b1fd8 symbol=FUN_001b1fc0 lang=c99 */
/* Clone of src/eboot/FUN_001a49f4.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of pointers to numbers; exact match verified; names and types await human review. */

struct Unk_001b1fc0 {
    char pad000[0x384];
    int **courts;             /* 0x384 */
};

int FUN_001b1fc0(struct Unk_001b1fc0 *self, int index)
{
  return *self->courts[index];
}
