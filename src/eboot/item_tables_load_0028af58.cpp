/* HSTMATCH module=EBOOT.BIN start=0x0028af58 end=0x0028b5f4 symbol=FUN_0028af58 lang=c++ data=0x002fed4c */
/* Reconstruction by an AI agent from the disassembly (CSV reader and record vector recipe of table_records_load_001607a4.cpp); corrected by an AI agent (Claude Code, claude-opus-5-6): a row is constructed through the empty allocator of the vector; exact match verified; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }

struct Tag {};

#define KIND_CROWN 14   /* asset kind that the second table is made of */
#define SE_NAME_MAX 24
#define NODE_NAME_MAX 9

/* One prize row: where it can be won, what it is and how it is announced. */
struct PrizeRow { /* size 0x60 */
    int lobby;                /* 0x00 */
    int room;                 /* 0x04 */
    int point;                /* 0x08 */
    int object;               /* 0x0c */
    int retry;                /* 0x10 */
    int kind;                 /* 0x14 asset kind and number, split from the item name */
    int number;               /* 0x18 */
    float chance;             /* 0x1c 0..1 */
    int text[3];              /* 0x20 */
    bool once;                /* 0x2c */
    char pad2d;
    char se1[SE_NAME_MAX + 1]; /* 0x2e */
    char se2[SE_NAME_MAX + 1]; /* 0x47 */
};

struct WeightRow { /* size 0x8 */
    int number;
    int weight;
};

/* One effect row of a lobby object. */
struct EffectRow { /* size 0x1c */
    short lobby;                  /* 0x00 */
    short object;                 /* 0x02 */
    short effect;                 /* 0x04 */
    short frame;                  /* 0x06 */
    short unk08;                  /* 0x08 */
    float scale;                  /* 0x0c */
    char node[NODE_NAME_MAX + 1]; /* 0x10 */
};

template <class T> struct RowVec {
    T *data;
    unsigned size;
    unsigned cap;
};

struct ItemTables {
    RowVec<PrizeRow> prizes;   /* 0x00 */
    RowVec<WeightRow> weights; /* 0x0c */
    RowVec<EffectRow> effects; /* 0x18 */
    int weightSum;             /* 0x24 */
};

extern "C" {
extern char DAT_003070bc[];
void FUN_000649c0(void *);
void FUN_00064a08(void *, int);
void FUN_0008c230(void *);
void FUN_00066338(void *, int);
unsigned char FUN_000651b8(void *, const char *, int, int, const char *);
int FUN_000650e0(void *);
void FUN_000652e8(void *);
int FUN_00065554(void *, int, const char *);
float FUN_000655f8(void *, int, const char *);
const char *FUN_0006569c(void *, int, const char *);
void *FUN_000114c0(void *, int, int);
char *FUN_00014b74(char *, const char *, int);
void FUN_0028b5f4(ItemTables *);
void FUN_0028b654(ItemTables *, const char *, int *, int *);
void FUN_0028c6a4(RowVec<PrizeRow> *, const PrizeRow *, Tag);
void FUN_0028c760(RowVec<WeightRow> *, const WeightRow *, Tag);
void FUN_0028c81c(RowVec<EffectRow> *, const EffectRow *, Tag);
}

inline void Grow(RowVec<PrizeRow> *v, const PrizeRow &x) { FUN_0028c6a4(v, &x, Tag()); }
inline void Grow(RowVec<WeightRow> *v, const WeightRow &x) { FUN_0028c760(v, &x, Tag()); }
inline void Grow(RowVec<EffectRow> *v, const EffectRow &x) { FUN_0028c81c(v, &x, Tag()); }

/* The allocator of the row vectors. It has no members. */
struct Alloc {
    template <class T> void Construct(T *p, const T &x) { new (p) T(x); }
};

template <class T> inline void Append(RowVec<T> &v, const T &x)
{
    if (v.size < v.cap) {
        Alloc().Construct(v.data + v.size, x);
        ++v.size;
    } else {
        Grow(&v, x);
    }
}

struct Str {
    int w[4];
    Str() { FUN_0008c230(this); }
    ~Str() { FUN_00066338(this, 0); }
};

struct Base16 {
    int w[4];
    Base16()
    {
        FUN_000649c0(this);
        *(char **)this = DAT_003070bc;
    }
    ~Base16() { FUN_00064a08(this, 0); }
};

struct CsvTable : Base16 {
    Str a;
    Str b;
    ~CsvTable() { *(char **)this = DAT_003070bc; }
};

/* Loads the lobby item tables: the prize rows, the weights of the crown items and the object effects. */
extern "C" void FUN_0028af58(ItemTables *self, const char *prizePath, const char *weightPath, const char *effectPath)
{
    FUN_0028b5f4(self);
    CsvTable csv;
    if (FUN_000651b8(&csv, prizePath, 0, 1, "\t") == 0)
        return;
    for (int i = 1; i < FUN_000650e0(&csv); i++) {
        PrizeRow row;
        row.lobby = FUN_00065554(&csv, i, "Lobby");
        row.room = FUN_00065554(&csv, i, "Room");
        row.point = FUN_00065554(&csv, i, "Point");
        row.object = FUN_00065554(&csv, i, "OBJ");
        row.retry = FUN_00065554(&csv, i, "Re");
        row.once = !(FUN_00065554(&csv, i, "ReType") != 0);
        row.chance = 0.01f * FUN_000655f8(&csv, i, "GetPer");
        row.text[0] = FUN_00065554(&csv, i, "Text_1");
        row.text[1] = FUN_00065554(&csv, i, "Text_2");
        row.text[2] = FUN_00065554(&csv, i, "Text_3");
        FUN_0028b654(self, FUN_0006569c(&csv, i, "Item"), &row.kind, &row.number);
        if (FUN_0006569c(&csv, i, "SE1") != 0) {
            FUN_00014b74(row.se1, FUN_0006569c(&csv, i, "SE1"), SE_NAME_MAX);
            row.se1[SE_NAME_MAX] = 0;
        } else {
            FUN_000114c0(row.se1, 0, sizeof(row.se1));
        }
        if (FUN_0006569c(&csv, i, "SE2") != 0) {
            FUN_00014b74(row.se2, FUN_0006569c(&csv, i, "SE2"), SE_NAME_MAX);
            row.se2[SE_NAME_MAX] = 0;
        } else {
            FUN_000114c0(row.se2, 0, sizeof(row.se2));
        }
        Append(self->prizes, row);
    }
    FUN_000652e8(&csv);
    if (FUN_000651b8(&csv, weightPath, 0, 1, "\t") != 0) {
        self->weightSum = 0;
        for (int i = 1; i < FUN_000650e0(&csv); i++) {
            int kind = -1;
            int number = -1;
            FUN_0028b654(self, FUN_0006569c(&csv, i, "Point"), &kind, &number);
            if (kind == KIND_CROWN) {
                WeightRow row;
                row.number = number;
                row.weight = FUN_00065554(&csv, i, "Per");
                Append(self->weights, row);
                self->weightSum += row.weight;
            }
        }
    }
    FUN_000652e8(&csv);
    if (FUN_000651b8(&csv, effectPath, 0, 1, ",") == 0)
        return;
    for (int i = 1; i < FUN_000650e0(&csv); i++) {
        EffectRow row;
        row.lobby = FUN_00065554(&csv, i, "Lobby");
        row.object = FUN_00065554(&csv, i, "Object");
        row.effect = FUN_00065554(&csv, i, "Effect");
        row.frame = FUN_00065554(&csv, i, "Frame");
        row.unk08 = -1;
        row.scale = FUN_000655f8(&csv, i, "Scale");
        if (FUN_0006569c(&csv, i, "Node") != 0)
            FUN_00014b74(row.node, FUN_0006569c(&csv, i, "Node"), NODE_NAME_MAX);
        row.node[NODE_NAME_MAX] = 0;
        Append(self->effects, row);
    }
}
