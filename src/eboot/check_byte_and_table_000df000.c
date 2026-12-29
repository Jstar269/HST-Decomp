/* HSTMATCH module=EBOOT.BIN start=0x000df000 end=0x000df060 symbol=FUN_000df000 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the search is an inline predicate that returns on a hit; typed structs instead of offsets; exact match verified; names and types await human review. */
typedef struct Rally {
    char pad00[0x5e];
    unsigned char unk5e;
    unsigned char unk5f;
} Rally;

typedef struct Setup {
    char pad00[9];
    char kind[2];       /* 0x09 one for each side */
} Setup;

extern Setup DAT_003417b8;

static inline int HasKind9(void)
{
    const Setup *setup = &DAT_003417b8;
    unsigned i;

    for (i = 0; i < 2; i++) {
        if (setup->kind[i] == 9)
            return 1;
    }
    return 0;
}

unsigned char FUN_000df000(Rally *self)
{
    unsigned char first = self->unk5e;

    if (first != 0)
        return !(HasKind9() ? first : self->unk5f);
    return first;
}
