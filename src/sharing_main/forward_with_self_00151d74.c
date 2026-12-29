/* HSTMATCH module=hstp_trans_main.prx start=0x00151d74 end=0x00151d94 symbol=FUN_00151d74 lang=c99 */
/* Clone of src/eboot/forward_with_self_0014648c.c (hstclone.py tag c064507) corrected by an AI agent (Codex, gpt-6.3-astra): formatted the ground path from its base, directory and course id; exact match verified; names and types await human review. */
typedef struct {
    char pad00[0xd24];
    int course;
    char dir[0x40];
    char base[0x88];
} Ground;

extern char DAT_00382d9c[];
extern int FUN_000143b0(char *, const char *, ...);

void FUN_00151d74(Ground *self, char *out)
{
    FUN_000143b0(out, DAT_00382d9c, self->base, self->dir, self->course);
}
