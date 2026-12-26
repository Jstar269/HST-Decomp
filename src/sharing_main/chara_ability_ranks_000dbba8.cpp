/* HSTMATCH module=hstp_trans_main.prx start=0x000dbba8 end=0x000dbf00 symbol=FUN_000dbba8 lang=c++ */
/* Reconstruction by an AI agent: port of chara_ability_ranks_000d7eb8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Works out the rank, 0 to 3, of the five abilities of a character from the items it wears. Each item counts with the
   values of its level, which comes from the experience the character has with such items. */
#pragma inline_depth(8)

#define PART_COUNT 6
#define WORN_PART_COUNT 4       /* parts whose items change the abilities */
#define LEVEL_COUNT 4
#define ABILITY_COUNT 5
#define PC_ONLY_COUNT 3
#define RANK_LIMIT_COUNT 3

struct Item {
    void *vtable;                                   /* 0x00 */
    float ability[LEVEL_COUNT][ABILITY_COUNT];      /* 0x04 */
    int rx : 9;                                     /* 0x54 */
    int ry : 9;
    int rz : 9;
    short price;                                    /* 0x58 */
    short number;                                   /* 0x5a */
    short get_lobby;                                /* 0x5c */
    short exp;                                      /* 0x5e */
    signed char get;                                /* 0x60 */
    signed char get_percent;                        /* 0x61 */
    signed char type : 4;                           /* 0x62 */
    signed char face : 4;
    signed char site : 6;                           /* 0x63 */
    signed char limit : 4;                          /* 0x64 */
    signed char motion : 4;
    signed char sharing : 2;                        /* 0x65 */
    signed char shop_flag : 2;
    signed char pc_sex : 4;
    signed char pc_type : 4;                        /* 0x66 */
    signed char pc_only[PC_ONLY_COUNT];             /* 0x67 */
};

struct CharaRecord {
    short part[PART_COUNT];     /* 0x00 item of each part, the character itself first */
    char pad0c[0x8a - 0xc];
    short sexExp[3];            /* 0x8a experience with items for each sex */
    short typeExp[4];           /* 0x90 for each type of character */
    short ownExp;               /* 0x98 with the character's own items */
};

struct ItemDatabase;

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, format, text, file, line) do { if (!(cond)) { FUN_000dbf00(format, text, file, line); for (;;) {} } } while (0)

extern "C" {
extern const char DAT_002d021c[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002d01f8[];     /* "0 <= part && part < PCP_PART_NUM" */
extern const char DAT_002d01e8[];     /* "pcdatabase.h" */
extern const char DAT_0037d37c[];     /* the same format */
extern const char DAT_0037d3a8[];     /* "0 <= sex && sex <= 2" */
extern const char DAT_0037d3d0[];     /* "0 <= type && type <= 3" */
extern const char DAT_0037d3c0[];     /* "PCDatabase.cpp" */
void FUN_000dbf00(const char *, ...);
extern ItemDatabase *DAT_003e1e48;
extern const int DAT_002d088c[WORN_PART_COUNT];     /* the parts */
extern int DAT_0037d358, DAT_0037d35c;              /* least and most experience */
extern int DAT_0037d360[LEVEL_COUNT];               /* most experience of each level */
extern int DAT_0037d370[RANK_LIMIT_COUNT];          /* highest value of each rank */
void *FUN_000114c0(void *, int, unsigned);
Item *FUN_000dca74(ItemDatabase *, int part, int number);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline int PartOf(const CharaRecord *record, int part)
{
    HST_ASSERT(0 <= part && part < PART_COUNT, DAT_002d021c, DAT_002d01f8, DAT_002d01e8, 83);
    return record->part[part];
}

static inline int ItemExp(const CharaRecord *record, const Item *item, int chara)
{
    int exp = 0;
    int sex = item->pc_sex;
    HST_ASSERT(0 <= sex && sex <= 2, DAT_0037d37c, DAT_0037d3a8, DAT_0037d3c0, 97);
    exp += record->sexExp[sex];
    int type = item->pc_type;
    HST_ASSERT(0 <= type && type <= 3, DAT_0037d37c, DAT_0037d3d0, DAT_0037d3c0, 101);
    exp += record->typeExp[type];
    for (unsigned i = 0; i < PC_ONLY_COUNT; i++) {
        if (item->pc_only[i] == chara) {
            exp += record->ownExp;
            break;
        }
    }
    return Clamp(exp, DAT_0037d358, DAT_0037d35c);
}

static inline int RankOf(int value)
{
    unsigned rank;
    for (rank = 0; rank < RANK_LIMIT_COUNT; rank++) {
        if (value <= DAT_0037d370[rank])
            break;
    }
    return rank;
}

extern "C" void FUN_000dbba8(const CharaRecord *record, int *ranks)
{
    FUN_000114c0(ranks, 0, ABILITY_COUNT * sizeof(int));
    int chara = record->part[0];
    const Item *body = FUN_000dca74(DAT_003e1e48, 0, chara);
    if (body == 0 || body->type != 0)
        return;
    float total[ABILITY_COUNT];
    FUN_000114c0(total, 0, sizeof(total));
    for (unsigned i = 0; i < WORN_PART_COUNT; i++) {
        int part = DAT_002d088c[i];
        const Item *item = FUN_000dca74(DAT_003e1e48, part, PartOf(record, part));
        if (item) {
            unsigned level, a;
            int exp = ItemExp(record, item, chara);
            for (level = 0; level < 3; level++) {
                if (exp <= DAT_0037d360[level])
                    break;
            }
            a = 0;
            do {
                total[a] += item->ability[level][a];
            } while (++a < ABILITY_COUNT);
        }
    }
    for (unsigned a = 0; a < ABILITY_COUNT; a++) {
        int value = total[a];
        if (value >= 10 && value < 100 && value / 10 == value % 10)
            value += 25;
        ranks[a] = RankOf(value);
    }
}
