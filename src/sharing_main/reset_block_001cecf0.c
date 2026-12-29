/* HSTMATCH module=hstp_trans_main.prx start=0x001cecf0 end=0x001cede0 symbol=FUN_001cecf0 lang=c99 */
/* Clone of src/eboot/reset_block_001c0adc.c (hstclone.py tag u5fr4s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag s256a); corrected by an AI agent (Claude Code, claude-opus-5-6): the nested records typed, the whole object cleared as words in a loop; exact match verified; names and types await human review. */

typedef struct {
    char pad44[0x68 - 0x44];
    short unk68;
    char pad6a[0xac - 0x6a];
    short unkac;
    short unkae;
} BlockHeader;

typedef struct { int data[3]; } Part;
typedef struct {
    char pad00[8];
    Part parts[4];
} Row;

typedef struct {
    char pad00[0x44];
    BlockHeader header;     /* 0x44 */
    char padb0[12];
    char unkbc;             /* 0xbc */
    char unkbd;             /* 0xbd */
    char padbe[2];
    int unkc0;              /* 0xc0 */
    char padc4[4];
    Row rows[15];           /* 0xc8 */
    char pad410[33856 - 0x410];
} Block;

enum { BLOCK_WORDS = sizeof(Block) / sizeof(int) };

extern void *FUN_000114c0(void *dst, int val, unsigned int size);

Block *FUN_001cecf0(Block *self)
{
    Row *row;
    Part *part;
    int *p;
    int i;

    FUN_000114c0(&self->header, 0, sizeof(BlockHeader));
    self->header.unkac = -1;
    self->header.unkae = -1;
    self->header.unk68 = -1;
    row = self->rows;
    do {
        part = row->parts;
        do {
            FUN_000114c0(part, 0, sizeof(Part));
            ++part;
        } while (part < row->parts + 4);
        FUN_000114c0(row, 0, sizeof(Row));
        ++row;
    } while (row < self->rows + 15);

    p = (int *)self;
    for (i = 0; i < BLOCK_WORDS; ++i)
        *p++ = 0;
    self->unkbc = 1;
    self->unkbd = 0;
    self->unkc0 = -1;
    return self;
}
