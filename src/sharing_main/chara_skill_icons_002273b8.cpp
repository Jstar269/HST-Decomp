/* HSTMATCH module=hstp_trans_main.prx start=0x002273b8 end=0x00227bb4 symbol=FUN_002273b8 lang=c++ */
/* Clone of src/eboot/chara_skill_icons_002182a0.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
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

extern "C" {
void FUN_002264bc(const char *, ...);
extern const char DAT_002d2294[], DAT_002d2274[], DAT_002d2264[]; /* message, condition and file of the order's access */
extern const char DAT_002d0154[], DAT_002d012c[], DAT_002d011c[]; /* the same for the rows */
extern const char DAT_00397e64[], DAT_00397ee4[], DAT_00397ea0[]; /* the same for the icons */
}

#define ASSERT(condition, message, text, file, line) \
    if (!(condition)) { FUN_002264bc(message, text, file, line); for (;;) {} }

struct CharaTable {
    CharaRecord *rows;
    unsigned rowCount;
    int unk08;
    short *order;             /* 0x0c */
    unsigned orderCount;
    int unk14;
    int Order(int i) const
    {
        ASSERT(i >= 0 && i < orderCount, DAT_002d2294, DAT_002d2274, DAT_002d2264, 231);
        return order[i];
    }
    CharaRecord &Row(int i) const
    {
        ASSERT(i >= 0 && i < rowCount, DAT_002d0154, DAT_002d012c, DAT_002d011c, 236);
        return rows[i];
    }
};

extern "C" {
extern CharaTable *DAT_003ea848;
int FUN_001711f4(CharaTable *, const char *name);
}

#define ADD_ICON(icon, line) \
    { ASSERT(count < ICONS, DAT_00397e64, DAT_00397ee4, DAT_00397ea0, line); icons[count++] = icon; }

/* Lists the icons of what the character is good at (0 to 12) and bad at (14 to 26). */
extern "C" void FUN_002273b8(int *icons, int position, int group, const char *name)
{
    int row;
    if (name)
        row = FUN_001711f4(&DAT_003ea848[group], name);
    else
        row = DAT_003ea848[group].Order(position);
    const CharaRecord *record = &DAT_003ea848[group].Row(row);
    icons[0] = NO_ICON;
    icons[1] = NO_ICON;
    icons[2] = NO_ICON;
    icons[3] = NO_ICON;
    int count = 0;
    if (record->serve == 1)
        icons[count++] = 0;
    if (record->ability1 == 1)
        ADD_ICON(1, 894)
    if (record->ability2 == 1)
        ADD_ICON(2, 901)
    if (record->stroke[0] == 1 && record->stroke[1] == 1 && record->stroke[2] == 1 && record->stroke[3] == 1
        && record->stroke[4] == 1)
        ADD_ICON(3, 913)
    if (record->ability4 == 1)
        ADD_ICON(4, 920)
    if (record->ability5 == 1)
        ADD_ICON(5, 927)
    if (record->ability6 == 1)
        ADD_ICON(6, 934)
    if (record->ability7 == 1)
        ADD_ICON(7, 941)
    if (record->ability8 == 1)
        ADD_ICON(8, 948)
    if (record->ability9[0] == 1 && record->ability9[1] == 1 && record->ability9[2] == 1)
        ADD_ICON(12, 958)
    if (record->serve == -1)
        ADD_ICON(14, 968)
    if (record->ability1 == -1)
        ADD_ICON(15, 975)
    if (record->ability2 == -1)
        ADD_ICON(16, 982)
    if (record->stroke[0] == -1 && record->stroke[1] == -1 && record->stroke[2] == -1 && record->stroke[3] == -1
        && record->stroke[4] == -1)
        ADD_ICON(17, 994)
    if (record->ability4 == -1)
        ADD_ICON(18, 1001)
    if (record->ability5 == -1)
        ADD_ICON(19, 1008)
    if (record->ability6 == -1)
        ADD_ICON(20, 1015)
    if (record->ability7 == -1)
        ADD_ICON(21, 1022)
    if (record->ability8 == -1)
        ADD_ICON(22, 1029)
    if (record->ability9[0] == -1 && record->ability9[1] == -1 && record->ability9[2] == -1)
        ADD_ICON(26, 1039)
}
