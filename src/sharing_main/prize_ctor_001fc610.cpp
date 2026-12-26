/* HSTMATCH module=hstp_trans_main.prx start=0x001fc610 end=0x001fcc30 symbol=__ct__5PrizeFv lang=c++ */
/* Clone of src/eboot/prize_ctor_001ee248.cpp: addresses substituted, assertion of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (sizes and tables of functions from the destructor, dtor_slots_001ee998.cpp); exact match verified; names and types await human review. */
typedef unsigned char u8;

enum { PLAYER_COUNT = 4, RANK_COUNT = 10, TEXT_COUNT = 1280, NAME_COUNT = 128 };

struct RingPoints;
struct Stage;


struct IntVecBase {
    int *first;
    int *last;
    unsigned cap;
};

extern "C" {
extern char DAT_003b0388[];             /* functions of the table reader */
extern char DAT_003b27ac[], DAT_003b27c8[]; /* functions of the scene and of its state switch */
void *FUN_00000bcc(unsigned);
void FUN_000007f4(void *, void *, void *, unsigned size, unsigned count);
void *FUN_000114c0(void *, int, unsigned);
void FUN_0001ec44(void *);
void *FUN_001fb54c(void *);
void FUN_001fcc78();
void FUN_001fccb8();
void FUN_001fcce8();
void FUN_001fcd4c();
void FUN_0020a014(void *);
void FUN_0020a040(void *, int, int);
void *FUN_00225aa4(void *);
void FUN_00065884(void *);
void FUN_0008d97c(void *);
void FUN_000c78a8(IntVecBase *, int);
}

/* The two bases of the scene; their functions are in one table. */
struct SceneBase {
    const void *sceneFuncs; /* 0x00 */
    char pad04[0x3c - 4];
    SceneBase() { FUN_0001ec44(this); }
};

struct StateSwitch {
    const void *stateFuncs; /* 0x00 */
    char pad04[0x18 - 4];
    StateSwitch() { FUN_0020a014(this); }
    void Start(int state, int step) { FUN_0020a040(this, state, step); }
};

struct PrizeBase : public SceneBase, public StateSwitch {
    PrizeBase()
    {
        sceneFuncs = DAT_003b27ac;
        stateFuncs = DAT_003b27c8;
    }
};

struct ListHead { char c[0x10]; };

/* Reader of a table of values in text form. */
struct CsvTable {
    const void *vtable;    /* 0x00 */
    char pad04[0x10 - 4];
    ListHead rows;         /* 0x10 */
    ListHead cells;        /* 0x20 */
    CsvTable()
    {
        CsvTable *table = this;
        FUN_00065884(table);
        table->vtable = DAT_003b0388;
        FUN_0008d97c(&table->rows);
        FUN_0008d97c(&table->cells);
    }
};

struct IntVec : public IntVecBase {
    IntVec() { IntVecBase *v = this; v->first = 0; v->last = 0; v->cap = 0; }
    void Reserve(unsigned n) { if (cap < n) FUN_000c78a8(this, n); }
};

struct Seat {
    char c[0x5c];
    Seat() { FUN_000114c0(this, 0, sizeof(Seat)); }
};

/* What the scene shows of the players. */
struct MainBlock {
    char pad00[0x18];
    Seat seat[PLAYER_COUNT]; /* 0x18 */
    char pad188[0x348 - 0x188];
    MainBlock() { FUN_000114c0(this, 0, sizeof(MainBlock)); }
};

struct RankRow {
    int rank;
    int score;
    u8 shown;
    RankRow() : rank(127), score(-1), shown(0) {}
};

struct PointList { char c[228]; };
struct PrizeText { char c[20]; };

struct PointLists {
    PointList list[2];
    PointLists() { FUN_000007f4(list, (void *)FUN_001fcd4c, (void *)FUN_001fcce8, sizeof(PointList), 2); }
};

template <int N> struct PrizeTexts {
    PrizeText text[N];
    PrizeTexts() { FUN_000007f4(text, (void *)FUN_001fccb8, (void *)FUN_001fcc78, sizeof(PrizeText), N); }
};

struct CharaRec;
struct Profile;

struct Prize : public PrizeBase {
    MainBlock block;                /* 0x54 */
    int unk39c;                     /* 0x39c */
    void *model[PLAYER_COUNT];      /* 0x3a0 */
    void *motion[PLAYER_COUNT];     /* 0x3b0 */
    int unk3c0;                     /* 0x3c0 */
    int unk3c4;                     /* 0x3c4 */
    int unk3c8;                     /* 0x3c8 */
    int unk3cc;                     /* 0x3cc */
    int unk3d0;                     /* 0x3d0 */
    int unk3d4;                     /* 0x3d4 */
    int unk3d8;                     /* 0x3d8 */
    int unk3dc;                     /* 0x3dc */
    int unk3e0;                     /* 0x3e0 */
    u8 unk3e4;                      /* 0x3e4 */
    u8 unk3e5;                      /* 0x3e5 */
    u8 unk3e6;                      /* 0x3e6 */
    u8 unk3e7;                      /* 0x3e7 */
    char pad03e8[0x510 - 0x3e8];
    void *unk510;                   /* 0x510 */
    u8 unk514;                      /* 0x514 */
    u8 unk515;                      /* 0x515 */
    u8 unk516;                      /* 0x516 */
    u8 unk517;                      /* 0x517 */
    u8 unk518;                      /* 0x518 */
    int unk51c;                     /* 0x51c */
    u8 unk520;                      /* 0x520 */
    u8 unk521;                      /* 0x521 */
    int unk524;                     /* 0x524 */
    char pad0528[0x530 - 0x528];
    int unk530;                     /* 0x530 */
    int unk534;                     /* 0x534 */
    int unk538;                     /* 0x538 */
    char pad053c[0x558 - 0x53c];
    int unk558;                     /* 0x558 */
    int unk55c;                     /* 0x55c */
    RingPoints *ring;               /* 0x560 */
    void *unk564;                   /* 0x564 */
    u8 unk568;                      /* 0x568 */
    char pad0569[0x584 - 0x569];
    Stage *stage;                   /* 0x584 */
    int unk588;                     /* 0x588 */
    u8 unk58c;                      /* 0x58c */
    u8 unk58d;                      /* 0x58d */
    u8 unk58e;                      /* 0x58e */
    u8 unk58f;                      /* 0x58f */
    int unk590;                     /* 0x590 */
    char pad0594[0x596 - 0x594];
    u8 unk596;                      /* 0x596 */
    char pad0597[0x59e - 0x597];
    u8 unk59e;                      /* 0x59e */
    u8 unk59f;                      /* 0x59f */
    char pad05a0[0x5a2 - 0x5a0];
    u8 unk5a2;                      /* 0x5a2 */
    char pad05a3[0x5a5 - 0x5a3];
    u8 unk5a5;                      /* 0x5a5 */
    u8 unk5a6;                      /* 0x5a6 */
    u8 unk5a7;                      /* 0x5a7 */
    u8 unk5a8;                      /* 0x5a8 */
    u8 unk5a9;                      /* 0x5a9 */
    u8 unk5aa;                      /* 0x5aa */
    u8 unk5ab;                      /* 0x5ab */
    u8 unk5ac;                      /* 0x5ac */
    u8 unk5ad;                      /* 0x5ad */
    u8 unk5ae;                      /* 0x5ae */
    u8 unk5af;                      /* 0x5af */
    u8 unk5b0;                      /* 0x5b0 */
    int unk5b4;                     /* 0x5b4 */
    int unk5b8;                     /* 0x5b8 */
    u8 unk5bc;                      /* 0x5bc */
    u8 unk5bd;                      /* 0x5bd */
    char pad05be[0x5d4 - 0x5be];
    int unk5d4;                     /* 0x5d4 */
    u8 unk5d8;                      /* 0x5d8 */
    u8 unk5d9;                      /* 0x5d9 */
    char pad05da[0x5f8 - 0x5da];
    CsvTable rankParam;             /* 0x5f8 */
    char pad0628[0x1040 - 0x628];
    int unk1040;                    /* 0x1040 */
    char pad1044[0x1050 - 0x1044];
    u8 unk1050;                     /* 0x1050 */
    u8 unk1051;                     /* 0x1051 */
    CsvTable ranked;                /* 0x1054 */
    char pad1084[0x10cc - 0x1084];
    CsvTable shopPoint;             /* 0x10cc */
    PointLists points;                /* 0x10fc */
    char pad12c4[0x12d0 - 0x12c4];
    int unk12d0;                    /* 0x12d0 */
    int unk12d4;                    /* 0x12d4 */
    u8 unk12d8;                     /* 0x12d8 */
    char pad12d9[0x12e0 - 0x12d9];
    RankRow rank[RANK_COUNT];           /* 0x12e0 */
    char pad1358[0x1368 - 0x1358];
    int unk1368;                    /* 0x1368 */
    PrizeTexts<TEXT_COUNT> text;     /* 0x136c */
    PrizeTexts<NAME_COUNT> name;     /* 0x776c */
    char pad816c[0x817c - 0x816c];
    int unk817c;                    /* 0x817c */
    u8 unk8180;                     /* 0x8180 */
    IntVec list;                    /* 0x8184 */
    char pad8190[0x8198 - 0x8190];
    u8 unk8198;                     /* 0x8198 */
    char pad8199[0x81ac - 0x8199];
    u8 unk81ac;                     /* 0x81ac */
    char pad81ad[0x81c4 - 0x81ad];
    u8 unk81c4;                     /* 0x81c4 */
    u8 unk81c5;                     /* 0x81c5 */
    u8 unk81c6;                     /* 0x81c6 */
    int unk81c8;                    /* 0x81c8 */
    int unk81cc;                    /* 0x81cc */
    Prize();
};

extern "C" {
extern const char DAT_003963d4[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0039675c[];       /* the condition */
extern const char DAT_00396428[];       /* the file */
void FUN_001fbc18(const char *, ...);
}

extern "C" {
extern const char DAT_0039637c[], DAT_00396718[]; /* separators */
extern const char DAT_003966dc[];       /* "game/700_prize/005_param.xb" */
extern const char DAT_003966f8[];       /* "data/prize/Point_ShopPoint.txt" */
extern const char DAT_0039671c[];       /* "data/prize/rank_param.csv" */
extern const char DAT_00396738[];       /* "data/prize/Rank_PlayersRanked.txt" */
extern char DAT_003b7ebc[];
extern u8 DAT_003eaaf0;
extern Profile DAT_003eaf8c;
extern int DAT_003f39a8;                /* game mode */
void FUN_0001c5f4(void *, const char *);
void FUN_0001c73c(void *);
int FUN_00066260(CsvTable *, const char *, int, int, const char *);
void FUN_0019fb6c(CharaRec **, CharaRec **, Profile *);
int FUN_001a0840(int);
}

static inline RingPoints *NewRing()
{
    void *p = FUN_00000bcc(272);
    if (p)
        p = FUN_00225aa4(p);
    return (RingPoints *)p;
}

static inline Stage *NewStage()
{
    void *p = FUN_00000bcc(288);
    if (p)
        p = FUN_001fb54c(p);
    return (Stage *)p;
}

/* Constructor of the scene that shows the result and the prizes: clears the state and reads the tables of points. */
Prize::Prize() : unk510(0), ring(NewRing()), unk564(0), stage(NewStage()), unk588(0)
{
    unk39c = 0;
    Start(0, 1);
    for (int i = 0; i < PLAYER_COUNT; i++) {
        model[i] = 0;
        motion[i] = 0;
    }
    unk3c0 = 0;
    unk3c4 = 0;
    unk3c8 = 0;
    unk3cc = 0;
    unk3d0 = -1;
    unk3d4 = 1;
    unk3d8 = -1;
    unk3dc = 0;
    unk3e0 = 1;
    unk3e4 = 0;
    unk3e5 = 0;
    unk3e6 = 0;
    unk3e7 = 0;
    unk514 = 0;
    unk515 = 0;
    unk516 = 0;
    unk517 = 0;
    unk518 = 0;
    unk521 = 0;
    unk524 = 6;
    unk530 = 6;
    unk534 = 0;
    unk538 = 0;
    unk558 = 0;
    unk55c = 0;
    unk51c = 0;
    unk520 = 0;
    unk596 = 0;
    unk59f = 0;
    unk5a2 = 0;
    unk59e = 0;
    unk5a5 = 0;
    unk5a6 = 0;
    unk5a7 = 0;
    unk5a8 = 0;
    unk5a9 = 0;
    unk5aa = 0;
    unk5ab = 0;
    unk5ac = 0;
    unk5ad = 0;
    unk5ae = 0;
    unk5af = 0;
    unk5b0 = 0;
    unk5bd = 1;
    unk1051 = 0;
    unk1050 = 0;
    unk5b4 = -1;
    unk5b8 = -1;
    unk5bc = 0;
    unk12d0 = -1;
    unk12d4 = 0;
    unk12d8 = 0;
    unk5d4 = 0;
    unk5d8 = 0;
    unk5d9 = 0;
    unk8180 = 0;
    list.Reserve(3);
    unk817c = 0;
    unk8198 = 0;
    unk568 = 0;
    unk1368 = 0;
    unk81ac = 0;
    unk81c4 = 0;
    unk81c5 = 0;
    unk1040 = 0;
    FUN_0001c5f4(DAT_003b7ebc, DAT_003966dc);
    FUN_00066260(&shopPoint, DAT_003966f8, 1, 1, DAT_00396718);
    FUN_00066260(&rankParam, DAT_0039671c, 1, 0, DAT_0039637c);
    FUN_00066260(&ranked, DAT_00396738, 1, 0, DAT_00396718);
    FUN_001a0840(0);
    FUN_0001c73c(DAT_003b7ebc);
    unk81c6 = 1;
    unk81c8 = -1;
    unk81cc = -1;
    switch (DAT_003f39a8) {
    case 0:
        break;
    case 42: {
        CharaRec *first = 0;
        CharaRec *second = 0;
        FUN_0019fb6c(&first, &second, &DAT_003eaf8c);
        if (!first) {
            FUN_001fbc18(DAT_003963d4, DAT_0039675c, DAT_00396428, 1155);
            for (;;) {}
        }
        break;
    }
    case 49:
        break;
    }
    unk58c = 0;
    unk58d = 0;
    unk58e = DAT_003eaaf0;
    unk58f = 0;
    unk590 = 0;
}
