/* HSTMATCH module=hstp_trans_main.prx start=0x00234f04 end=0x00234f10 symbol=FUN_00234f04 lang=c99 */
/* Clone of src/eboot/FUN_00225990.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the three parameters that the callers pass are there again and go on to the callee; exact match verified; names and types await human review. */

extern void FUN_0022a5fc(void *panel, int area, int room, int mode);

struct Unk_00234f04 {
    char pad0[0x3c];
    void **unk3c;           /* 0x3c its first word is the panel */
};

void FUN_00234f04(struct Unk_00234f04 *self, int area, int room, int mode)
{
  FUN_0022a5fc(*self->unk3c, area, room, mode);
}
