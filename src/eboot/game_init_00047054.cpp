/* HSTMATCH module=EBOOT.BIN start=0x00047054 end=0x00047620 symbol=FUN_00047054 lang=c++ data=0x002d05d0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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


extern "C" {
void FUN_002b7d28(DateTime *);                      /* local time */
void FUN_00046564(const char *, ...);               /* debug print */
void FUN_0001ca58(void *archive, const char *name); /* load an archive */
void FUN_0001cad0(void *archive, int, const char *name);    /* load the archive of the language */
void FUN_0001cb88(void *archive);                   /* wait for it */
void *FUN_0005b670(void *);
void *FUN_000d83b8(void *);
void FUN_000d84e0(void *);
void FUN_00160998(void *, int);
void FUN_00162338(CharParamTable *, const char *name);
void FUN_000d9358(const char *name);
void FUN_0006d8e0(const char *folder, int size, float scale);
void FUN_001b2380(void *);
void FUN_0018ca94();
void *FUN_0006367c(void *);
void *FUN_00292e60(void *);
void *FUN_00113a70(void *);
void FUN_0018c8b8(void *);
void FUN_00103628(void *, int);
void FUN_00197208();
void *FUN_001108fc(void *);
void FUN_00194400();
void *FUN_0024d808(void *);
void *FUN_0027e71c(void *);
void FUN_0027e7d0(void *);
void *FUN_002b6ef8(void *);
void FUN_002b6fac(void *);
void FUN_00195b08();
void FUN_002af8f4();
void FUN_002ada5c();
void FUN_00293bd4();
void FUN_0018c808();
void FUN_001c0c0c(void *);
void FUN_00279b7c(int);

extern void *DAT_003313c4;
extern char DAT_0030ebf4[];
extern unsigned DAT_00310fc8;
extern void *DAT_00338b08;
extern char DAT_00341120[];
extern CharParamTable *DAT_00341508;
extern float DAT_00331c30;
extern char DAT_0034179c[];
extern void *DAT_00331b84;
extern void *DAT_00331b88;
extern void *DAT_0034a820;
extern void *DAT_003415ac;
extern void *DAT_003386c4;
extern void *DAT_0034a77c;
extern void *DAT_0034a7ec;
extern void *DAT_0034b5e0;
extern LevelTable *DAT_0034b5d4;
extern char DAT_00341ccc[];
}

extern "C" void FUN_00047054()
{
    void *p;

    p = operator new(704);
    if (p)
        p = FUN_0005b670(p);
    DAT_003313c4 = p;

    DateTime now;
    FUN_002b7d28(&now);
    FUN_00046564("Seed=%d\n", now.second + now.minute);
    DAT_00310fc8 = now.second + now.minute;

    FUN_0001ca58(DAT_0030ebf4, "common/common_10.xb");

    p = operator new(76);
    if (p)
        p = FUN_000d83b8(p);
    DAT_00338b08 = p;
    FUN_000d84e0(DAT_00338b08);
    FUN_00160998(DAT_00341120, -1);
    DAT_00341508 = new CharParamTable[2];
    FUN_00162338(&DAT_00341508[0], "data/common/parameter/character.csv");
    FUN_00162338(&DAT_00341508[1], "data/common/parameter/NPC_Param.csv");
    FUN_000d9358("data/chara/model/etc/etc_offset.csv");
    FUN_0006d8e0("data/common/shadow", 96, 0.3f);
    DAT_00331c30 = -0.015f;
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, "common/common_20.xb");

    FUN_001b2380(DAT_0034179c);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001cad0(DAT_0030ebf4, 1, "common/common_22.xb");

    FUN_0018ca94();
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001cad0(DAT_0030ebf4, 1, "common/common_30.xb");

    p = operator new(96);
    if (p)
        p = FUN_0006367c(p);
    DAT_00331b84 = p;
    p = operator new(96);
    if (p)
        p = FUN_0006367c(p);
    DAT_00331b88 = p;
    p = operator new(88);
    if (p)
        p = FUN_00292e60(p);
    DAT_0034a820 = p;
    p = operator new(152);
    if (p)
        p = FUN_00113a70(p);
    DAT_003415ac = p;
    FUN_0018c8b8(DAT_003415ac);
    FUN_00103628(DAT_003415ac, 1);
    FUN_00197208();
    p = operator new(124);
    if (p)
        p = FUN_001108fc(p);
    DAT_003386c4 = p;
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, "common/common_40.xb");

    FUN_00194400();
    p = operator new(84);
    if (p)
        p = FUN_0024d808(p);
    DAT_0034a77c = p;
    p = operator new(28);
    if (p)
        p = FUN_0027e71c(p);
    DAT_0034a7ec = p;
    FUN_0027e7d0(DAT_0034a7ec);
    p = operator new(28);
    if (p)
        p = FUN_002b6ef8(p);
    DAT_0034b5e0 = p;
    FUN_002b6fac(DAT_0034b5e0);
    FUN_00195b08();
    DAT_0034b5d4 = new LevelTable;
    FUN_002af8f4();
    FUN_002ada5c();
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, "common/common_50.xb");

    FUN_00293bd4();
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0018c808();
    FUN_001c0c0c(DAT_00341ccc);
    FUN_00279b7c(2);
}
