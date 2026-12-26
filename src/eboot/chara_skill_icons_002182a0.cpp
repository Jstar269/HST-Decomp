/* HSTMATCH module=EBOOT.BIN start=0x002182a0 end=0x0021869c symbol=FUN_002182a0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
enum { ICONS = 4, NO_ICON = 255 };

/* One ability of a character: 1 is good, -1 is bad, 0 is ordinary. */
struct CharaRecord {
    char pad000[0x21c];
    signed char serve;        /* 0x21c */
    signed char ability1;
    signed char ability2;
    signed char stroke[5];    /* 0x21f */
    signed char ability4;     /* 0x224 */
    signed char ability5;
    signed char ability6;
    signed char ability7;
    signed char ability8;
    signed char ability9[3];  /* 0x229 */
};

struct CharaTable {
    CharaRecord *rows;
    int unk04;
    int unk08;
    short *order;             /* 0x0c */
    int Order(int i) const { return order[i]; }
    int unk10;
    int unk14;
};

extern "C" {
extern CharaTable *DAT_00341508;
int FUN_00165004(CharaTable *, const char *name);
}

/* Lists the icons of what the character is good at (0 to 12) and bad at (14 to 26). */
extern "C" void FUN_002182a0(int *icons, int position, int group, const char *name)
{
    int row;
    if (name)
        row = FUN_00165004(&DAT_00341508[group], name);
    else
        row = DAT_00341508[group].Order(position);
    const CharaRecord *record = &DAT_00341508[group].rows[row];
    icons[0] = NO_ICON;
    icons[1] = NO_ICON;
    icons[2] = NO_ICON;
    icons[3] = NO_ICON;
    int count = 0;
    if (record->serve == 1)
        icons[count++] = 0;
    if (record->ability1 == 1)
        icons[count++] = 1;
    if (record->ability2 == 1)
        icons[count++] = 2;
    if (record->stroke[0] == 1 && record->stroke[1] == 1 && record->stroke[2] == 1 && record->stroke[3] == 1
        && record->stroke[4] == 1)
        icons[count++] = 3;
    if (record->ability4 == 1)
        icons[count++] = 4;
    if (record->ability5 == 1)
        icons[count++] = 5;
    if (record->ability6 == 1)
        icons[count++] = 6;
    if (record->ability7 == 1)
        icons[count++] = 7;
    if (record->ability8 == 1)
        icons[count++] = 8;
    if (record->ability9[0] == 1 && record->ability9[1] == 1 && record->ability9[2] == 1)
        icons[count++] = 12;
    if (record->serve == -1)
        icons[count++] = 14;
    if (record->ability1 == -1)
        icons[count++] = 15;
    if (record->ability2 == -1)
        icons[count++] = 16;
    if (record->stroke[0] == -1 && record->stroke[1] == -1 && record->stroke[2] == -1 && record->stroke[3] == -1
        && record->stroke[4] == -1)
        icons[count++] = 17;
    if (record->ability4 == -1)
        icons[count++] = 18;
    if (record->ability5 == -1)
        icons[count++] = 19;
    if (record->ability6 == -1)
        icons[count++] = 20;
    if (record->ability7 == -1)
        icons[count++] = 21;
    if (record->ability8 == -1)
        icons[count++] = 22;
    if (record->ability9[0] == -1 && record->ability9[1] == -1 && record->ability9[2] == -1)
        icons[count++] = 26;
}
