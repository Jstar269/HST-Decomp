/* HSTMATCH module=hstp_trans_main.prx start=0x0019ca78 end=0x0019ca98 symbol=FUN_0019ca78 lang=c99 */
/* Clone of src/eboot/FUN_00190268.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is a pointer to 0x34-byte entries, and the result is the address of one; exact match verified; names and types await human review. */

struct Entry {
    char unk00[0x34];
};

struct Unk_0019ca78 {
    char pad00[0x34];
    struct Entry *entries;    /* 0x34 */
};

struct Entry *FUN_0019ca78(struct Unk_0019ca78 *self, int index)
{
  return &self->entries[index];
}
