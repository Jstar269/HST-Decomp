/* HSTMATCH module=hstp_trans_main.prx start=0x000473ac end=0x00047aa4 symbol=FUN_000473ac lang=c++ data=0x00375ce8 */
/* Reconstruction by an AI agent: port of game_init_00047054.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Start of the game: loads the common archives one after the other and makes the objects and tables that live as long
   as the program runs. */

/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off

struct DateTime {
    unsigned short year;
    unsigned short month;
    unsigned short day;
    unsigned short hour;
    unsigned short minute;
    unsigned short second;
    unsigned microsecond;
};

/* Bonus of a level, the element of the table loaded from Parts_P_Param.txt. */
struct LevelEntry {
    int kind : 4;
    unsigned amount : 28;
    float unk04;

    LevelEntry()
    {
        kind = 0;
        unk04 = 0.0f;
        amount = 0;
    }
};

struct CurveRow {
    float values[5];
};

struct LevelTable {
    LevelEntry entries[30];
    CurveRow curves[30];
};

struct CharParamTable {
    int unk00[6];

    CharParamTable();
    ~CharParamTable();
};


struct TextSettings {
    int unk00[2];
    int language;
};

extern "C" {
void FUN_002c7ab0(DateTime *);                      /* local time */
void FUN_00046664(const char *, ...);               /* debug print */
void FUN_0001c66c(void *archive, const char *data); /* open an archive that is linked in */
void FUN_0001c73c(void *archive);                   /* wait for it */
void *FUN_0005c2f8(void *);
void *FUN_000dc1bc(void *);
void FUN_000dc2e4(void *);
void FUN_0016cf24(void *, int);
void FUN_0016e8c4(CharParamTable *, const char *name);
void FUN_000dd1e8(const char *name);
void FUN_0006eec8(const char *folder, int size, float scale);
void FUN_001c0414(void *);
void FUN_00199274();
void *FUN_00064540(void *);
void *FUN_002a446c(void *);
void *FUN_0011e248(void *);
void FUN_00199098(void *);
void FUN_00108f54(void *, int);
void FUN_001a3b2c();
void *FUN_001196d8(void *);
void FUN_001a0c10();
void *FUN_0025da10(void *);
void *FUN_0028fb60(void *);
void FUN_0028fc14(void *);
void *FUN_002c6c98(void *);
void FUN_002c6d4c(void *);
void FUN_001a23a4();
void FUN_002bf344();
void FUN_002bd218();
void FUN_002a51e0();
void FUN_00198fe8();
void FUN_001cee20(void *);
void FUN_0028ae60(int);

extern void *DAT_003da704;
extern char DAT_003b7ebc[];
extern unsigned DAT_003ba2c8;
extern void *DAT_003e1e48;
extern char DAT_003ea460[];
extern CharParamTable *DAT_003ea848;
extern float DAT_003daf70;
extern TextSettings DAT_003eaad8;
extern void *DAT_003daec4;
extern void *DAT_003daec8;
extern void *DAT_003f3b50;
extern void *DAT_003ea8ec;
extern void *DAT_003e1a04;
extern void *DAT_003f3aac;
extern void *DAT_003f3b1c;
extern void *DAT_003f4920;
extern LevelTable *DAT_003f4914;
extern char DAT_003eb004[];

extern const char DAT_003050e0[];     /* common_10 */
extern const char DAT_00317860[];     /* common_20 */
extern const char DAT_003533a0[];     /* common_22 language 0 */
extern const char DAT_0035d690[];     /* common_22 language 2 */
extern const char DAT_00367bf0[];     /* common_22 language 3 */
extern const char DAT_002dc840[];     /* common_30 language 0 */
extern const char DAT_002e47d0[];     /* common_30 language 2 */
extern const char DAT_002ed1f0[];     /* common_30 language 3 */
extern const char DAT_002f5530[];     /* common_40 */
extern const char DAT_002f60d0[];     /* common_50 */
}

extern "C" void FUN_000473ac()
{
    void *p;

    p = operator new(704);
    if (p)
        p = FUN_0005c2f8(p);
    DAT_003da704 = p;

    DateTime now;
    FUN_002c7ab0(&now);
    FUN_00046664("Seed=%d\n", now.second + now.minute);
    DAT_003ba2c8 = now.second + now.minute;

    FUN_0001c66c(DAT_003b7ebc, DAT_003050e0);
    FUN_00046664("-> common_10.xb\n");

    p = operator new(76);
    if (p)
        p = FUN_000dc1bc(p);
    DAT_003e1e48 = p;
    FUN_000dc2e4(DAT_003e1e48);
    FUN_0016cf24(DAT_003ea460, -1);
    DAT_003ea848 = new CharParamTable[2];
    FUN_0016e8c4(&DAT_003ea848[0], "data/common/parameter/character.csv");
    FUN_0016e8c4(&DAT_003ea848[1], "data/common/parameter/NPC_Param.csv");
    FUN_000dd1e8("data/chara/model/etc/etc_offset.csv");
    FUN_0006eec8("data/common/shadow", 96, 0.3f);
    DAT_003daf70 = -0.015f;
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c66c(DAT_003b7ebc, DAT_00317860);
    FUN_00046664("-> common_20.xb\n");

    FUN_001c0414(&DAT_003eaad8);
    FUN_0001c73c(DAT_003b7ebc);
    switch (DAT_003eaad8.language) {
    case 0:
        FUN_0001c66c(DAT_003b7ebc, DAT_003533a0);
        FUN_00046664("-> common_22.xb0\n");
        break;
    case 2:
        FUN_0001c66c(DAT_003b7ebc, DAT_0035d690);
        FUN_00046664("-> common_22.xb2\n");
        break;
    case 3:
        FUN_0001c66c(DAT_003b7ebc, DAT_00367bf0);
        FUN_00046664("-> common_22.xb3\n");
        break;
    }

    FUN_00199274();
    FUN_0001c73c(DAT_003b7ebc);
    switch (DAT_003eaad8.language) {
    case 0:
        FUN_0001c66c(DAT_003b7ebc, DAT_002dc840);
        FUN_00046664("-> common_30.xb0\n");
        break;
    case 2:
        FUN_0001c66c(DAT_003b7ebc, DAT_002e47d0);
        FUN_00046664("-> common_30.xb2\n");
        break;
    case 3:
        FUN_0001c66c(DAT_003b7ebc, DAT_002ed1f0);
        FUN_00046664("-> common_30.xb3\n");
        break;
    }

    p = operator new(96);
    if (p)
        p = FUN_00064540(p);
    DAT_003daec4 = p;
    p = operator new(96);
    if (p)
        p = FUN_00064540(p);
    DAT_003daec8 = p;
    p = operator new(88);
    if (p)
        p = FUN_002a446c(p);
    DAT_003f3b50 = p;
    p = operator new(152);
    if (p)
        p = FUN_0011e248(p);
    DAT_003ea8ec = p;
    FUN_00199098(DAT_003ea8ec);
    FUN_00108f54(DAT_003ea8ec, 1);
    FUN_001a3b2c();
    p = operator new(124);
    if (p)
        p = FUN_001196d8(p);
    DAT_003e1a04 = p;
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c66c(DAT_003b7ebc, DAT_002f5530);
    FUN_00046664("-> common_40.xb\n");

    FUN_001a0c10();
    p = operator new(84);
    if (p)
        p = FUN_0025da10(p);
    DAT_003f3aac = p;
    p = operator new(28);
    if (p)
        p = FUN_0028fb60(p);
    DAT_003f3b1c = p;
    FUN_0028fc14(DAT_003f3b1c);
    p = operator new(28);
    if (p)
        p = FUN_002c6c98(p);
    DAT_003f4920 = p;
    FUN_002c6d4c(DAT_003f4920);
    FUN_001a23a4();
    DAT_003f4914 = new LevelTable;
    FUN_002bf344();
    FUN_002bd218();
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c66c(DAT_003b7ebc, DAT_002f60d0);
    FUN_00046664("-> common_50.xb\n");

    FUN_002a51e0();
    FUN_0001c73c(DAT_003b7ebc);
    FUN_00198fe8();
    FUN_001cee20(DAT_003eb004);
    FUN_0028ae60(2);
}
