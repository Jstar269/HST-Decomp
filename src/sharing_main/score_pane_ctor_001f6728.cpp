/* HSTMATCH module=hstp_trans_main.prx start=0x001f6728 end=0x001f6b08 symbol=__ct__10C_001f6728Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Constructor of the in-game score pane (layout inp_score.lay): looks up its eight layers and 187 items, sets the
   colours of the marker sprites and clears the score values. An item named DAT_00394478 repeats the item before it. */
#define SCORE_LAYERS 8
#define SCORE_ITEMS 187
#define SCORE_GROUPS 12
#define SCORE_MARKS 48          /* first of the four marker triples */

struct Layer {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void SetPriority(int prio);
};

struct Item;

struct Group : Layer {
    char pad04[0x10 - 4];
    Item **children;            /* 0x10 */
};

struct Item {
    unsigned color;             /* 0x00 */
    short x0;                   /* 0x04 */
    short y0;                   /* 0x06 */
    short x1;                   /* 0x08 */
    short y1;                   /* 0x0a */
    char pad0c[0x20 - 0x0c];
    Group *group;               /* 0x20 */
    int frame;                  /* 0x24 */
    void MoveY(short d) { y0 += d; y1 += d; }
};

struct ItemDef {
    int layer;
    const char *name;
    int frame;
};

/* Base of the layout panes; only its constructor and destructor addresses are known. */
struct B_0010873c {
    B_0010873c();
    virtual ~B_0010873c();
    char pad04[0x54 - 4];
};

struct C_001f6728 : B_0010873c {
    int unk54;
    int unk58;
    Layer *layers[SCORE_LAYERS];    /* 0x5c */
    Item *items[SCORE_ITEMS];       /* 0x7c */
    Group *groups[SCORE_GROUPS];    /* 0x368 */
    int num_sets;                   /* 0x398 */
    int sets[2];                    /* 0x39c */
    int games[2][6];                /* 0x3a4 */
    int mode[2];                    /* 0x3d4 */
    int state[2];                   /* 0x3dc */
    int tie;                        /* 0x3e4 */
    int tally[2][6];                /* 0x3e8 */
    bool unk418;
    bool unk419;
    int unk41c;
    int unk420;
    bool unk424;
    int unk428;
    int unk42c;
    int unk430;
    int unk434;
    int unk438;
    bool unk43c;
    int unk440;

    C_001f6728();
    virtual ~C_001f6728();
};

extern "C" {
extern const char DAT_003951ac[];
extern float DAT_003940f0;
extern const char *DAT_00394150[SCORE_LAYERS];
extern ItemDef DAT_003948ac[SCORE_ITEMS];
extern const char DAT_00394478[];
extern int DAT_00395170[SCORE_GROUPS];
void FUN_00109a44(C_001f6728 *self, const char *path, int flag);
void FUN_00108e6c(C_001f6728 *self, float prio);
Layer *FUN_00109304(C_001f6728 *self, const char *name, int nth);
int FUN_00014934(const char *a, const char *b);     /* strcmp */
void FUN_00105570(Item *item, int prio);
Item *FUN_00108124(Layer *layer, const char *name);
void FUN_000f3b14(int index, int x0, int y0, int x1, int y1);
}

C_001f6728::C_001f6728()
{
    FUN_00109a44(this, DAT_003951ac, 0);
    FUN_00108e6c(this, DAT_003940f0);
    Group *group = 0;
    for (int i = 0; i < SCORE_LAYERS; i++) {
        (layers[i] = FUN_00109304(this, DAT_00394150[i], 0))->SetPriority(-2);
    }

    for (int i = 0; i < SCORE_ITEMS; i++) {
        if (FUN_00014934(DAT_003948ac[i].name, DAT_00394478) == 0) {
            for (int n = 1;; n++) {
                int first = i - n;
                ItemDef *def = &DAT_003948ac[first];
                if (FUN_00014934(def->name, DAT_00394478) == 0)
                    continue;
                if (n == 1) {
                    group = items[first]->group;
                    items[first] = group->children[0];
                    FUN_00105570(items[first], -256);
                    def->frame = items[first]->frame;
                }
                items[i] = group->children[n];
                FUN_00105570(items[i], -256);
                items[i]->MoveY((14.0f * n));
                DAT_003948ac[i].frame = items[i]->frame;
                break;
            }
        } else {
            Item *item = FUN_00108124(layers[DAT_003948ac[i].layer], DAT_003948ac[i].name);
            items[i] = item;
            if (item) {
                FUN_00105570(item, -256);
                DAT_003948ac[i].frame = items[i]->frame;
            }
        }
    }
    for (int i = 0; i < SCORE_GROUPS; i++) {
        groups[i] = items[DAT_00395170[i]]->group;
        groups[i]->SetPriority(-16);
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (j == 2)
                items[SCORE_MARKS + i * 3 + j]->color = i < 2 ? 0x807c79ff : 0x8040b4ff;
        }
    }

    num_sets = 1;
    for (int i = 0; i < 2; i++) {
        sets[i] = 0;
        mode[i] = 0;
        state[i] = -1;
        for (int j = 0; j < 6; j++) {
            games[i][j] = 0;
            tally[i][j] = -1;
        }
    }
    tie = 0;
    unk418 = false;
    unk419 = false;
    unk41c = 5;
    unk420 = 5;
    unk424 = true;
    unk428 = 0;
    unk54 = 0;
    unk58 = 0;
    unk42c = 0;
    unk430 = 1;
    unk434 = 0;
    unk438 = 16;
    unk43c = false;
    unk440 = 0;
    for (int i = 0; i < 4; i++) {
        Item *mark = items[SCORE_MARKS + i * 3];
        FUN_000f3b14(i, mark->x0, mark->y0, mark->x1, mark->y1);
    }
}
