/* HSTMATCH module=EBOOT.BIN start=0x00199244 end=0x00199280 symbol=FUN_00199244 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): use both embedded and referenced members; exact match verified; names and types await human review. */
extern void FUN_002b7cd8(void *);
extern unsigned char DAT_00341771;
typedef struct Sub {
    char pad00[0x30];
    int unk30;
} Sub;

typedef struct S {
    char pad00[0x3c];
    char sub[0x34];
    Sub *f70;
    char pad74[0x8];
    int f7c;
} S;

void FUN_00199244(struct S *s)
{
    s->f7c = 1;
    s->f70->unk30 = 8;
    FUN_002b7cd8(s->sub);
    DAT_00341771 = 1;
}
