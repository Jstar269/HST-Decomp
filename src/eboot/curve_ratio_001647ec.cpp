/* HSTMATCH module=EBOOT.BIN start=0x001647ec end=0x00164958 symbol=FUN_001647ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

/* One row of the curve table. */
struct CurveRow {
    float col00;
    float col04;
    float col08;
    float col0c;
    float col10;
};

struct CurveTable {
    CurveRow *rows;
    int count;
};

/* Record of a character: its base values. */
struct StatRecord {
    char pad000[0x50];
    float unk50;
    float unk54;
    char pad058[0x22c - 0x58];
};

struct StatRecordTable {
    StatRecord *records;
    int count;
    int unk08;
    short *index;
};

/* Bonus of a level. */
struct LevelBonus {
    float unk00;
    float unk04;
    int pad08[3];
};

struct LevelBonusTable {
    char pad00[0xf8];
    LevelBonus rows[1];
};

struct Player {
    char pad00[0x0a];
    short charaId;
    char pad0c[0xa0 - 0x0c];
    signed char level;
};

extern "C" {
extern StatRecordTable *DAT_0034150c;
extern CurveTable *DAT_00341510;
extern LevelBonusTable *DAT_0034b5d4;
extern float DAT_002e0398; /* 0.0f */
extern float DAT_002e039c; /* 1.0f */
float FUN_000d8334(Player *, int);
}

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

static inline float ClampRef(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

static inline const CurveRow *RowAt(const CurveRow *rows, unsigned i)
{
    return &rows[i];
}

static inline StatRecord *RecordAt(StatRecordTable *table, int i)
{
    return &table->records[i];
}

static inline float CurveRatio(float v, const CurveRow *rows, unsigned count)
{
    float r = v - rows->col08;
    r = r / (RowAt(rows, count - 1)->col08 - rows->col08);
    return r;
}

/* Position of the player's value along the curve, from 0 to 1. */
extern "C" float FUN_001647ec(StatRecord *base, Player *player)
{
    float v = base->unk50;
    if (player != 0) {
        if (player->charaId >= 0) {
            v += RecordAt(DAT_0034150c, DAT_0034150c->index[player->charaId])->unk50;
        }
        v += FUN_000d8334(player, 2);
        v += DAT_0034b5d4->rows[player->level].unk00;
    }
    int count = DAT_00341510->count;
    CurveRow *rows = DAT_00341510->rows;
    CurveRow *last = &rows[count - 1];
    v = Clamp(v, rows->col08, last->col08);
    return ClampRef(CurveRatio(v, rows, count), DAT_002e0398, DAT_002e039c);
}
