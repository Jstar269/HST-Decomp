/* HSTMATCH module=EBOOT.BIN start=0x000f511c end=0x000f5778 symbol=FUN_000f511c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Score pane of the match: keeps the numbers of the wide and the narrow layout in step and plays the key frames that flip both sides' numbers. */
#define SIDE_COUNT 2
#define FLIP_ROWS 3
#define FLIP_LAST_FRAME 10
#define FLIP_DELAY 14           /* frames the other side waits */

#define ITEM_NARROW 62          /* three rows of two sides: number, shadow, mark */
#define ITEM_WIDE 68
#define ITEM_NARROW_MARK 66
#define ITEM_WIDE_MARK 72

struct Item {
    unsigned color;             /* 0x00 */
    short x0, y0, x1, y1;       /* 0x04 */
    char pad0c[0x18];
    int frame, last_frame;      /* 0x24 */
};

struct ItemDef {
    int layer;
    const char *name;
    int frame;
};

struct FlipKey { short x0, y0, x1, y1, alpha; };

struct Layout;

struct ScorePane {
    char pad000[0x68];
    Item *item[85];             /* 0x068 */
    unsigned char wide;         /* 0x1bc */
    char pad1bd[0x3b];
    int clock;                  /* 0x1f8 */
    short x[SIDE_COUNT];        /* 0x1fc */
    short y[SIDE_COUNT];        /* 0x200 */
    unsigned char flip[SIDE_COUNT]; /* 0x204 */
    char pad206[0xa];
    unsigned char both;         /* 0x210 */
    char pad211[3];
    int only_side;              /* 0x214 negative: both sides */
    unsigned char animated;     /* 0x218 */
};

struct Player {
    char pad000[0x144];
    int side;                   /* 0x144 */
};

struct Game {
    char pad00[0x70];
    Player *player[4];          /* 0x70 */
};

struct Rule {
    char pad00[0x50];
    int server;                 /* 0x50 */
};

struct Session;
struct SessionOwner;

extern Rule *DAT_00338b44;
extern Game *DAT_003386b0;
extern SessionOwner *DAT_00338c20;
extern const ItemDef DAT_002d7cf4[];
extern const FlipKey DAT_002c0880[][FLIP_ROWS];
extern const FlipKey DAT_002c09cc[][FLIP_ROWS];
extern int DAT_002d8140;
extern unsigned DAT_002d8144;

extern "C" {
Session *FUN_000fb874(SessionOwner *);
int FUN_001eaaf4(Session *, int);
bool FUN_000def58(Rule *);
void FUN_000ffb3c(Item *, int);
Item *FUN_000f4c9c(ScorePane *, int);
}

static inline int Clamp(const int &v, const int &lo, const unsigned &hi) { return v < lo ? lo : (hi < v ? hi : v); }
static inline void ApplyKey(ScorePane *self, int id, int side, int row, int frame, const FlipKey (*keys)[FLIP_ROWS])
{
    int index = id + side;
    if ((id == ITEM_NARROW_MARK || id == ITEM_WIDE_MARK) && !self->animated) {
        FUN_000f4c9c(self, index)->color = FUN_000f4c9c(self, index)->color & 0xffffff;
        return;
    }
    float scale = 1.0f;
    if (index >= ITEM_WIDE)
        scale = 0.4f;
    const FlipKey *key = &keys[frame][row];
    FUN_000f4c9c(self, index)->x0 = (short)((float)self->x[side] + (float)key->x0 * scale);
    FUN_000f4c9c(self, index)->y0 = self->y[side] + key->y0;
    FUN_000f4c9c(self, index)->x1 = (short)((float)self->x[side] + (float)key->x1 * scale);
    FUN_000f4c9c(self, index)->y1 = self->y[side] + key->y1;
    unsigned alpha = (unsigned)(unsigned char)(key->alpha * 128 / 100) << 24;
    FUN_000f4c9c(self, index)->color = alpha | (FUN_000f4c9c(self, index)->color & 0xffffff);
}

extern "C" void FUN_000f511c(ScorePane *self)
{
    int winner = DAT_003386b0->player[DAT_00338b44->server]->side;
    if (self->wide) {
        int first = FUN_001eaaf4(FUN_000fb874(DAT_00338c20), 0);
        int second = FUN_001eaaf4(FUN_000fb874(DAT_00338c20), 1);
        winner = first <= second;
    }
    bool show_all = FUN_000def58(DAT_00338b44);

    for (int side = 0; side < SIDE_COUNT; side++) {
        for (int row = 0; row < FLIP_ROWS; row++) {
            int k = row * 2;
            if (self->wide) {
                FUN_000ffb3c(self->item[ITEM_WIDE + side + k], 0);
                FUN_000ffb3c(self->item[ITEM_NARROW + side + k], 1);
                int shift = DAT_002d7cf4[ITEM_WIDE + side + k].frame - DAT_002d7cf4[ITEM_NARROW + side + k].frame;
                int frame = shift + self->item[ITEM_NARROW + side + k]->frame;
                Item *item = self->item[ITEM_WIDE + side + k];
                item->frame = frame;
                item->last_frame = frame;
            } else {
                FUN_000ffb3c(self->item[ITEM_NARROW + side + k], 0);
                FUN_000ffb3c(self->item[ITEM_WIDE + side + k], 1);
                Item *item = self->item[ITEM_NARROW + side + k];
                int frame = DAT_002d7cf4[ITEM_NARROW + side + k].frame;
                if (item->frame > frame + 5) {
                    item->frame = frame;
                    item->last_frame = frame;
                }
            }
            if (show_all) {
                FUN_000ffb3c(self->item[ITEM_NARROW + side + k], 1);
                FUN_000ffb3c(self->item[ITEM_WIDE + side + k], 1);
            }
        }
    }

    for (int side = 0; side < SIDE_COUNT; side++) {
        for (int row = 0; row < FLIP_ROWS; row++) {
            int id = (self->wide ? ITEM_WIDE : ITEM_NARROW) + row * 2;
            bool leads = winner == side || self->both;
            if (self->only_side >= 0)
                leads = side == self->only_side;
            int t = self->clock - (leads ? 0 : FLIP_DELAY);
            int frame = Clamp(t, DAT_002d8140, DAT_002d8144);
            if (!self->animated)
                frame = FLIP_LAST_FRAME;
            if (self->flip[side])
                ApplyKey(self, id, side, row, frame, DAT_002c0880);
            else
                ApplyKey(self, id, side, row, frame, DAT_002c09cc);
        }
    }
    if (self->clock >= 0)
        self->clock++;
}
