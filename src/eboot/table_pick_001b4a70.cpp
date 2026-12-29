/* HSTMATCH module=EBOOT.BIN start=0x001b4a70 end=0x001b4b64 symbol=FUN_001b4a70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the voice flags and 28-byte records; exact match verified; names and types await human review. */
struct Owner {
    char pad[0x768];
    int slots[12];
    unsigned char wide[4];
};
struct Rec { int kind; unsigned char cnt[4]; int items[5]; };
extern Rec DAT_002e7700[];
struct GameMode { char pad00[0x45]; unsigned char singles; };
extern "C" {
extern int DAT_0034178c;
extern GameMode *DAT_00338b44;
int FUN_00062b64(int, int, int);

int FUN_001b4a70(Owner **param_1, int param_2, int param_3)
{
    Owner *base = *param_1;
    Rec *t = &DAT_002e7700[param_3];
    int flag = (unsigned char)!DAT_00338b44->singles;
    int sel = base->wide[param_2] != 0 ? 2 : 0;
    int k = sel + flag;
    int n = t->cnt[k];

    if (n <= 0)
        return -1;
    int kind = t->kind;
    DAT_0034178c = DAT_0034178c * 0x343fd + 0x269ec3;
    int r = (int)(((unsigned)DAT_0034178c >> 16) & 0x7fff) % n;
    if (kind == 0xc3) {
        int p = base->slots[param_2];
        if (p != 0)
            return FUN_00062b64(p, t->items[r], 0);
    }
    return -1;
}
}
