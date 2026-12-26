/* HSTMATCH module=hstp_trans_main.prx start=0x000fa810 end=0x000fae6c symbol=FUN_000fa810 lang=c++ */
/* Reconstruction by an AI agent: port of score_flip_update_000f511c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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

extern Rule *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern SessionOwner *DAT_003e1f60;
extern const ItemDef DAT_0037eacc[];
extern const FlipKey DAT_002d0af0[][FLIP_ROWS];
extern const FlipKey DAT_002d0c3c[][FLIP_ROWS];
extern int DAT_0037ef18;
extern unsigned DAT_0037ef1c;

extern "C" {
Session *FUN_00100fb0(SessionOwner *);
int FUN_001f8d98(Session *, int);
bool FUN_000e3144(Rule *);
void FUN_00105470(Item *, int);
Item *FUN_000fa390(ScorePane *, int);
}

static inline int Clamp(const int &v, const int &lo, const unsigned &hi) { return v < lo ? lo : (hi < v ? hi : v); }
static inline void ApplyKey(ScorePane *self, int id, int side, int row, int frame, const FlipKey (*keys)[FLIP_ROWS])
{
    int index = id + side;
    if ((id == ITEM_NARROW_MARK || id == ITEM_WIDE_MARK) && !self->animated) {
        FUN_000fa390(self, index)->color = FUN_000fa390(self, index)->color & 0xffffff;
        return;
    }
    float scale = 1.0f;
    if (index >= ITEM_WIDE)
        scale = 0.4f;
    const FlipKey *key = &keys[frame][row];
    FUN_000fa390(self, index)->x0 = (short)((float)self->x[side] + (float)key->x0 * scale);
    FUN_000fa390(self, index)->y0 = self->y[side] + key->y0;
    FUN_000fa390(self, index)->x1 = (short)((float)self->x[side] + (float)key->x1 * scale);
    FUN_000fa390(self, index)->y1 = self->y[side] + key->y1;
    unsigned alpha = (unsigned)(unsigned char)(key->alpha * 128 / 100) << 24;
    FUN_000fa390(self, index)->color = alpha | (FUN_000fa390(self, index)->color & 0xffffff);
}

extern "C" void FUN_000fa810(ScorePane *self)
{
    int winner = DAT_003e19f0->player[DAT_003e1e84->server]->side;
    if (self->wide) {
        int first = FUN_001f8d98(FUN_00100fb0(DAT_003e1f60), 0);
        int second = FUN_001f8d98(FUN_00100fb0(DAT_003e1f60), 1);
        winner = first <= second;
    }
    bool show_all = FUN_000e3144(DAT_003e1e84);

    for (int side = 0; side < SIDE_COUNT; side++) {
        for (int row = 0; row < FLIP_ROWS; row++) {
            int k = row * 2;
            if (self->wide) {
                FUN_00105470(self->item[ITEM_WIDE + side + k], 0);
                FUN_00105470(self->item[ITEM_NARROW + side + k], 1);
                int shift = DAT_0037eacc[ITEM_WIDE + side + k].frame - DAT_0037eacc[ITEM_NARROW + side + k].frame;
                int frame = shift + self->item[ITEM_NARROW + side + k]->frame;
                Item *item = self->item[ITEM_WIDE + side + k];
                item->frame = frame;
                item->last_frame = frame;
            } else {
                FUN_00105470(self->item[ITEM_NARROW + side + k], 0);
                FUN_00105470(self->item[ITEM_WIDE + side + k], 1);
                Item *item = self->item[ITEM_NARROW + side + k];
                int frame = DAT_0037eacc[ITEM_NARROW + side + k].frame;
                if (item->frame > frame + 5) {
                    item->frame = frame;
                    item->last_frame = frame;
                }
            }
            if (show_all) {
                FUN_00105470(self->item[ITEM_NARROW + side + k], 1);
                FUN_00105470(self->item[ITEM_WIDE + side + k], 1);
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
            int frame = Clamp(t, DAT_0037ef18, DAT_0037ef1c);
            if (!self->animated)
                frame = FLIP_LAST_FRAME;
            if (self->flip[side])
                ApplyKey(self, id, side, row, frame, DAT_002d0af0);
            else
                ApplyKey(self, id, side, row, frame, DAT_002d0c3c);
        }
    }
    if (self->clock >= 0)
        self->clock++;
}
