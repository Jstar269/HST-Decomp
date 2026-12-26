/* HSTMATCH module=EBOOT.BIN start=0x001e84e0 end=0x001e88c0 symbol=__ct__10C_001e84e0Fv lang=c++ */
/* Clone of src/sharing_main/score_pane_ctor_001f6728.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Constructor of the in-game score pane (layout inp_score.lay): looks up its eight layers and 187 items, sets the
   colours of the marker sprites and clears the score values. An item named DAT_002ec54c repeats the item before it. */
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
struct B_00102e38 {
    B_00102e38();
    virtual ~B_00102e38();
    char pad04[0x54 - 4];
};

struct C_001e84e0 : B_00102e38 {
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

    C_001e84e0();
    virtual ~C_001e84e0();
};

extern "C" {
extern const char DAT_002ed280[];
extern float DAT_002ec1c4;
extern const char *DAT_002ec224[SCORE_LAYERS];
extern ItemDef DAT_002ec980[SCORE_ITEMS];
extern const char DAT_002ec54c[];
extern int DAT_002ed244[SCORE_GROUPS];
void FUN_00104118(C_001e84e0 *self, const char *path, int flag);
void FUN_00103540(C_001e84e0 *self, float prio);
Layer *FUN_001039d8(C_001e84e0 *self, const char *name, int nth);
int FUN_00014934(const char *a, const char *b);     /* strcmp */
void FUN_000ffc3c(Item *item, int prio);
Item *FUN_001026b8(Layer *layer, const char *name);
void FUN_000ee44c(int index, int x0, int y0, int x1, int y1);
}

C_001e84e0::C_001e84e0()
{
    FUN_00104118(this, DAT_002ed280, 0);
    FUN_00103540(this, DAT_002ec1c4);
    Group *group = 0;
    for (int i = 0; i < SCORE_LAYERS; i++) {
        (layers[i] = FUN_001039d8(this, DAT_002ec224[i], 0))->SetPriority(-2);
    }

    for (int i = 0; i < SCORE_ITEMS; i++) {
        if (FUN_00014934(DAT_002ec980[i].name, DAT_002ec54c) == 0) {
            for (int n = 1;; n++) {
                int first = i - n;
                ItemDef *def = &DAT_002ec980[first];
                if (FUN_00014934(def->name, DAT_002ec54c) == 0)
                    continue;
                if (n == 1) {
                    group = items[first]->group;
                    items[first] = group->children[0];
                    FUN_000ffc3c(items[first], -256);
                    def->frame = items[first]->frame;
                }
                items[i] = group->children[n];
                FUN_000ffc3c(items[i], -256);
                items[i]->MoveY((14.0f * n));
                DAT_002ec980[i].frame = items[i]->frame;
                break;
            }
        } else {
            Item *item = FUN_001026b8(layers[DAT_002ec980[i].layer], DAT_002ec980[i].name);
            items[i] = item;
            if (item) {
                FUN_000ffc3c(item, -256);
                DAT_002ec980[i].frame = items[i]->frame;
            }
        }
    }
    for (int i = 0; i < SCORE_GROUPS; i++) {
        groups[i] = items[DAT_002ed244[i]]->group;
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
        FUN_000ee44c(i, mark->x0, mark->y0, mark->x1, mark->y1);
    }
}
