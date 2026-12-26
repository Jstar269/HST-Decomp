/* HSTMATCH module=hstp_trans_main.prx start=0x000dc2e4 end=0x000dc948 symbol=FUN_000dc2e4 lang=c++ data=0x0037d564 */
/* Reconstruction by an AI agent: port of item_table_load_000d84e0.cpp from the other module with its assertion; exact match verified; names and types await human review. */
/* Loads the five item tables of the shop: one record for each row, stored in the kind's list under the number at the end of its label. */
#pragma exceptions off

#define ITEM_KIND_COUNT 6
#define ITEM_FILE_COUNT 5
#define ITEM_MAX 640
#define LEVEL_COUNT 4
#define ABILITY_COUNT 5
#define PC_ONLY_COUNT 3

extern "C" {
extern char DAT_003b0388[];
extern char DAT_003b08b8[];
void FUN_00065884(void *);
void FUN_000658cc(void *, int);
void FUN_0008d97c(void *);
void FUN_0006778c(void *, int);
int FUN_00066260(void *, const char *, int, int, const char *);
int FUN_00065fa4(void *);
const char *FUN_00066958(void *, int, const char *);
int FUN_000dc948(void *, int, const char *);
float FUN_000dc9a8(void *, int, const char *);
void FUN_000dbf00(const char *, ...);
unsigned FUN_00014a40(const char *);
int FUN_0000d644(const char *);
void *FUN_00000bcc(unsigned);
void *FUN_000114c0(void *, int, unsigned);
int FUN_000143b0(char *, const char *, ...);
}

/* The assertion format, "labelNoMax < PCP_PARTS_MAX_NUM" and "PCDatabase.cpp". */
extern const char DAT_0037d37c[], DAT_0037d5fc[], DAT_0037d3c0[];

struct Tree {
    int w[4];
    Tree() { FUN_0008d97c(this); }
    ~Tree() { FUN_0006778c(this, 0); }
};

struct CsvBase {
    int w[4];
    CsvBase() {
        FUN_00065884(this);
        *(char **)this = DAT_003b0388;
    }
    ~CsvBase() { FUN_000658cc(this, 0); }
};

struct CsvReader : CsvBase {
    Tree by_key;
    Tree by_column;
    ~CsvReader() { *(char **)this = DAT_003b0388; }

    bool Load(const char *path, int key_column, int has_header, const char *separator)
    {
        return FUN_00066260(this, path, key_column, has_header, separator) != 0;
    }
    int RowCount() { return FUN_00065fa4(this); }
    const char *Text(int row, const char *column) { return FUN_00066958(this, row, column); }
    int Int(int row, const char *column) { return FUN_000dc948(this, row, column); }
    float Float(int row, const char *column) { return FUN_000dc9a8(this, row, column); }
};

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

    void Init()
    {
        vtable = DAT_003b08b8;
        FUN_000114c0(this, 0, sizeof(Item));
    }
};


struct Tag {};
struct ItemList;
extern "C" {
void FUN_000dcbdc(ItemList *, unsigned, Item *const &, Tag);
void FUN_000dcb28(ItemList *, unsigned, Item *const &, Tag);
}

struct ItemList {
    Item **data;
    unsigned size;
    unsigned capacity;

    void assign(unsigned n, Item *const &x) { FUN_000dcbdc(this, n, x, Tag()); }
    void append(unsigned n, Item *const &x, Tag = Tag()) { FUN_000dcb28(this, n, x, Tag()); }
    void erase_last(unsigned n) { size -= n; }
    void resize(unsigned n, Item *const &x = 0)
    {
        if (n > size)
            append(n - size, x);
        else if (n < size)
            erase_last(size - n);
    }
};

struct ItemTable {
    void *vtable;
    ItemList list[ITEM_KIND_COUNT];                 /* 0x04 */
};

struct ItemFile {
    int kind;
    const char *path;
};

extern const ItemFile DAT_002d089c[ITEM_FILE_COUNT];
extern const char *DAT_0037d550[ABILITY_COUNT];

static inline Item *NewItem()
{
    Item *item = (Item *)FUN_00000bcc(sizeof(Item));
    if (item)
        item->Init();
    return item;
}
extern "C" void FUN_000dc2e4(ItemTable *self)
{
    for (unsigned f = 0; f < ITEM_FILE_COUNT; f++) {
        int kind = DAT_002d089c[f].kind;
        CsvReader csv;
        if (csv.Load(DAT_002d089c[f].path, 0, 1, "\t")) {
            FUN_000dbf00("%s\n", DAT_002d089c[f].path);
            int row = 1;
            int count = csv.RowCount() - 1;
            int last = 0;
            self->list[kind].assign(ITEM_MAX, 0);
            for (int i = 0; i < count; i++, row++) {
                const char *label = csv.Text(row, "Label");
                int index = FUN_0000d644(label + (FUN_00014a40(label) - 3));
                Item *item = NewItem();
                item->get = -1;
                self->list[kind].data[index] = item;
                item->exp = csv.Int(row, "EXP");
                item->get = csv.Int(row, "Get");
                item->price = csv.Int(row, "Price");
                item->number = csv.Int(row, "No");
                item->type = csv.Int(row, "Type");
                item->face = csv.Int(row, "Face");
                item->site = csv.Int(row, "Site");
                item->limit = csv.Int(row, "Lim");
                item->motion = csv.Int(row, "Motion");
                item->get_lobby = csv.Int(row, "GetLobby");
                item->get_percent = csv.Int(row, "GetPer");
                item->sharing = csv.Int(row, "Sharing");
                item->shop_flag = csv.Int(row, "ShopFlag");
                item->rx = csv.Int(row, "RX");
                item->ry = csv.Int(row, "RY");
                item->rz = csv.Int(row, "RZ");
                char column[64];
                for (unsigned level = 0; level < LEVEL_COUNT; level++) {
                    for (unsigned a = 0; a < ABILITY_COUNT; a++) {
                        FUN_000143b0(column, DAT_0037d550[a], level);
                        item->ability[level][a] = csv.Float(row, column);
                    }
                }
                item->pc_sex = csv.Int(row, "PC_SEX");
                item->pc_type = csv.Int(row, "PC_TYPE");
                for (unsigned k = 0; k < PC_ONLY_COUNT; k++) {
                    FUN_000143b0(column, "PC_ONLY_%d", k + 1);
                    item->pc_only[k] = csv.Int(row, column);
                }
                if (last < index)
                    last = index;
            }
            if (!(last < ITEM_MAX)) {
                FUN_000dbf00(DAT_0037d37c, DAT_0037d5fc, DAT_0037d3c0, 375);
                for (;;) {
                }
            }
            self->list[kind].resize(last + 1);
        }
    }
}
