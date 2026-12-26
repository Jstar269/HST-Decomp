/* HSTMATCH module=EBOOT.BIN start=0x000d7eb8 end=0x000d8160 symbol=FUN_000d7eb8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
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

extern "C" {
extern ItemDatabase *DAT_00338b08;
extern const int DAT_002c065c[WORN_PART_COUNT];     /* the parts */
extern int DAT_002d6868, DAT_002d686c;              /* least and most experience */
extern int DAT_002d6870[LEVEL_COUNT];               /* most experience of each level */
extern int DAT_002d6880[RANK_LIMIT_COUNT];          /* highest value of each rank */
void *FUN_000114c0(void *, int, unsigned);
Item *FUN_000d8c24(ItemDatabase *, int part, int number);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline int ItemExp(const CharaRecord *record, const Item *item, int chara)
{
    int exp = 0;
    int sex = item->pc_sex;
    exp += record->sexExp[sex];
    int type = item->pc_type;
    exp += record->typeExp[type];
    for (unsigned i = 0; i < PC_ONLY_COUNT; i++) {
        if (item->pc_only[i] == chara) {
            exp += record->ownExp;
            break;
        }
    }
    return Clamp(exp, DAT_002d6868, DAT_002d686c);
}

static inline int RankOf(int value)
{
    unsigned rank;
    for (rank = 0; rank < RANK_LIMIT_COUNT; rank++) {
        if (value <= DAT_002d6880[rank])
            break;
    }
    return rank;
}

extern "C" void FUN_000d7eb8(const CharaRecord *record, int *ranks)
{
    FUN_000114c0(ranks, 0, ABILITY_COUNT * sizeof(int));
    int chara = record->part[0];
    const Item *body = FUN_000d8c24(DAT_00338b08, 0, chara);
    if (body == 0 || body->type != 0)
        return;
    float total[ABILITY_COUNT];
    FUN_000114c0(total, 0, sizeof(total));
    for (unsigned i = 0; i < WORN_PART_COUNT; i++) {
        int part = DAT_002c065c[i];
        const Item *item = FUN_000d8c24(DAT_00338b08, part, record->part[part]);
        if (item) {
            unsigned level, a;
            int exp = ItemExp(record, item, chara);
            for (level = 0; level < 3; level++) {
                if (exp <= DAT_002d6870[level])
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
