/* HSTMATCH module=hstp_trans_main.prx start=0x0025e930 end=0x0025fa68 symbol=FUN_0025e930 lang=c++ data=0x003a4a24 helpers=FUN_0025e904@0x0025e904-0x0025e930 */
/* Reconstruction by an AI agent: port of exhibition_pick_0024e6cc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the table goes through an enum handle and `level--` stands alone. */
/* Picks the opponent of an exhibition match, and the partner in doubles: a random character that is free, and one of the
   records of its level, weighted by the progress so far. Then it fills the match record. */

/* 108-byte exhibition record (copied whole into the global current-match record). */
struct ExhRec {
    ExhRec();
    char name[16];
    unsigned short unk10;
    char unk12[16];
    short unk22;
    short unk24;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    signed char unk2c;
    signed char unk2d;
    unsigned char unk2e;
    signed char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    signed char unk32;
    unsigned char unk33;
    unsigned char unk34;
    short pc_id;
    short pc_sub;
    short partner_id;
    short partner_sub;
    char pc_name[16];
    char partner_name[16];
    struct { unsigned char a, b, c; } unk5e;
    struct { short a, b, c; } unk62;
    short unk68;
    short unk6a;
};

/* 156-byte character record. */
struct NpcRec {
    NpcRec();
    short unk00[6];
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    char name[16];
    unsigned short id;
    unsigned short sub;
    unsigned char unk24;
    char unk25[6];
    unsigned char unk2b;
    unsigned char unk2c;
    char unk2d[16];
    short unk3e;
    short unk40;
    unsigned char unk42;
    unsigned char unk43;
    float unk44;
    float unk48;
    float unk4c;
    short unk50;
    short unk52;
    char unk54[16];
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    char unk68[16];
    short unk78;
    short racket;
    unsigned char hand0;
    unsigned char unk7d[12];
    struct { short a, b, c; } unk8a;
    short unk90[5];
};

struct Kind { unsigned char kind; };

/* Progress of one character in the exhibition mode. */
struct ExhRow {
    char unk00[4];
    signed char level;      /* 0x04, from 1 */
    char unk05;
};

struct ExhGroup {
    ExhRow rows[16];
};

/* Singles and doubles. */
struct ExhTable {
    ExhGroup groups[2];
    int Level(int singles, int index) const;
    int Current() const;
};

struct SaveData {
    char pad00000[0x86c10];
    ExhTable exhibition;    /* 0x86c10 */
};

#define BULK_OF(list) (sizeof(list) / sizeof((list)[0]))
/* The check of the debug build: prints the condition with file and line and stops. */
#define ASSERT(cond, text, line)                                    \
    if (!(cond)) {                                                  \
        FUN_0025e904(DAT_003a4914, text, DAT_003a4954, line);       \
        for (;;) {                                                  \
        }                                                           \
    }

extern "C" {
extern const char DAT_003a4914[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003a4954[];       /* "Menu_exhibition.cpp" */
extern unsigned DAT_003ba2c8;
extern SaveData *DAT_003ea8e8;
extern int DAT_003a4908;
extern unsigned char DAT_003a490c;
extern unsigned char DAT_003a490d;
extern unsigned char DAT_003a490e;
extern int DAT_003a4910;
extern int DAT_003f3ab0;
extern int DAT_003f3ab4;
extern int DAT_003f3abc;
extern int DAT_003f3ac0;
extern const int DAT_002dabf0[];
extern ExhRec DAT_003eb048;
extern unsigned char DAT_003eac8c;
extern unsigned char DAT_003eacc8;
extern short DAT_003eaca2;
extern short DAT_003eac32;
extern unsigned char DAT_003eaecc;
extern unsigned char DAT_003eaf08;
extern short DAT_003eaee2;
extern short DAT_003eae72;
unsigned char FUN_001d5580(void);
Kind *FUN_001773e0(int);
void FUN_000143b0(char *, const char *, ...);
void FUN_000149a8(char *, const char *);
ExhRec *FUN_0019fbf8(const char *);
NpcRec *FUN_0019fb74(const char *);
NpcRec *FUN_0019fc84(int);
NpcRec *FUN_0025e544(unsigned);
}

extern "C" static void FUN_0025e904(...)
{
}

static inline int Rand()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}

static inline bool Unusable(int i) { return !((unsigned)(FUN_001773e0(i)->kind - 4) < 2); }
static inline bool Avail() { return FUN_001d5580() != 0; }
static inline bool Blocked() { bool r = DAT_003a4908 == 3; if (r) r = !(FUN_001d5580() != 0); return r; }
static inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }
static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

inline int ExhTable::Level(int singles, int index) const
{
    unsigned char group = (singles != 0) ^ 1;
    int level = groups[group].rows[index].level;
    level--;
    return Max(level, DAT_003a4910);
}

inline int ExhTable::Current() const { return Level(DAT_003a490c, DAT_003f3ab0); }

/* Address of the table, passed on as a handle. */
enum TableHandle { NO_TABLE = 0, LAST_TABLE = 0x7fffffff };

static inline TableHandle Table() { return (TableHandle)&DAT_003ea8e8->exhibition; }

static inline int CurrentLevel(TableHandle table) { const ExhTable *t = (const ExhTable *)table; return t->Current(); }

static inline bool InRange(short id)
{
    bool r;
    if (id >= 0 && id < 15) r = true; else r = false;
    return r;
}

extern "C" void FUN_0025e930(int a, int b, int c)
{
    int weights[5];
    int ids[5];
    char ex_name[256];
    char partner_name[256];
    char pc_name[256];

    if ((b != 0 || a != 0) && (DAT_003a490d != 0 || b != 0)) {
        if (a != 0) {
            DAT_003f3ab0 = -1;
            if (DAT_003a490c == 0) DAT_003f3ab4 = -1;
        } else if (DAT_003a4908 == 3) {
            bool found = false;
            for (int i = 0; i < 15; i++) {
                if (i != DAT_003f3ab0 && Avail()) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                DAT_003f3ab0 = -1;
                if (DAT_003a490c == 0) DAT_003f3ab4 = -1;
            }
        }
        int i;
        bool bad;
        do {
            i = Rand() % 15;
            bad = DAT_003f3ab0 == i || Unusable(i) || Blocked();
        } while (bad);
        DAT_003f3ab0 = i;
        if (DAT_003a490c == 0 && DAT_003a490e == 0) {
            do {
                i = Rand() % 15;
                bad = DAT_003f3ab0 == i || DAT_003f3ab4 == i || Unusable(i) || Blocked();
            } while (bad);
            DAT_003f3ab4 = i;
        }
    }

    int total = 0;
    int lv = CurrentLevel(Table());
    switch (DAT_003a4908) {
    case 0:
        DAT_003f3abc = 0;
        ids[0] = 4;
        ids[1] = 3;
        ids[2] = 2;
        ids[3] = 1;
        ids[4] = 0;
        break;
    case 1:
        DAT_003f3abc = 0;
        ids[0] = 9;
        ids[1] = 8;
        ids[2] = 7;
        ids[3] = 6;
        ids[4] = 5;
        break;
    case 2:
        DAT_003f3abc = 0;
        ids[0] = 14;
        ids[1] = 13;
        ids[2] = 12;
        ids[3] = 11;
        ids[4] = 10;
        break;
    case 3:
        DAT_003f3abc = 0;
        DAT_003f3ac0 = 15;
        break;
    }
    if (DAT_003a4908 != 3) {
        int k = Clamp(lv, ids[4], ids[0]) - ids[4];
        for (int j = 0; j < 5; j++) {
            weights[j] = DAT_002dabf0[k + j];
            total += weights[j];
        }
        int r = Rand() % total;
        for (int j = 0; j < 5; j++) {
            if (r < weights[j]) {
                DAT_003f3ac0 = ids[j];
                break;
            }
            r -= weights[j];
        }
    }

    NpcRec *partner = 0;
    if (DAT_003a490d != 0 || b != 0 || a != 0 || c != 0) {
        if (DAT_003a4908 == 3 && DAT_003a490c != 0 && DAT_003a490d == 0) {
            FUN_000143b0(ex_name, "Exhibition_%03d", DAT_003f3ab0);
        } else {
            FUN_000143b0(ex_name, "Exhibition_%03d", DAT_003f3ab0 + (DAT_003a490c != 0 ? 100 : 500));
        }
        DAT_003eb048 = *FUN_0019fbf8(ex_name);
        if (DAT_003a490c == 0) {
            NpcRec *pVsPc2;
            if (DAT_003a490e != 0) {
                DAT_003eb048.unk34 = 2;
                pVsPc2 = FUN_0025e544(0);
            } else {
                DAT_003eb048.unk34 = 2;
                pVsPc2 = FUN_0019fc84(DAT_003f3ab4 + (DAT_003a4908 >= 3) * 15);
            }
            ASSERT(pVsPc2, "pVsPc2", 676)
            FUN_000143b0(partner_name, "Npc_999_%02d", DAT_003f3ac0);
            if (pVsPc2 != 0) {
                DAT_003eb048.partner_id = 999;
                DAT_003eb048.partner_sub = DAT_003f3ac0;
                FUN_000149a8(DAT_003eb048.partner_name, partner_name);
                partner = FUN_0019fb74(partner_name);
                short racket = partner->racket;
                FUN_0025e904("PartnerRacket=%d\n", racket);
                *partner = *pVsPc2;
                partner->racket = racket;
                partner->unk00[5] = racket;
                FUN_000149a8(partner->name, partner_name);
            }
        } else {
            DAT_003eb048.partner_id = -1;
        }
    }

    FUN_000143b0(pc_name, "Npc_998_%02d", DAT_003f3ac0);
    NpcRec *pc;
    NpcRec *pRivalChara;
    if (DAT_003a490d != 0) {
        if (partner != 0) {
            pRivalChara = FUN_0025e544(partner->id);
        } else {
            pRivalChara = FUN_0025e544(0);
        }
    } else {
        pRivalChara = FUN_0019fc84(DAT_003f3ab0 + (DAT_003a4908 >= 3) * 15);
    }
    ASSERT(pRivalChara, "pRivalChara", 723)
    DAT_003eb048.pc_id = 998;
    DAT_003eb048.pc_sub = DAT_003f3ac0;
    FUN_000149a8(DAT_003eb048.pc_name, pc_name);
    DAT_003eb048.unk33 = 2;
    pc = FUN_0019fb74(pc_name);
    short racket = pc->racket;
    FUN_0025e904("PcRacket=%d\n", racket);
    *pc = *pRivalChara;
    pc->racket = racket;
    pc->unk00[5] = racket;
    FUN_000149a8(pc->name, pc_name);

    int levelListPc[4] = {0, 9, 19, 29};
    int levelListNpc[4] = {0, 0, 0, 4};
    int aityakuList[16] = {0, 1, 2, 2, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9};
    ASSERT(BULK_OF(levelListPc) > DAT_003a4908, "BULK_OF(levelListPc) > s_DefaultLevelID", 749)
    ASSERT(BULK_OF(levelListNpc) > DAT_003a4908, "BULK_OF(levelListNpc) > s_DefaultLevelID", 750)
    ASSERT(BULK_OF(aityakuList) > DAT_003f3ac0, "BULK_OF(aityakuList) > s_RivalRank", 751)
    int ha = levelListPc[DAT_003a4908];
    int hb = levelListNpc[DAT_003a4908];
    FUN_0025e904("hand0=%d\n", pc->hand0);
    pc->unk7d[9] = DAT_003f3ac0;
    pc->unk64 = DAT_003f3ac0;
    if (c != 0) DAT_003eac8c = pc->unk7d[9];
    FUN_0025e904("hand0=%d\n", pc->hand0);
    if (InRange(pc->unk00[0])) {
        pc->unk7d[11] = ha;
    } else {
        pc->unk7d[11] = hb;
    }
    DAT_003eacc8 = pc->unk7d[11];
    FUN_0025e904("hand0=%d\n", pc->hand0);
    pc->unk7d[10] = aityakuList[DAT_003f3ac0];
    DAT_003eac32 = DAT_003eaca2 = pc->racket;
    FUN_0025e904("hand0=%d\n", pc->hand0);
    if (partner != 0) {
        partner->unk7d[9] = pc->unk7d[9];
        partner->unk64 = pc->unk7d[9];
        if (c != 0) DAT_003eaecc = partner->unk7d[9];
        if (InRange(partner->unk00[0])) {
            partner->unk7d[11] = ha;
        } else {
            partner->unk7d[11] = hb;
        }
        DAT_003eaf08 = partner->unk7d[11];
        partner->unk7d[10] = pc->unk7d[10];
        DAT_003eae72 = DAT_003eaee2 = partner->racket;
    }
}
