/* HSTMATCH module=EBOOT.BIN start=0x0014648c end=0x001464ac symbol=FUN_0014648c lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): formatted the ground path from its base, directory and course id; exact match verified; names and types await human review. */
typedef struct {
    char pad00[0xd24];
    int course;
    char dir[0x40];
    char base[0x88];
} Ground;

extern char DAT_002dbb3c[];
extern int FUN_000143b0(char *, const char *, ...);

void FUN_0014648c(Ground *self, char *out)
{
    FUN_000143b0(out, DAT_002dbb3c, self->base, self->dir, self->course);
}
